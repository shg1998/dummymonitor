#ifndef STARTUPPROFILE_H
#define STARTUPPROFILE_H

// Startup sampling profiler, diagnostics only: nothing runs unless BEDUI_SAMPLE is set (see main.cpp).
//
// A helper thread sends SIGPROF to the main thread every few milliseconds. The signal handler stores where the thread
// was (program counter from the signal context) and a backtrace(). After BEDUI_SAMPLE_SECONDS the samples are split by
// the TIMING marks (startuptiming.h) and printed to the log, per phase between two marks:
//
//   PROFILE ---- <from s> .. <to s> [<mark> -> <mark>] n=<samples> frames=<frames swapped in the phase>
//   PROFILE   threads: <thread> +<cpu seconds in the phase>, ...        (every thread of the process, from /proc)
//   PROFILE   main busy  <%> = <library> <%>, ...                       (main thread running, by library of the code)
//   PROFILE   main waits <%> = <wait function> <- <who waits> <%>, ...  (blocked in a futex/poll/sleep)
//   PROFILE   self <%> <function>                                       (where the busy time is, top functions)
//
// The stacks do not unwind reliably on this board (ARM, signal frames), so the report relies on the program counter:
// Qt's libraries are stripped, only exported symbols have names, other code shows as "<library>+0x<offset>" and counts
// for its library. "?" is code without a file (the JavaScript JIT). "who waits" is the first frame of the backtrace that
// is not libc / pthread / QtCore, when the backtrace got that far.
//
// Samples inside memcpy/memset or libQt5Gui also get a "stack scan" (the words above the stack pointer that point into
// code, nearest first = the callers; approximate, see the report code):
//   PROFILE   stack scan <group> <%>, nearest callers: <A < B < C> <%>, ...
//   PROFILE   stack scan <group>, also on the stack: <exported function> <%>, ...
//
// With DEFINES += BEDUI_ALLOC_TRACE (BedUI.pro) the big allocations (>= 64 KB) are recorded with their call stacks:
//   PROFILE   big allocations (>= 64 KB): <count> for <MB> MB
//   PROFILE     <MB> MB in <n> x (avg <KB> KB) by <A < B < C>      (the allocating call, innermost first)
//
// Uses only libc (no -lrt/-ldl): tgkill + nanosleep + backtrace/backtrace_symbols.

#include <QtGlobal>

#ifdef Q_OS_LINUX

#include <QByteArray>
#include <QDebug>
#include <QHash>
#include <QMutexLocker>
#include <QSet>
#include <QString>
#include <QStringList>
#include <QVector>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <thread>

#include <cxxabi.h>
#include <errno.h>
#include <execinfo.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/syscall.h>
#include <time.h>
#include <ucontext.h>
#include <unistd.h>

#include "startuptiming.h"

namespace startupprofile {

constexpr int kMaxSamples = 6000;
constexpr int kDepth = 110;
constexpr int kStackWords = 96;             // words from the stack pointer kept per sample, see "stack scan" below

#ifdef BEDUI_ALLOC_TRACE
// Big allocations (>= kBigAlloc), with the call stack of the allocation: malloc/calloc/realloc are replaced at the end of
// this file (only with DEFINES += BEDUI_ALLOC_TRACE). The callers come from the words above the stack pointer, as in
// the stack scan of the samples (backtrace() stops at operator new on this board). Recording is on while the sampler runs.
constexpr size_t kBigAlloc = 64 * 1024;
constexpr int kMaxAllocs = 6000;
constexpr int kAllocWords = 160;            // words above the stack pointer kept per allocation (the callers)

struct BigAllocs {
    quintptr stack[kMaxAllocs][kAllocWords];
    size_t size[kMaxAllocs];
    double when[kMaxAllocs];
    std::atomic<int> count;
};

inline BigAllocs g_allocs;
inline std::atomic<bool> g_allocTrace{false};
inline thread_local bool t_inAllocTrace = false;

inline void noteAlloc(size_t size)
{
    if (size < kBigAlloc || !g_allocTrace.load(std::memory_order_relaxed) || t_inAllocTrace)
        return;
    t_inAllocTrace = true;                  // backtrace()/clock_gettime() must not be traced themselves
    const int i = g_allocs.count.fetch_add(1);
    if (i < kMaxAllocs) {
        timespec ts;
        clock_gettime(CLOCK_BOOTTIME, &ts);
        g_allocs.when[i] = ts.tv_sec + ts.tv_nsec / 1e9;
        g_allocs.size[i] = size;
        quintptr marker = 0;                // its address is about the stack pointer: the words above are the live frames
        const volatile quintptr *sp = &marker;
        for (int w = 0; w < kAllocWords; ++w)
            g_allocs.stack[i][w] = sp[w];
    }
    t_inAllocTrace = false;
}
#endif

struct Samples {
    void *frames[kMaxSamples][kDepth];
    void *pc[kMaxSamples];                  // where the thread was when the signal came
    void *lr[kMaxSamples];                  // link register: the caller, when the thread was inside a leaf function (memcpy)
    quintptr stack[kMaxSamples][kStackWords]; // the words above the stack pointer (stack scan)
    int depth[kMaxSamples];
    double when[kMaxSamples];
    volatile sig_atomic_t count;
};

inline Samples g_samples;                   // zero-initialised static storage, written by the signal handler
inline std::atomic<bool> g_running{false};

// the program counter of the interrupted code, straight from the signal context: it does not depend on the unwinder
// getting through the signal frame (on ARM that is not guaranteed), so every sample has at least its own function
inline void *interruptedPc(void *context)
{
    const ucontext_t *uc = static_cast<const ucontext_t *>(context);
#if defined(__arm__)
    return reinterpret_cast<void *>(uc->uc_mcontext.arm_pc);
#elif defined(__aarch64__)
    return reinterpret_cast<void *>(uc->uc_mcontext.pc);
#elif defined(__x86_64__)
    return reinterpret_cast<void *>(uc->uc_mcontext.gregs[REG_RIP]);
#elif defined(__i386__)
    return reinterpret_cast<void *>(uc->uc_mcontext.gregs[REG_EIP]);
#else
    Q_UNUSED(uc)
    return nullptr;
#endif
}

// the link register of the interrupted code: a leaf assembly function such as memcpy/memset does not touch it, so it
// is the return address into the code that called it
inline void *interruptedLr(void *context)
{
    const ucontext_t *uc = static_cast<const ucontext_t *>(context);
#if defined(__arm__)
    return reinterpret_cast<void *>(uc->uc_mcontext.arm_lr);
#elif defined(__aarch64__)
    return reinterpret_cast<void *>(uc->uc_mcontext.regs[30]);
#else
    Q_UNUSED(uc)
    return nullptr;
#endif
}

inline const quintptr *interruptedSp(void *context)
{
    const ucontext_t *uc = static_cast<const ucontext_t *>(context);
#if defined(__arm__)
    return reinterpret_cast<const quintptr *>(uc->uc_mcontext.arm_sp);
#elif defined(__aarch64__)
    return reinterpret_cast<const quintptr *>(uc->uc_mcontext.sp);
#else
    Q_UNUSED(uc)
    return nullptr;
#endif
}

inline void onSignal(int, siginfo_t *, void *context)
{
    const int savedErrno = errno;
    const int i = g_samples.count;
    if (i < kMaxSamples) {
        timespec ts;
        clock_gettime(CLOCK_BOOTTIME, &ts);
        g_samples.when[i] = ts.tv_sec + ts.tv_nsec / 1e9;
        g_samples.pc[i] = interruptedPc(context);
        g_samples.lr[i] = interruptedLr(context);
        if (const quintptr *sp = interruptedSp(context)) {
            for (int w = 0; w < kStackWords; ++w)
                g_samples.stack[i][w] = sp[w];
        }
        g_samples.depth[i] = backtrace(g_samples.frames[i], kDepth);
        g_samples.count = i + 1;
    }
    errno = savedErrno;
}

// call on the thread to be sampled (main thread), as early as possible
inline void start(int intervalMs)
{
    if (g_running.exchange(true))
        return;
    g_startupSnapshots.store(true);         // the TIMING marks also snapshot the CPU time of every thread from now on

    // the first backtrace() call loads libgcc_s and allocates: do it here, never inside the signal handler
    void *warm[8];
    backtrace(warm, 8);
#ifdef BEDUI_ALLOC_TRACE
    g_allocTrace.store(true);
#endif

    struct sigaction action;
    memset(&action, 0, sizeof(action));
    action.sa_sigaction = onSignal;
    sigemptyset(&action.sa_mask);
    action.sa_flags = SA_RESTART | SA_SIGINFO;
    sigaction(SIGPROF, &action, nullptr);

    const pid_t pid = getpid();
    const pid_t tid = static_cast<pid_t>(syscall(SYS_gettid));
    std::thread([pid, tid, intervalMs]() {
        timespec interval;
        interval.tv_sec = intervalMs / 1000;
        interval.tv_nsec = (intervalMs % 1000) * 1000000L;
        while (g_running.load()) {
            nanosleep(&interval, nullptr);
            if (g_running.load())
                syscall(SYS_tgkill, pid, tid, SIGPROF);
        }
    }).detach();

    qInfo().noquote() << QStringLiteral("PROFILE sampling the main thread every %1 ms").arg(intervalMs);
}

struct Resolved {
    QString name;                           // function, or "<library>+0x<offset>" when the library does not export it
    QString module;                         // library / executable file name, "?" for code without a file (JIT)
    bool exported = false;
};

// "/usr/lib/libQt5Qml.so.5(_ZN13QQmlObjectCreator14createInstanceEiP7QObjectb+0x1b4) [0x76a1b2c4]" -> QQmlObjectCreator::createInstance
inline Resolved resolveLine(const QByteArray &line)
{
    Resolved resolved;
    const int open = line.indexOf('(');
    const int close = open < 0 ? -1 : line.indexOf(')', open);
    if (open < 0 || close < 0) {
        resolved.name = resolved.module = QStringLiteral("?");
        return resolved;
    }

    const QByteArray path = line.left(open);
    resolved.module = QString::fromLocal8Bit(path.mid(path.lastIndexOf('/') + 1));
    if (resolved.module.isEmpty())
        resolved.module = QStringLiteral("?");
    const QByteArray inner = line.mid(open + 1, close - open - 1);      // "_ZN...+0x1b4" or "+0x1234"
    const int plus = inner.lastIndexOf('+');
    const QByteArray symbol = plus >= 0 ? inner.left(plus) : inner;
    if (symbol.isEmpty()) {
        resolved.name = resolved.module + QStringLiteral("+") + QString::fromLatin1(plus >= 0 ? inner.mid(plus + 1) : inner);
        return resolved;
    }

    int status = 0;
    char *demangled = abi::__cxa_demangle(symbol.constData(), nullptr, nullptr, &status);
    QString name = (status == 0 && demangled) ? QString::fromLocal8Bit(demangled) : QString::fromLocal8Bit(symbol);
    free(demangled);
    const int paren = name.indexOf('(');
    if (paren > 0)
        name.truncate(paren);
    resolved.name = name;
    resolved.exported = true;
    return resolved;
}

// addresses of one sample, innermost first: the interrupted pc, then the return addresses of the unwound frames
// (frame 0 is the signal handler itself). Minus one everywhere: a return address, or the pc of a thread that is blocked
// in a system call (it points behind the syscall instruction), can lie just behind the end of its function.
inline QVector<quintptr> sampleAddresses(int sample)
{
    QVector<quintptr> out;
    if (g_samples.pc[sample])
        out.append(reinterpret_cast<quintptr>(g_samples.pc[sample]) - 1);
    for (int f = 1; f < g_samples.depth[sample]; ++f)
        out.append(reinterpret_cast<quintptr>(g_samples.frames[sample][f]) - 1);
    return out;
}

inline bool isWaitFunction(const QString &name)
{
    static const QSet<QString> waits = {
        QStringLiteral("pthread_cond_wait"), QStringLiteral("pthread_cond_timedwait"), QStringLiteral("__poll"),
        QStringLiteral("poll"), QStringLiteral("ppoll"), QStringLiteral("epoll_wait"), QStringLiteral("epoll_pwait"),
        QStringLiteral("clock_nanosleep"), QStringLiteral("nanosleep"), QStringLiteral("usleep"),
        QStringLiteral("sem_wait"), QStringLiteral("sem_timedwait"), QStringLiteral("__lll_lock_wait"),
        QStringLiteral("pthread_mutex_lock"), QStringLiteral("__pthread_mutex_lock")
    };
    return waits.contains(name);
}

// the libraries that only implement waiting; the first frame outside them is who waits
inline bool isWaitWrapperModule(const QString &module)
{
    return module == QLatin1String("libc.so.6") || module == QLatin1String("libpthread.so.0")
            || module == QLatin1String("libQt5Core.so.5") || module == QLatin1String("ld-linux-armhf.so.3")
            || module == QLatin1String("libarmmem-v8l.so") || module == QLatin1String("?");
}

struct ScanGroup {
    int n = 0;
    QHash<QString, int> chains;                          // the nearest callers found on the stack, innermost first
    QHash<QString, int> presence;                        // exported functions found anywhere in the scanned words
};

struct Phase {
    QString from;
    QString to;
    double start = 0;
    double end = 0;
    int frames = 0;
    int samples = 0;
    int busy = 0;
    int waiting = 0;
    int memory = 0;                                      // samples inside memcpy/memset/memmove
    QHash<QString, int> memoryCallers;                   // where those were called from (link register)
    int ld = 0;                                          // samples inside the dynamic linker
    QHash<QString, int> ldCallers;                       // first frame outside it (backtrace)
    int bigCount = 0;                                    // big allocations (BEDUI_ALLOC_TRACE)
    double bigBytes = 0;
    QHash<QString, std::pair<int, double>> bigStacks;    // call stack -> (count, bytes)
    QHash<QString, int> bigPresence;                     // exported function -> allocations with it somewhere on the stack
    QHash<QString, int> bigSizes;                        // exact size of the allocation (and the square image it would hold)
    ScanGroup memScan;                                   // stack scan of the samples inside memcpy/memset
    ScanGroup guiScan;                                   // stack scan of the samples inside libQt5Gui
    QHash<QString, int> busyModules;
    QHash<QString, int> waitKinds;
    QHash<QString, int> self;
    QVector<std::pair<double, QString>> threads;         // cpu seconds in the phase, thread
};

inline QVector<std::pair<int, QString>> sortedCounts(const QHash<QString, int> &counts)
{
    QVector<std::pair<int, QString>> sorted;
    for (auto it = counts.constBegin(); it != counts.constEnd(); ++it)
        sorted.append(std::make_pair(it.value(), it.key()));
    std::sort(sorted.begin(), sorted.end(), [](const std::pair<int, QString> &a, const std::pair<int, QString> &b) {
        return a.first != b.first ? a.first > b.first : a.second < b.second;
    });
    return sorted;
}

// "name 12%, name 8%" for the entries with at least minPercent of the phase's samples
inline QString percentList(const QHash<QString, int> &counts, int total, int minPercent, int maxEntries)
{
    QStringList parts;
    for (const auto &entry : sortedCounts(counts)) {
        const int percent = entry.first * 100 / qMax(1, total);
        if (percent < minPercent || parts.size() >= maxEntries)
            break;
        parts << QStringLiteral("%1 %2%").arg(entry.second.left(200)).arg(percent);
    }
    return parts.join(QStringLiteral(", "));
}

inline void printPhase(const Phase &phase, double origin)
{
    qInfo().noquote() << QStringLiteral("PROFILE ---- %1 s .. %2 s (%3 s) [%4 -> %5]  n=%6 frames=%7")
                         .arg(phase.start - origin, 0, 'f', 2)
                         .arg(phase.end - origin, 0, 'f', 2)
                         .arg(phase.end - phase.start, 0, 'f', 2)
                         .arg(phase.from, phase.to)
                         .arg(phase.samples)
                         .arg(phase.frames);

    if (!phase.threads.isEmpty()) {
        QStringList parts;
        for (const auto &thread : phase.threads) {
            if (thread.first < 0.05 || parts.size() >= 7)
                break;
            parts << QStringLiteral("%1 +%2 s").arg(thread.second).arg(thread.first, 0, 'f', 2);
        }
        qInfo().noquote() << QStringLiteral("PROFILE   threads: ") + parts.join(QStringLiteral(", "));
    }
    const int total = qMax(1, phase.samples);
    qInfo().noquote() << QStringLiteral("PROFILE   main busy  %1% = %2")
                         .arg(phase.busy * 100 / total, 3)
                         .arg(percentList(phase.busyModules, total, 2, 8));
    qInfo().noquote() << QStringLiteral("PROFILE   main waits %1% = %2")
                         .arg(phase.waiting * 100 / total, 3)
                         .arg(percentList(phase.waitKinds, total, 2, 6));
    qInfo().noquote() << QStringLiteral("PROFILE   self: ") + percentList(phase.self, total, 2, 9);
    if (phase.memory * 100 / total >= 3) {
        qInfo().noquote() << QStringLiteral("PROFILE   memcpy/memset %1%, called from: %2")
                             .arg(phase.memory * 100 / total, 3)
                             .arg(percentList(phase.memoryCallers, total, 1, 7));
    }
    if (phase.bigBytes >= 8.0 * 1024 * 1024) {
        QVector<std::pair<double, QString>> stacks;
        for (auto it = phase.bigStacks.constBegin(); it != phase.bigStacks.constEnd(); ++it)
            stacks.append(std::make_pair(it.value().second, it.key()));
        std::sort(stacks.begin(), stacks.end(), [](const std::pair<double, QString> &a, const std::pair<double, QString> &b) {
            return a.first > b.first;
        });
        qInfo().noquote() << QStringLiteral("PROFILE   big allocations (>= %1 KB): %2 for %3 MB")
                             .arg(64).arg(phase.bigCount).arg(phase.bigBytes / (1024 * 1024), 0, 'f', 1);
        for (int i = 0; i < stacks.size() && i < 6; ++i) {
            const auto &count = phase.bigStacks.value(stacks.at(i).second);
            qInfo().noquote() << QStringLiteral("PROFILE     %1 MB in %2 x (avg %3 KB) by %4")
                                 .arg(stacks.at(i).first / (1024 * 1024), 0, 'f', 1).arg(count.first)
                                 .arg(stacks.at(i).first / 1024 / qMax(1, count.first), 0, 'f', 0)
                                 .arg(stacks.at(i).second);
        }
    }
    if (phase.bigBytes >= 8.0 * 1024 * 1024) {
        qInfo().noquote() << QStringLiteral("PROFILE   big allocations, most common sizes: %1")
                             .arg(percentList(phase.bigSizes, phase.bigCount, 2, 12));
        qInfo().noquote() << QStringLiteral("PROFILE   big allocations, on the stack: %1")
                             .arg(percentList(phase.bigPresence, phase.bigCount, 8, 24));
    }
    const ScanGroup *groups[2] = { &phase.memScan, &phase.guiScan };
    const char *groupNames[2] = { "memcpy/memset", "libQt5Gui" };
    for (int g = 0; g < 2; ++g) {
        if (groups[g]->n * 100 / total < 3)
            continue;
        qInfo().noquote() << QStringLiteral("PROFILE   stack scan %1 %2%, nearest callers: %3")
                             .arg(QLatin1String(groupNames[g])).arg(groups[g]->n * 100 / total, 3)
                             .arg(percentList(groups[g]->chains, total, 1, 6));
        qInfo().noquote() << QStringLiteral("PROFILE   stack scan %1, also on the stack: %2")
                             .arg(QLatin1String(groupNames[g]))
                             .arg(percentList(groups[g]->presence, total, 2, 12));
    }
    if (phase.ld * 100 / total >= 5) {
        qInfo().noquote() << QStringLiteral("PROFILE   ld-linux %1%, first frame outside it: %2")
                             .arg(phase.ld * 100 / total, 3)
                             .arg(percentList(phase.ldCallers, total, 1, 8));
    }
}

// memcpy / memset / memmove, the Raspberry Pi replacement library (libarmmem) or libc's own
inline bool isMemoryFunction(const Resolved &resolved)
{
    return resolved.module == QLatin1String("libarmmem-v8l.so") || resolved.name.startsWith(QLatin1String("memcpy"))
            || resolved.name.startsWith(QLatin1String("memset")) || resolved.name.startsWith(QLatin1String("memmove"))
            || resolved.name.startsWith(QLatin1String("__memcpy")) || resolved.name.startsWith(QLatin1String("__memset"));
}

// stops the sampling and prints the report; call on the main thread
inline void reportAndStop()
{
    if (!g_running.exchange(false))
        return;
#ifdef BEDUI_ALLOC_TRACE
    g_allocTrace.store(false);
#endif
    timespec settle;                                        // lets a signal that is already on its way arrive
    settle.tv_sec = 0;
    settle.tv_nsec = 50 * 1000000L;
    nanosleep(&settle, nullptr);
    signal(SIGPROF, SIG_IGN);

    const int stored = g_samples.count;
    const int count = stored < kMaxSamples ? stored : kMaxSamples;

    StartupMark finalMark;                                  // the end of the last phase
    finalMark.what = QStringLiteral("report");
    {
        timespec ts;
        clock_gettime(CLOCK_BOOTTIME, &ts);
        finalMark.boot = ts.tv_sec + ts.tv_nsec / 1e9;
    }
    finalMark.frames = g_startupFrames.load();
    finalMark.threads = readStartupThreads();

    QVector<StartupMark> marks;
    {
        QMutexLocker locker(&startupMarkMutex());
        marks = startupMarkList();
    }
    std::sort(marks.begin(), marks.end(), [](const StartupMark &a, const StartupMark &b) { return a.boot < b.boot; });
    if (count == 0 || marks.isEmpty()) {
        qInfo().noquote() << QStringLiteral("PROFILE no samples (%1) or marks (%2)").arg(count).arg(marks.size());
        return;
    }
    marks.append(finalMark);

    // one backtrace_symbols() call for all distinct addresses
    QHash<quintptr, int> index;
    QVector<void *> addresses;
    for (int s = 0; s < count; ++s) {
        QVector<quintptr> sample = sampleAddresses(s);
        if (g_samples.lr[s])
            sample.append(reinterpret_cast<quintptr>(g_samples.lr[s]) - 1);
        for (quintptr address : qAsConst(sample)) {
            if (!index.contains(address)) {
                index.insert(address, addresses.size());
                addresses.append(reinterpret_cast<void *>(address));
            }
        }
    }
    QVector<Resolved> resolved(addresses.size());
    if (char **lines = backtrace_symbols(addresses.data(), addresses.size())) {
        for (int i = 0; i < addresses.size(); ++i)
            resolved[i] = resolveLine(QByteArray(lines[i]));
        free(lines);
    }

    // stack scan: the backtrace does not unwind through memcpy/memset or the Qt libraries here, so for the samples
    // inside memcpy/memset and libQt5Gui the words on the stack that point into code are looked at. The nearest ones are
    // mostly the return addresses of the callers; stale words make it approximate, but the same caller shows up in
    // many samples. Non-exported code shows as "<library>+0x<offset rounded to 4 KB>".
    QVector<std::pair<quintptr, quintptr>> codeRanges;
    if (FILE *maps = fopen("/proc/self/maps", "r")) {
        char mapLine[512];
        while (fgets(mapLine, sizeof(mapLine), maps)) {
            unsigned long from = 0, to = 0;
            char perms[8] = { 0 };
            if (sscanf(mapLine, "%lx-%lx %7s", &from, &to, perms) == 3 && perms[2] == 'x')
                codeRanges.append(std::make_pair(static_cast<quintptr>(from), static_cast<quintptr>(to)));
        }
        fclose(maps);
    }
    auto isCode = [&](quintptr word) {
        for (const auto &range : qAsConst(codeRanges)) {
            if (word >= range.first && word < range.second)
                return true;
        }
        return false;
    };
    QVector<QVector<quintptr>> scanWords(count);
    QVector<void *> more;
    for (int s = 0; s < count; ++s) {
        const QVector<quintptr> sample = sampleAddresses(s);
        if (sample.isEmpty())
            continue;
        const Resolved &leaf = resolved[index.value(sample.first())];
        if (!isMemoryFunction(leaf) && leaf.module != QLatin1String("libQt5Gui.so.5"))
            continue;
        for (int w = 0; w < kStackWords; ++w) {
            const quintptr word = g_samples.stack[s][w];
            if (!isCode(word))
                continue;
            const quintptr address = word - 1;
            scanWords[s].append(address);
            if (!index.contains(address)) {
                index.insert(address, addresses.size() + more.size());
                more.append(reinterpret_cast<void *>(address));
            }
        }
    }
    if (!more.isEmpty()) {
        const int firstNew = resolved.size();
        resolved.resize(firstNew + more.size());
        if (char **lines = backtrace_symbols(more.data(), more.size())) {
            for (int i = 0; i < more.size(); ++i)
                resolved[firstNew + i] = resolveLine(QByteArray(lines[i]));
            free(lines);
        }
    }

    // phases: [0] = the whole run, then one per pair of marks (the last mark ends at the report)
    const pid_t mainTid = getpid();
    QVector<Phase> phases;
    for (int m = -1; m + 1 < marks.size(); ++m) {
        const StartupMark &first = m < 0 ? marks.first() : marks[m];
        const StartupMark &last = m < 0 ? marks.last() : marks[m + 1];
        Phase phase;
        phase.from = m < 0 ? QStringLiteral("first mark") : first.what;
        phase.to = last.what;
        phase.start = first.boot;
        phase.end = last.boot;
        phase.frames = last.frames - first.frames;
        if (!first.threads.isEmpty() && !last.threads.isEmpty()) {
            QHash<int, double> before;
            for (const StartupThreadCpu &thread : first.threads)
                before.insert(thread.tid, thread.cpu);
            for (const StartupThreadCpu &thread : last.threads) {
                const QString name = thread.tid == mainTid ? thread.name + QStringLiteral("(main)")
                                                           : thread.name + QStringLiteral("#") + QString::number(thread.tid);
                phase.threads.append(std::make_pair(thread.cpu - before.value(thread.tid, 0.0), name));
            }
            std::sort(phase.threads.begin(), phase.threads.end(),
                      [](const std::pair<double, QString> &a, const std::pair<double, QString> &b) { return a.first > b.first; });
        }
        phases.append(phase);
    }

#ifdef BEDUI_ALLOC_TRACE
    // big allocations: resolve their stacks and add them to the phases they happened in
    {
        const int allocCount = qMin<int>(g_allocs.count.load(), kMaxAllocs);
        QHash<quintptr, int> allocIndex;
        QVector<void *> allocAddresses;
        QVector<QVector<quintptr>> allocWords(allocCount);
        for (int a = 0; a < allocCount; ++a) {
            for (int w = 0; w < kAllocWords; ++w) {
                const quintptr word = g_allocs.stack[a][w];
                if (!isCode(word))
                    continue;
                const quintptr address = word - 1;
                allocWords[a].append(address);
                if (!allocIndex.contains(address)) {
                    allocIndex.insert(address, allocAddresses.size());
                    allocAddresses.append(reinterpret_cast<void *>(address));
                }
            }
        }
        QVector<Resolved> allocResolved(allocAddresses.size());
        if (char **lines = backtrace_symbols(allocAddresses.data(), allocAddresses.size())) {
            for (int i = 0; i < allocAddresses.size(); ++i)
                allocResolved[i] = resolveLine(QByteArray(lines[i]));
            free(lines);
        }
        for (int a = 0; a < allocCount; ++a) {
            QStringList chain;
            QSet<QString> present;
            for (int f = 0; f < allocWords[a].size(); ++f) {
                const Resolved &frame = allocResolved[allocIndex.value(allocWords[a].at(f))];
                if (frame.module == QLatin1String("libc.so.6") || frame.module == QLatin1String("libpthread.so.0")
                        || frame.module == QLatin1String("libstdc++.so.6") || frame.module == QLatin1String("?")
                        || frame.name.contains(QLatin1String("noteAlloc")) || frame.name == QLatin1String("malloc")
                        || frame.name == QLatin1String("calloc") || frame.name == QLatin1String("realloc"))
                    continue;
                const QString label = frame.exported ? frame.name
                                                     : frame.name.left(qMax(0, frame.name.size() - 3)) + QStringLiteral("xxx");
                if (frame.exported)
                    present.insert(label);
                if (chain.size() < 6 && (chain.isEmpty() || chain.last() != label))
                    chain << label;
            }
            const QString key = chain.isEmpty() ? QStringLiteral("(unknown)") : chain.join(QStringLiteral(" < "));
            auto addAlloc = [&](Phase &phase) {
                ++phase.bigCount;
                phase.bigBytes += g_allocs.size[a];
                for (const QString &name : qAsConst(present))
                    ++phase.bigPresence[name];
                ++phase.bigSizes[QStringLiteral("%1 B (~%2 px square)").arg(g_allocs.size[a])
                                 .arg(qRound(std::sqrt(g_allocs.size[a] / 4.0)))];
                auto &entry = phase.bigStacks[key];
                ++entry.first;
                entry.second += g_allocs.size[a];
            };
            addAlloc(phases[0]);
            for (int p = 1; p < phases.size(); ++p) {
                if (g_allocs.when[a] >= phases[p].start && g_allocs.when[a] < phases[p].end) {
                    addAlloc(phases[p]);
                    break;
                }
            }
        }
    }
#endif
    for (int s = 0; s < count; ++s) {
        const QVector<quintptr> sample = sampleAddresses(s);
        if (sample.isEmpty())
            continue;
        const Resolved &leaf = resolved[index.value(sample.first())];
        QString lrCaller;                                   // the code that called a leaf function such as memset
        if (g_samples.lr[s] && isMemoryFunction(leaf))
            lrCaller = resolved[index.value(reinterpret_cast<quintptr>(g_samples.lr[s]) - 1)].name;

        // a sleep in the first frames of the backtrace: the pc itself can be inside the syscall wrapper, without a name
        QString sleepName;
        int sleepFrame = 0;
        for (int f = 0; f < sample.size() && f < 6; ++f) {
            const QString &frameName = resolved[index.value(sample.at(f))].name;
            if (frameName == QLatin1String("usleep") || frameName == QLatin1String("nanosleep")
                    || frameName == QLatin1String("clock_nanosleep") || frameName == QLatin1String("sleep")) {
                sleepName = frameName;
                sleepFrame = f;
                break;
            }
        }

        // the dynamic linker (symbol lookup / library loading): who asked for it
        QString ldCaller;
        if (leaf.module == QLatin1String("ld-linux-armhf.so.3")) {
            ldCaller = QStringLiteral("unknown");
            for (int f = 1; f < sample.size(); ++f) {
                const Resolved &frame = resolved[index.value(sample.at(f))];
                if (frame.module != QLatin1String("ld-linux-armhf.so.3") && frame.module != QLatin1String("?")) {
                    ldCaller = frame.name;
                    break;
                }
            }
        }

        int scanGroup = -1;                                 // 0 = memcpy/memset, 1 = libQt5Gui
        QString scanChain;
        QSet<QString> scanPresent;
        if (!scanWords[s].isEmpty()) {
            scanGroup = isMemoryFunction(leaf) ? 0 : 1;
            QStringList chain;
            int candidates = 0;
            for (quintptr address : qAsConst(scanWords[s])) {
                const Resolved &frame = resolved[index.value(address)];
                if (frame.module == QLatin1String("libc.so.6") || frame.module == QLatin1String("libpthread.so.0")
                        || frame.module == QLatin1String("libarmmem-v8l.so") || frame.module == QLatin1String("ld-linux-armhf.so.3")
                        || frame.module == QLatin1String("?"))
                    continue;
                const QString label = frame.exported ? frame.name
                                                     : frame.name.left(qMax(0, frame.name.size() - 3)) + QStringLiteral("xxx");
                if (chain.size() < 3 && (chain.isEmpty() || chain.last() != label))
                    chain << label;
                if (frame.exported)
                    scanPresent.insert(label);
                if (++candidates >= 40)
                    break;
            }
            scanChain = chain.isEmpty() ? QStringLiteral("(nothing)") : chain.join(QStringLiteral(" < "));
        }

        auto add = [&](Phase &phase) {
            ++phase.samples;
            if (!sleepName.isEmpty() || isWaitFunction(leaf.name)) {
                ++phase.waiting;
                QString waiter = QStringLiteral("unknown");
                // a sleep is reported with its caller even when that is QtCore (QThread::msleep); other waits skip QtCore
                for (int f = sleepName.isEmpty() ? 1 : sleepFrame + 1; f < sample.size(); ++f) {
                    const Resolved &frame = resolved[index.value(sample.at(f))];
                    const bool wrapper = sleepName.isEmpty() ? isWaitWrapperModule(frame.module)
                                                             : (frame.module == QLatin1String("libc.so.6")
                                                                || frame.module == QLatin1String("libpthread.so.0")
                                                                || frame.module == QLatin1String("?"));
                    if (!wrapper) {
                        waiter = frame.exported ? frame.name : frame.module;
                        break;
                    }
                }
                ++phase.waitKinds[(sleepName.isEmpty() ? leaf.name : sleepName) + QStringLiteral(" <- ") + waiter];
            } else {
                ++phase.busy;
                ++phase.busyModules[leaf.module];
                ++phase.self[leaf.name];
                if (!lrCaller.isEmpty()) {
                    ++phase.memory;
                    ++phase.memoryCallers[lrCaller];
                }
                if (!ldCaller.isEmpty()) {
                    ++phase.ld;
                    ++phase.ldCallers[ldCaller];
                }
                if (scanGroup >= 0) {
                    ScanGroup &group = scanGroup == 0 ? phase.memScan : phase.guiScan;
                    ++group.n;
                    ++group.chains[scanChain];
                    for (const QString &name : qAsConst(scanPresent))
                        ++group.presence[name];
                }
            }
        };
        add(phases[0]);
        for (int p = 1; p < phases.size(); ++p) {
            if (g_samples.when[s] >= phases[p].start && g_samples.when[s] < phases[p].end) {
                add(phases[p]);
                break;
            }
        }
    }

    const double origin = marks.first().boot;
    const double secondsPerSample = qMax(0.001, (phases[0].end - origin) / qMax(1, count));
    qInfo().noquote() << QStringLiteral("PROFILE ======== %1 samples, %2 s; the whole run first, then the phases between the TIMING marks (phases under 0.4 s are skipped)")
                         .arg(count).arg(phases[0].end - origin, 0, 'f', 1);
    for (int p = 0; p < phases.size(); ++p) {
        if (p > 0 && phases[p].samples * secondsPerSample < 0.4)
            continue;
        printPhase(phases[p], origin);
    }
    qInfo().noquote() << QStringLiteral("PROFILE ======== end");
}

} // namespace startupprofile

#ifdef BEDUI_ALLOC_TRACE
// The executable's malloc/calloc/realloc take over from libc's for every library (symbol interposition); they only note
// big allocations while the sampler runs and forward to glibc's own. free/memalign stay libc's. Remove
// `DEFINES += BEDUI_ALLOC_TRACE` from BedUI.pro after the measurement.
extern "C" {
void *__libc_malloc(size_t size);
void *__libc_calloc(size_t count, size_t size);
void *__libc_realloc(void *pointer, size_t size);

__attribute__((used, noinline)) void *malloc(size_t size)
{
    startupprofile::noteAlloc(size);
    return __libc_malloc(size);
}

__attribute__((used, noinline)) void *calloc(size_t count, size_t size)
{
    startupprofile::noteAlloc(count * size);
    return __libc_calloc(count, size);
}

__attribute__((used, noinline)) void *realloc(void *pointer, size_t size)
{
    startupprofile::noteAlloc(size);
    return __libc_realloc(pointer, size);
}
}
#endif

#else // !Q_OS_LINUX

namespace startupprofile {
inline void start(int) {}
inline void reportAndStop() {}
}

#endif

#endif // STARTUPPROFILE_H
