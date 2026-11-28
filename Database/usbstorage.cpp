#include "usbstorage.h"

#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QProcess>
#include <QStorageInfo>
#include <QStringList>

namespace UsbStorage
{

bool mount(bool &mountedByUs)
{
    mountedByUs = false;

    auto isMounted = []() {
        const QStorageInfo info(kPath);
        return info.isValid() && info.isReady()
                && QDir::cleanPath(info.rootPath()) == kPath;
    };

    if (isMounted())
        return true;

    QDir().mkpath(kPath);

    // same search as SetupWizard (Upgrade::mount): /dev/sdXN, plus the bare device for flashes without a partition table
    for (char disk = 'a'; disk <= 'z'; ++disk) {
        QStringList candidates;
        for (int part = 1; part <= 9; ++part)
            candidates << QStringLiteral("/dev/sd%1%2").arg(disk).arg(part);
        candidates << QStringLiteral("/dev/sd%1").arg(disk);

        for (const QString &dev : candidates) {
            if (!QFileInfo::exists(dev))
                continue;
            if (QProcess::execute(QStringLiteral("mount"), { dev, kPath }) == 0) {
                qDebug() << "[USB] mounted" << dev << "on" << kPath;
                mountedByUs = true;
                return true;
            }
        }
    }
    return false;
}

void sync()
{
    QProcess::execute(QStringLiteral("sync"));
}

void umount()
{
    sync();
    QProcess::execute(QStringLiteral("umount"), { kPath });
}

} // namespace UsbStorage
