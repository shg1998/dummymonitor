
#include <QProcess>
#include <QProcessEnvironment>
#include <QMap>
#include <QFileInfo>
#include <QDebug>
#include <QThread>
#include <QTimer>
#include "MetaTypeRegistrar.h"
#include "cu.h"
#include <unistd.h>
#include <signal.h>
#include <sys/prctl.h>

// Service started by BedCU: gets SIGTERM when BedCU exits for any reason (systemctl stop, Qt Creator stop, crash).
// Before, services were started with startDetached (parent = init) and stayed running after BedCU was stopped.
class ServiceProcess : public QProcess
{
public:
    explicit ServiceProcess(QObject *parent = nullptr) : QProcess(parent)
    {
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        setChildProcessModifier([]() { prctl(PR_SET_PDEATHSIG, SIGTERM); });
#endif
    }

protected:
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    void setupChildProcess() override { prctl(PR_SET_PDEATHSIG, SIGTERM); }
#endif
};

QMap<QString, QProcess*> processes;

// output of service goes to output of BedCU (journal / Qt Creator), no pipe that can block the service
bool launchService(QProcess *p, const QString &name, const QString &path) {
    p->setProgram(path);
    p->setProcessChannelMode(QProcess::ForwardedChannels);

    QObject::connect(p, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                     [name](int exitCode, QProcess::ExitStatus status) {
        qWarning() << "Service" << name << "exited, code:" << exitCode
                   << (status == QProcess::CrashExit ? "(crash)" : "");
    });

    p->start();
    if (!p->waitForStarted(3000)) {
        qCritical() << "Failed to start" << name << p->errorString();
        delete p;
        return false;
    }

    processes[name] = p;
    return true;
}

// ---- اجرای سرویس بدون UI ----
void startService(const QString &name, const QString &path) {
    if (!QFile::exists(path)) {
        qCritical() << "File not found:" << path;
        return;
    }

    if (launchService(new ServiceProcess(), name, path))
        qInfo() << "Started" << name;
}

// ---- پیدا کردن TTY آزاد ----
int findFreeTty(int start = 2, int end = 6) {
    for (int tty = start; tty <= end; ++tty) {
        QProcess p;
        p.start("ps", {"-ef"});
        p.waitForFinished(500);
        QString output = p.readAllStandardOutput();
        if (!output.contains(QString("tty%1").arg(tty))) {
            qInfo() << "Found free TTY:" << tty;
            return tty;
        }
    }
    return -1;
}

// ---- اجرای Weston در صورت نیاز ----
bool startWestonIfNeeded() {
    // بررسی اینکه Weston در حال اجراست یا خیر
    QProcess p;
    p.start("pgrep", {"weston"});
    p.waitForFinished(500);
    if (!p.readAllStandardOutput().trimmed().isEmpty()) {
        qInfo() << "Weston already running.";
        return true;
    }

    int tty = 2;//findFreeTty();
    if (tty == -1) {
        qWarning() << "No free TTY found for Weston!";
        return false;
    }

    qInfo() << "Starting Weston on tty" << tty;

    // تنظیم دسترسی tty
    QProcess::execute("sudo", {"chown", "root:tty", QString("/dev/tty%1").arg(tty)});
    QProcess::execute("sudo", {"chmod", "620", QString("/dev/tty%1").arg(tty)});

    // اجرای Weston detached
    QProcess *weston = new QProcess();
    weston->setProgram("weston");
    weston->setArguments({
                             "--backend=drm-backend.so",
                             QString("--tty=%1").arg(tty),
                             "--idle-time=0",
                             "--shell=kiosk-shell.so"
                         });
    if (!weston->startDetached()) {
        qCritical() << "Failed to start Weston!";
        delete weston;
        return false;
    }

    // ۲ ثانیه صبر برای آماده شدن Wayland
    QThread::sleep(2);
    return true;
}

// ---- اجرای سرویس UI روی Wayland ----
// در بوت اول ممکن است Weston هنوز "activating" باشد یا سوکت wayland ساخته نشده باشد؛
// به جای یک بار چک کردن و رها کردن، هر 500ms دوباره امتحان می‌کنیم (حداکثر 60 ثانیه)
void startServiceWayland(const QString &name, const QString &path, int attempt = 0) {
    if (!QFileInfo::exists(path)) {
        qCritical() << "File not found:" << path;
        return;
    }

    const int maxAttempts = 120;

    QProcess pCheck;
    pCheck.start("systemctl", {"is-active", "weston"});
    pCheck.waitForFinished(1000);
    QString out = QString::fromUtf8(pCheck.readAllStandardOutput()).trimmed();
    bool westonActive = (out == "active");
    // اگر دسترسی به /run/weston نداشته باشیم سوکت دیده نمی‌شود؛ بعد از 5 ثانیه active بودن، بدون آن هم اجرا کن
    bool socketReady = QFileInfo::exists("/run/weston/wayland-0") || attempt >= 10;

    if (!westonActive || !socketReady) {
        if (attempt >= maxAttempts) {
            qCritical() << "Weston is not ready (" << out << "). Cannot start UI:" << name;
            return;
        }
        if (attempt == 0)
            qWarning() << "Weston is not ready yet (" << out << "), waiting to start UI:" << name;
        QTimer::singleShot(500, [name, path, attempt]() {
            startServiceWayland(name, path, attempt + 1);
        });
        return;
    }

    QProcess *p = new ServiceProcess();
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();

    // محیط مورد نیاز برای Qt Wayland client مطابق systemd Weston
    env.insert("XDG_RUNTIME_DIR", "/run/weston");  // مطابق RuntimeDirectory
    env.insert("WAYLAND_DISPLAY", "wayland-0");
    env.insert("QT_QPA_PLATFORM", "wayland");
    env.insert("QT_PLUGIN_PATH", "/usr/lib/arm-linux-gnueabihf/qt5/plugins");
    env.insert("QT_QPA_PLATFORM_PLUGIN_PATH",
               "/usr/lib/arm-linux-gnueabihf/qt5/plugins/platforms");
    env.insert("QT_WAYLAND_CLIENT_BUFFER_INTEGRATION", "wayland-egl");


    p->setProcessEnvironment(env);

    if (launchService(p, name, path))
        qInfo() << "Started UI service on Weston:" << name;
}

// On the device systemd (saadatAutoStart*.service) already starts every Bed* service.
// Spawning them again from here runs each one twice (~19 processes instead of 10) and about doubles the UI load time.
// So BedCU spawns the services only for manual runs (Qt Creator, terminal): systemd always sets INVOCATION_ID
// for its services, a manual run does not have it. Force it with BEDCU_SPAWN_SERVICES=1 (always) or =0 (never).
static bool shouldSpawnServices()
{
    const QByteArray forced = qgetenv("BEDCU_SPAWN_SERVICES");
    if (!forced.isEmpty())
        return forced != "0";
    return !qEnvironmentVariableIsSet("INVOCATION_ID");
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    SharedLib::registerMetaTypes();

    Cu Cu;
    Cu.initConnections();

    if (shouldSpawnServices()) {
        startServiceWayland("BedUI", "/home/Monitor/BedUI");
        startServiceWayland("BedUIS", "/home/Monitor/BedUIS");


        startService("BedPrph", "/home/Monitor/BedPrph");

        startService("BedAB", "/home/Monitor/BedAB");
        startService("BedSP", "/home/Monitor/BedSP");

        startService("BedALM", "/home/Monitor/BedALM");
        startService("BedDB", "/home/Monitor/BedDB");
        startService("BedNET", "/home/Monitor/BedNET");
        startService("BedREC", "/home/Monitor/BedREC");
    } else {
        qInfo() << "Started by systemd: the Bed* services are started by their own units, BedCU does not spawn them";
    }


    return app.exec();
}
