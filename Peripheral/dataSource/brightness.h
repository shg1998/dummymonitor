#ifndef BRIGHTNESS_H
#define BRIGHTNESS_H

#include <QObject>
#include <QProcess>
#include <QString>
#include <QTimer>
#include "rep_ipcGlobal_merged.h"

/*
 * Screen brightness.
 *
 * The panel is an HDMI monitor with no backlight device in Linux, but it answers
 * DDC/CI (I2C address 0x37 on the HDMI DDC bus), so the brightness (VCP code 0x10,
 * 0..100) is set by running "ddcutil setvcp 10 <value>".
 *
 * ddcutil needs root and /dev/i2c-N (BedPrph already runs as root), and one call
 * takes a fraction of a second, so only one runs at a time and, while it runs, only
 * the newest requested level is kept.
 *
 * The user level (10..100) comes from the UI through BedCU; the night mode scaling
 * and the lower limit live here so the panel can never go black.
 */
class Brightness: public QObject
{
    Q_OBJECT
    public:
        explicit Brightness(QObject *parent = nullptr);

    public Q_SLOTS:
        // Receive from Server to  //ui
        void getBrightness(RepBrightness value);

    private Q_SLOTS:
        void apply();
        void processFinished(int exitCode, QProcess::ExitStatus exitStatus);

    private:
        void fail(const QString &message);

        static int effectiveLevel(const RepBrightness &value);
        static QString hdmiDdcBus();

        QProcess process;
        QTimer retryTimer;
        QTimer watchdog;
        int retryAttempt = 0;
        QString lastError;

        int desiredLevel = -1;      /* effective level, 10..100, -1 = UI did not send yet */
        int runningLevel = -1;
        int appliedLevel = -1;
};

#endif // BRIGHTNESS_H
