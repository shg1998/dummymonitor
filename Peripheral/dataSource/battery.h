#ifndef BATTERY_H
#define BATTERY_H

#include <QObject>
#include "rep_ipcGlobal_merged.h"
#include "global.h"
#include <QFile>
#include <QVector>
#include <QThread>
#include <QMutex>
#include <QElapsedTimer>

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
        void checkLowBatteryShutdown();
        // Receive from Server to  //ui

    Q_SIGNALS:
        // Send to Server
        void sendOutBatteryData(RepPrph value);

    private:
        bool initBattery();
        void initAcPlug();
        qint32 getBattery();
        float  getBatteryVoltage();
        float  rawToBatteryVoltage(qint32 Raw);
        float  AdcStepMv = 3.0f;          /* mV per ADC step (in_voltage1_scale) */
        void   updateLowBatteryFlag(float Voltage);
        void   acPlugDetect();
        void   startShutdownCountdown(float Voltage);
        void   cancelShutdownCountdown(const char *Reason);
        void   sendShutdownState(int Value);
        void   doSafeShutdown();

        RepPriph OutData;
        QVector<qreal> BatteryBuffer;
        quint16        BatteryBuffIndex;
        QFile  file;
        QMutex Mutex;
        QTimer BattTimer;
        bool AcPlugStatus;
        bool ShutdownStarted = false;
        QTimer        ShutdownTimer;      /* 1s check for low-voltage shutdown */
        QElapsedTimer LowVoltageTimer;    /* how long voltage has been <= warn limit (debounce) */
        QElapsedTimer ShutdownCountdown;  /* valid while the shutdown countdown is running */
        qint64        ShutdownDeadlineMs = 0;   /* countdown length, measured from ShutdownCountdown */
        QElapsedTimer LowBatterySince;    /* how long voltage has been <= low battery limit */
        QFileSystemWatcher WatcherAcPlug;
};

#endif // BATTERY_H
