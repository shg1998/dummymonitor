#ifndef SERVICE_H
#define SERVICE_H
#include <QProcess>

auto startServiceIfNeeded = [](const QString &serviceName) {
    QProcess process;
    process.start("systemctl", QStringList() << "is-active" << "--quiet" << serviceName);
    process.waitForFinished();
    if (process.exitCode() != 0) { // سرویس غیرفعال است
        QProcess::execute("sudo systemctl unmask " + serviceName);
        QProcess::execute("sudo systemctl start " + serviceName);
    }
};

#endif // SERVICE_H
