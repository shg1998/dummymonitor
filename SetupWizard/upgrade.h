#ifndef UPGRADE_H
#define UPGRADE_H

#include <QObject>
#include <QStringList>

class Upgrade : public QObject
{
    Q_OBJECT
public:
    explicit Upgrade(QObject *parent = nullptr);

    Q_INVOKABLE void start();
    Q_INVOKABLE bool resetDatabase();

signals:
    void logMessage(const QString &msg);

private:
    bool mount();
    void umount();
    bool copyApps();
    bool isUsbMounted() const;
    bool runCmd(const QString &cmd);

private:
    const QString usbPath = "/media/usb";
    const QString targetPath = "/home/Monitor";
    const QString backupPath = "/home/Monitor/BKP";

    QStringList appCandidates = {
        "BedAB","BedALM","BedCU","BedDB","BedNET",
        "BedPrph","BedREC","BedSP","BedUI","BedUIS","SetupWizard"
    };
};

#endif
