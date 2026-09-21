#ifndef LED_H
#define LED_H

#include "rep_ipcGlobal_merged.h"
#include "gpiohardware.h"
#include "enumeration/ealarm.h"
#include "enumeration/eperiph.h"

#include <QObject>
#include <QPointer>
#include <QTimer>

using namespace EnumALARM;

#define LED_OFF 5
#define LED_ON  10

#define PIN_RED     26
#define PIN_YELLOW  16
#define PIN_CYAN    11

#define PERIPHERAL_TEST 600

class LED : public QObject
{
    Q_OBJECT

public:
    explicit LED(QObject *parent = nullptr);

    QPointer<QTimer> LEDtimer;

public Q_SLOTS:
    void getAlarmNotifier(RepNotifier value);
    void start();

private:
    int lastLEDState = LED_OFF;
    int LED_light = LED_OFF;

    bool hasPendingAlarmCommand = false;
    RepNotifier pendingAlarmCommand;

    bool selfTestAccepted = false;
    bool selfTestPending = false;
    bool selfTestRunning = false;

    GpioHardware gpioHardware;

    void runSelfTest();

private Q_SLOTS:
    void toggleLEDs();
    void switchLED(int OnOff, int color);
    void _switchLED(int OnOff, int color);
    void setLEDSignals(int almLevel, bool force = false);
};

#endif // LED_H
