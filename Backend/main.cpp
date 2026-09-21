
#include <QProcess>
#include <QProcessEnvironment>
#include <QMap>
#include <QFileInfo>
#include <QDebug>
#include <QThread>
#include "MetaTypeRegistrar.h"
#include "cu.h"
#include <unistd.h>

QMap<QString, QProcess*> processes;

// ---- اجرای سرویس بدون UI ----
void startService(const QString &name, const QString &path) {
    if (!QFile::exists(path)) {
        qCritical() << "File not found:" << path;
        return;
    }

    QProcess *p = new QProcess();
    QObject::connect(p, &QProcess::readyReadStandardOutput, [p, name]() {
        qDebug().noquote() << "[" << name << "]" << p->readAllStandardOutput();
    });
    QObject::connect(p, &QProcess::readyReadStandardError, [p, name]() {
        qDebug().noquote() << "[" << name << "][ERR]" << p->readAllStandardError();
    });

    p->setProgram(path);
    p->setProcessChannelMode(QProcess::MergedChannels);

    if (!p->startDetached()) {
        qCritical() << "Failed to start" << name;
        delete p;
        return;
    }

    processes[name] = p;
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
void startServiceWayland(const QString &name, const QString &path) {
    if (!QFileInfo::exists(path)) {
        qCritical() << "File not found:" << path;
        return;
    }

    // فقط چک کنیم که Weston بالا است
    QProcess pCheck;
    pCheck.start("systemctl", {"is-active", "weston"});
    pCheck.waitForFinished(1000);
    QString out = QString::fromUtf8(pCheck.readAllStandardOutput()).trimmed();
    if (out != "active") {
        qWarning() << "Weston is not running. Cannot start UI:" << name;
        return;
    }

    QProcess *p = new QProcess();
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

    QObject::connect(p, &QProcess::readyReadStandardOutput, [p, name]() {
        qDebug().noquote() << "[" << name << "]" << p->readAllStandardOutput();
    });
    QObject::connect(p, &QProcess::readyReadStandardError, [p, name]() {
        qDebug().noquote() << "[" << name << "][ERR]" << p->readAllStandardError();
    });

    p->setProgram(path);
    p->setProcessChannelMode(QProcess::MergedChannels);

    if (!p->startDetached()) {
        qCritical() << "Failed to start UI service:" << name;
        delete p;
        return;
    }

    processes[name] = p;
    qInfo() << "Started UI service on Weston:" << name;
}
int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    SharedLib::registerMetaTypes();

    Cu Cu;
    Cu.initConnections();

    startServiceWayland("BedUI", "/home/Monitor/BedUI");
    startServiceWayland("BedUIS", "/home/Monitor/BedUIS");


    startService("BedPrph", "/home/Monitor/BedPrph");

    startService("BedAB", "/home/Monitor/BedAB");
    startService("BedSP", "/home/Monitor/BedSP");

    startService("BedALM", "/home/Monitor/BedALM");
    startService("BedDB", "/home/Monitor/BedDB");
    startService("BedNET", "/home/Monitor/BedNET");
    startService("BedREC", "/home/Monitor/BedREC");


    return app.exec();
}
