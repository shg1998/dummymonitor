#ifndef SYSTEMINFO_H
#define SYSTEMINFO_H

#include <QObject>
#include <QProcess>
#include <QtConcurrentRun>
#include <QDebug>

class SystemInfo : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString cpuTemp READ cpuTemp NOTIFY infoChanged)
    Q_PROPERTY(int cpuCores READ cpuCores NOTIFY infoChanged)
    Q_PROPERTY(QString cpuModel READ cpuModel NOTIFY infoChanged)
    Q_PROPERTY(QString ramTotal READ ramTotal NOTIFY infoChanged)
    Q_PROPERTY(QString ramUsed READ ramUsed NOTIFY infoChanged)
    Q_PROPERTY(int ramPercent READ ramPercent NOTIFY infoChanged)
    Q_PROPERTY(QString storageTotal READ storageTotal NOTIFY infoChanged)
    Q_PROPERTY(QString storageUsed READ storageUsed NOTIFY infoChanged)
    Q_PROPERTY(int storagePercent READ storagePercent NOTIFY infoChanged)
    Q_PROPERTY(QString osName READ osName NOTIFY infoChanged)
    Q_PROPERTY(QString kernelVersion READ kernelVersion NOTIFY infoChanged)

public:
    explicit SystemInfo(QObject *parent = nullptr);

    QString cpuTemp() const { return m_cpuTemp; }
    int cpuCores() const { return m_cpuCores; }
    QString cpuModel() const { return m_cpuModel; }
    QString ramTotal() const { return m_ramTotal; }
    QString ramUsed() const { return m_ramUsed; }
    int ramPercent() const { return m_ramPercent; }
    QString storageTotal() const { return m_storageTotal; }
    QString storageUsed() const { return m_storageUsed; }
    int storagePercent() const { return m_storagePercent; }
    QString osName() const { return m_osName; }
    QString kernelVersion() const { return m_kernelVersion; }

public slots:
    void refresh();

signals:
    void infoChanged();

private:
    void parseOutput(const QString &output);

    QString m_cpuTemp;
    int m_cpuCores = 0;
    QString m_cpuModel;
    QString m_ramTotal;
    QString m_ramUsed;
    int m_ramPercent = 0;
    QString m_storageTotal;
    QString m_storageUsed;
    int m_storagePercent = 0;
    QString m_osName;
    QString m_kernelVersion;
};

#endif // SYSTEMINFO_H
