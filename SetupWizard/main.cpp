#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QProcess>
#include <QTimer>
#include <testmanager.h>
#include <systeminfo.h>
#include "SettingsManager.h"
#include "qqmlcontext.h"
#include "qsystemdatetime.h"
#include "TerminalProcess.h"
#include "network.h"
#include "upgrade.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QTimer::singleShot(0, []() {
        QFile::remove("/root/.config/SAADAT.CO/setup_done");

        QProcess::execute("/bin/bash", QStringList() << "/home/Monitor/stopAllService.sh");
    });

    QString version = QString("Version %1.%2.%3 (Build %4)")
            .arg(APP_MAJOR)
            .arg(APP_MINOR)
            .arg(APP_BUILD)
            .arg(BUILD_TIME);

    qDebug() << "📢 "<<version;




    QQmlApplicationEngine engine;

    qmlRegisterSingletonInstance<QSystemDateTime>("QDateTime", 1, 0, "SystemDateTime", QSystemDateTime::instance());
    qmlRegisterSingletonInstance<SettingsManager>("QSetting", 1, 0, "SettingsManager", SettingsManager::instance());
    qmlRegisterType<TerminalProcess>("CustomTerminal", 1, 0, "TerminalProcess");

    qmlRegisterType<NetworkManager>("NetworkModule", 1, 0, "NetworkManager");
    qmlRegisterType<TestManager>("TestModule", 1, 0, "TestManager");
    qmlRegisterType<SystemInfo>("SystemInfo", 1, 0, "SystemInfo");


    Upgrade upgrade;
    TerminalProcess terminalProcess;



    engine.rootContext()->setContextProperty("upgrade", &upgrade);
    engine.rootContext()->setContextProperty("terminalProcess", &terminalProcess);
    engine.rootContext()->setContextProperty("appVersion", version);
    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));

    return app.exec();
}
