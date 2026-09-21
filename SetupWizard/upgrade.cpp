#include "upgrade.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QDebug>

Upgrade::Upgrade(QObject *parent) : QObject(parent) {}

void Upgrade::start()
{
    emit logMessage("Upgrade start");

    if (!mount())
    {
        emit logMessage("USB not available");
        return;
    }

    if (!copyApps())
    {
        emit logMessage("No valid applications found!");
        umount();
        return;
    }

    if (!resetDatabase())
    {
        emit logMessage("Database reset failed!");
        umount();
        return;
    }

    emit logMessage("Upgrade SUCCESS");
    umount();
}
bool Upgrade::isUsbMounted() const
{
    return QDir(usbPath).exists() &&
           QDir(usbPath).entryList(QDir::NoDotAndDotDot).size() > 0;
}

bool Upgrade::mount()
{
    if (isUsbMounted())
    {
        emit logMessage("USB already mounted");
        return true;
    }

    for (char disk = 'a'; disk <= 'z'; ++disk)
    {
        for (int part = 1; part <= 9; ++part)
        {
            QString dev = QString("/dev/sd%1%2").arg(disk).arg(part);

            if (!QFileInfo::exists(dev))
                continue;

            QString cmd = QString("mount %1 %2").arg(dev).arg(usbPath);

            if (runCmd(cmd))
            {
                emit logMessage("Mounted: " + dev);
                return true;
            }
        }
    }

    return false;
}
bool Upgrade::copyApps()
{
    QDir usb(usbPath);
    QDir().mkpath(backupPath);

    bool anyCopied = false;

    for (const QString &name : appCandidates)
    {
        QString src = usb.filePath(name);

        if (!QFileInfo::exists(src))
            continue;

        QString dstMain = targetPath + "/" + name;
        QString dstBkp  = backupPath + "/" + name;
        QString tmp     = dstMain + ".tmp";

        emit logMessage("================================");
        emit logMessage("Processing: " + name);

        // حذف فایل tmp قبلی
        if (QFile::exists(tmp))
        {
            QFile::remove(tmp);
        }

        // کپی به tmp
        if (!QFile::copy(src, tmp))
        {
            emit logMessage("Copy to tmp failed: " + name);
            emit logMessage("Source: " + src);
            continue;
        }

        emit logMessage("Tmp copy OK");

        // بکاپ فایل فعلی
        if (QFile::exists(dstMain))
        {
            QFile::remove(dstBkp);

            if (QFile::copy(dstMain, dstBkp))
                emit logMessage("Backup OK");
            else
                emit logMessage("Backup FAILED");
        }

        // حذف فایل اصلی
        if (QFile::exists(dstMain))
        {
            if (!QFile::remove(dstMain))
            {
                emit logMessage("Cannot remove old file: " + dstMain);

                QFile::remove(tmp);
                continue;
            }

            emit logMessage("Old file removed");
        }

        // تغییر نام tmp به فایل اصلی
        if (!QFile::rename(tmp, dstMain))
        {
            emit logMessage("Rename FAILED");
            emit logMessage("Tmp: " + tmp);
            emit logMessage("Dst: " + dstMain);

            QFile::remove(tmp);
            continue;
        }

        emit logMessage("Rename OK");

        // پرمیشن
        QFile::setPermissions(
            dstMain,
            QFileDevice::ReadOwner  |
            QFileDevice::WriteOwner |
            QFileDevice::ExeOwner   |
            QFileDevice::ReadGroup  |
            QFileDevice::ExeGroup   |
            QFileDevice::ReadOther  |
            QFileDevice::ExeOther);

        QFileInfo info(dstMain);

        emit logMessage(
            QString("SUCCESS -> size=%1 bytes")
                .arg(info.size()));

        anyCopied = true;
    }

    emit logMessage("================================");

    return anyCopied;
}
void Upgrade::umount()
{
    runCmd("sync");
    runCmd(QString("umount -l %1").arg(usbPath));
}
bool Upgrade::resetDatabase()
{
    emit logMessage("Resetting database...");

  //  runCmd("systemctl stop mariadb");
   // runCmd("mysql -u root -e \"DROP DATABASE IF EXISTS med_device;\"");
    runCmd("mysql --no-defaults -u root -e \"DROP DATABASE IF EXISTS med_device;\"");
    runCmd("rm -f /root/.config/SAADAT.CO/default.ini");
  //  runCmd("systemctl start mariadb");

    return true;
}
bool Upgrade::runCmd(const QString &cmd)
{
    int ret = QProcess::execute("bash", {"-c", cmd});
    return ret == 0;
}
