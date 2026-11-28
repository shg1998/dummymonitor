#ifndef STARTUPTIMING_H
#define STARTUPTIMING_H

#include <QDebug>
#include <QDir>
#include <QFile>
#include <QMutex>
#include <QMutexLocker>
#include <QString>
#include <QStringList>
#include <QVector>

#include <atomic>

#ifdef Q_OS_LINUX
#include <dirent.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <time.h>
#include <unistd.h>
#endif

// Startup timing marks, one journal line per mark:
//   TIMING <what>: boot=<seconds since kernel start> cpu=<cpu seconds used by this process so far> mhz=<cpu0 clock> temp=<soc C>
// boot puts the marks of BedUI, BedUIS and the other services on one time line,
// cpu tells waiting (replica, other processes) from real work (QML build) between two marks,
// mhz and temp show if the board runs slow (governor not ramping up, thermal throttling).
// Read them with: journalctl -b -u <BedUI service> | grep TIMING
#ifdef Q_OS_LINUX
inline QString readSysValue(const char *path, int divisor)
{
    QFile file(QString::fromLatin1(path));
    if (!file.open(QIODevice::ReadOnly))
        return QStringLiteral("?");
    bool ok = false;
    const int value = file.readAll().trimmed().toInt(&ok);
    return ok ? QString::number(value / divisor) : QStringLiteral("?");
}
#endif

// CPU seconds used so far by one thread of this process
struct StartupThreadCpu {
    int tid = 0;
    QString name;
    double cpu = 0;
};

// Every mark is kept too, with a snapshot of the CPU time of every thread and the number of frames swapped so far:
// the startup sampler (startupprofile.h) reports what each thread did between two marks. The snapshots are only taken
// when the sampler is on (BEDUI_SAMPLE), the list of marks is always kept (a few entries).
struct StartupMark {
    QString what;
    double boot = 0;
    int frames = 0;
    QVector<StartupThreadCpu> threads;
};

inline std::atomic<int> g_startupFrames{0};              // counted by main.cpp on every frameSwapped when sampling
inline std::atomic<bool> g_startupSnapshots{false};      // set by startupprofile::start()

inline QMutex &startupMarkMutex()
{
    static QMutex mutex;
    return mutex;
}

inline QVector<StartupMark> &startupMarkList()
{
    static QVector<StartupMark> marks;
    return marks;
}

// /proc/self/task/<tid>/stat: "<tid> (<name>) <state> ... utime(14) stime(15) ..." in clock ticks
inline QVector<StartupThreadCpu> readStartupThreads()
{
    QVector<StartupThreadCpu> threads;
#ifdef Q_OS_LINUX
    const double ticks = double(sysconf(_SC_CLK_TCK));
    const QStringList tids = QDir(QStringLiteral("/proc/self/task")).entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QString &tid : tids) {
        QFile file(QStringLiteral("/proc/self/task/%1/stat").arg(tid));
        if (!file.open(QIODevice::ReadOnly))
            continue;
        const QByteArray line = file.readAll();
        const int open = line.indexOf('(');
        const int close = line.lastIndexOf(')');
        if (open < 0 || close < open)
            continue;
        const QList<QByteArray> rest = line.mid(close + 2).split(' ');      // starts at field 3 (state)
        if (rest.size() < 13)
            continue;
        StartupThreadCpu thread;
        thread.tid = tid.toInt();
        thread.name = QString::fromLocal8Bit(line.mid(open + 1, close - open - 1));
        thread.cpu = (rest.at(11).toLongLong() + rest.at(12).toLongLong()) / ticks;
        threads.append(thread);
    }
#endif
    return threads;
}

// CPU priority (nice value) of every thread of this process. While the UI starts, Weston, the splash (BedUIS) and the
// seven backend services start at the same time on the four cores, and the main thread of this process got only about
// two thirds of the time it could run (cpu time against wall time in the startup profile). QThread::setPriority does
// nothing for a normal (SCHED_OTHER) thread, so the nice value is set directly: main() raises it, the touch-ready point
// of the startup (main.qml) puts it back (threads created in between inherit it, so all threads are walked).
// BEDUI_NICE=<value> changes the value (default -10), BEDUI_NICE=0 switches it off.
inline void setStartupNice(int value)
{
#ifdef Q_OS_LINUX
    if (DIR *tasks = opendir("/proc/self/task")) {
        while (const dirent *entry = readdir(tasks)) {
            const int tid = atoi(entry->d_name);
            if (tid > 0)
                setpriority(PRIO_PROCESS, static_cast<id_t>(tid), value);   // fails quietly without the right to lower it
        }
        closedir(tasks);
    }
#else
    Q_UNUSED(value)
#endif
}

inline int startupNiceValue()
{
    return qEnvironmentVariableIsSet("BEDUI_NICE") ? qEnvironmentVariableIntValue("BEDUI_NICE") : -10;
}

inline void logStartupMark(const QString &what)
{
#ifdef Q_OS_LINUX
    auto seconds = [](clockid_t clock) {
        timespec ts;
        clock_gettime(clock, &ts);
        return ts.tv_sec + ts.tv_nsec / 1e9;
    };
    {
        StartupMark mark;
        mark.what = what;
        mark.boot = seconds(CLOCK_BOOTTIME);
        mark.frames = g_startupFrames.load();
        if (g_startupSnapshots.load())
            mark.threads = readStartupThreads();
        QMutexLocker locker(&startupMarkMutex());   // marks also come from the render thread
        startupMarkList().append(mark);
    }
    qInfo().noquote() << QStringLiteral("TIMING %1: boot=%2 cpu=%3 mhz=%4 temp=%5")
                         .arg(what)
                         .arg(seconds(CLOCK_BOOTTIME), 0, 'f', 2)
                         .arg(seconds(CLOCK_PROCESS_CPUTIME_ID), 0, 'f', 2)
                         .arg(readSysValue("/sys/devices/system/cpu/cpu0/cpufreq/scaling_cur_freq", 1000))
                         .arg(readSysValue("/sys/class/thermal/thermal_zone0/temp", 1000));
#else
    Q_UNUSED(what)
#endif
}

// BedUIS (WaveEngine) shows the startup splash and ends it when this file appears: BedUI calls it (dsDevice.uiRevealed(),
// main.qml) at the moment it reveals its finished UI. Before that the whole BedUI window is transparent and BedUIS's
// splash, which runs in its own process and keeps moving while this one is busy, is what the user sees.
// The folder is the one both processes get from BedCU / systemd (XDG_RUNTIME_DIR); BedUIS only counts a marker written
// after it started. Keep the two paths in sync with WaveEngine/UI/wavewindow.cpp (uiVisibleMarkerPaths).
inline void writeUiVisibleMarker()
{
    QStringList paths;
    const QString runtime = qEnvironmentVariable("XDG_RUNTIME_DIR");
    if (!runtime.isEmpty())
        paths << runtime + QStringLiteral("/bedui-ui-visible");
    paths << QDir::tempPath() + QStringLiteral("/bedui-ui-visible");

    for (const QString &path : qAsConst(paths)) {
        QFile file(path);
        if (file.open(QIODevice::WriteOnly | QIODevice::Truncate))
            file.write("1");
    }
    logStartupMark(QStringLiteral("ui marker written for BedUIS"));
}

#endif // STARTUPTIMING_H
