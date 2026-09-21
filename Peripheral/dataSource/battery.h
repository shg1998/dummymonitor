#ifndef BATTERY_H
#define BATTERY_H

#include <QObject>
#include "rep_ipcGlobal_merged.h"
#include "global.h"
#include <QFile>
#include <QVector>
#include <QThread>
#include <QMutex>

#define BATTERY_BUFF_SIZE      5//0

class Battery: public QObject
{
    Q_OBJECT
    public:
        explicit Battery(QObject *parent = nullptr);
        ~Battery();

    public  Q_SLOTS:

    private Q_SLOTS:
        void pinACPlugSlot(const QString &);
        void sendBattery();
        // Receive from Server to  //ui

    Q_SIGNALS:
        // Send to Server
        void sendOutBatteryData(RepPrph value);

    private:
        bool initBattery();
        void initAcPlug();
        qint32 getBattery();
        void   acPlugDetect();

        RepPriph OutData;
        QVector<qreal> BatteryBuffer;
        quint16        BatteryBuffIndex;
        QFile  file;
        QMutex Mutex;
        QTimer BattTimer;
        bool AcPlugStatus;
        QFileSystemWatcher WatcherAcPlug;
};

#endif // BATTERY_H
