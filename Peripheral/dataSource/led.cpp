#include "led.h"

#include <QDebug>

LED::LED(QObject *parent)
    : QObject(parent)
{
    LEDtimer = new QTimer(this);

    connect(
        LEDtimer,
        &QTimer::timeout,
        this,
        &LED::toggleLEDs
    );

    connect(
        &gpioHardware,
        &GpioHardware::hardwareError,
        this,
        [](const QString &message)
        {
            qWarning() << "LED GPIO hardware error:" << message;
        }
    );

//    connect(
//        &gpioHardware,
//        &GpioHardware::healthChanged,
//        this,
//        [](GpioHardware::Health health)
//        {
//            qInfo() << "LED GPIO health changed:"
//                    << static_cast<int>(health);
//        }
//    );

    connect(
        &gpioHardware,
        &GpioHardware::readyChanged,
        this,
        [this](bool ready)
        {
//            qInfo() << "LED GPIO ready changed:" << ready;

            if (!ready)
            {
                return;
            }

            if (selfTestPending)
            {
                runSelfTest();
                return;
            }

            if (!selfTestRunning)
            {
                setLEDSignals(lastLEDState, true);
            }
        }
    );
}

void LED::start()
{
    gpioHardware.initialize();
}

void LED::getAlarmNotifier(RepNotifier value)
{
    if (value.alarmLed() == PERIPHERAL_TEST)
    {
        if (selfTestAccepted)
        {
            qWarning() << "Duplicate LED self-test command ignored";
            return;
        }

        selfTestAccepted = true;

        LEDtimer->stop();

        lastLEDState = LED_OFF;
        hasPendingAlarmCommand = false;

        selfTestPending = true;

        if (gpioHardware.isReady())
        {
            runSelfTest();
        }
        else
        {
            qWarning() << "LED self-test pending; GPIO is not ready";
        }

        return;
    }

    if (value.target() == EnumPERIPH::SOUND_TARGET_ALARM)
    {
        if (selfTestPending || selfTestRunning)
        {
            pendingAlarmCommand = value;
            hasPendingAlarmCommand = true;
        }
        else
        {
            setLEDSignals(value.alarmLed());
        }
    }
}

void LED::runSelfTest()
{
    if (!selfTestPending ||
        selfTestRunning ||
        !gpioHardware.isReady())
    {
        return;
    }

    selfTestPending = false;
    selfTestRunning = true;

    LEDtimer->stop();
    lastLEDState = LED_OFF;

    switchLED(LED_OFF, ALARM_LEVEL_1);
    switchLED(LED_OFF, ALARM_LEVEL_2);
    switchLED(LED_OFF, ALARM_LEVEL_3);

    switchLED(LED_ON, ALARM_LEVEL_1);

    QTimer::singleShot(300, this, [this]()
    {
        switchLED(LED_OFF, ALARM_LEVEL_1);

        QTimer::singleShot(70, this, [this]()
        {
            switchLED(LED_ON, ALARM_LEVEL_2);

            QTimer::singleShot(300, this, [this]()
            {
                switchLED(LED_OFF, ALARM_LEVEL_2);

                QTimer::singleShot(70, this, [this]()
                {
                    switchLED(LED_ON, ALARM_LEVEL_3);

                    QTimer::singleShot(300, this, [this]()
                    {
                        switchLED(LED_OFF, ALARM_LEVEL_3);

                        selfTestPending = false;
                        selfTestRunning = false;

                        if (hasPendingAlarmCommand)
                        {
                            const RepNotifier command =
                                    pendingAlarmCommand;

                            hasPendingAlarmCommand = false;

                            setLEDSignals(
                                command.alarmLed(),
                                true
                            );
                        }
                        else
                        {
                            setLEDSignals(
                                lastLEDState,
                                true
                            );
                        }

//                        qInfo() << "LED self-test completed";
                    });
                });
            });
        });
    });
}

void LED::setLEDSignals(int almLevel, bool force)
{
    if (!force && lastLEDState == almLevel)
    {
        return;
    }

    lastLEDState = almLevel;
    LEDtimer->stop();

    switch (almLevel)
    {
    case ALARM_LEVEL_1:
        switchLED(LED_OFF, ALARM_LEVEL_3);
        switchLED(LED_OFF, ALARM_LEVEL_2);

        LEDtimer->setInterval(500);
        LEDtimer->start();
        break;

    case ALARM_LEVEL_2:
        switchLED(LED_OFF, ALARM_LEVEL_3);
        switchLED(LED_OFF, ALARM_LEVEL_1);

        LEDtimer->setInterval(1000);
        LEDtimer->start();
        break;

    case ALARM_LEVEL_3:
        switchLED(LED_OFF, ALARM_LEVEL_2);
        switchLED(LED_OFF, ALARM_LEVEL_1);

        toggleLEDs();
        break;

    case ALARM_LEVEL_4:
    case LED_OFF:
        switchLED(LED_OFF, ALARM_LEVEL_1);
        switchLED(LED_OFF, ALARM_LEVEL_2);
        switchLED(LED_OFF, ALARM_LEVEL_3);
        break;

    default:
        qWarning() << "Unknown LED alarm level:" << almLevel;
        break;
    }
}

void LED::switchLED(int OnOff, int color)
{
    _switchLED(OnOff, color);
}

void LED::_switchLED(int OnOff, int color)
{
    int pin = 0;

    if (color == ALARM_LEVEL_1)
    {
        pin = PIN_RED;
    }
    else if (color == ALARM_LEVEL_2)
    {
        pin = PIN_YELLOW;
    }
    else if (color == ALARM_LEVEL_3)
    {
        pin = PIN_CYAN;
    }
    else
    {
        return;
    }

    const bool on = (OnOff == LED_ON);

    if (!gpioHardware.setLine(pin, on))
    {
        qWarning() << "LED GPIO command failed:"
                   << pin
                   << on;
        return;
    }

    LED_light = on ? LED_ON : LED_OFF;
}

void LED::toggleLEDs()
{
    switch (lastLEDState)
    {
    case ALARM_LEVEL_1:
    case ALARM_LEVEL_2:
        if (LED_light == LED_ON)
        {
            switchLED(LED_OFF, lastLEDState);
        }
        else
        {
            switchLED(LED_ON, lastLEDState);
        }
        break;

    case ALARM_LEVEL_3:
        switchLED(LED_ON, lastLEDState);
        break;

    case ALARM_LEVEL_4:
    case LED_OFF:
        switchLED(LED_OFF, ALARM_LEVEL_1);
        switchLED(LED_OFF, ALARM_LEVEL_2);
        switchLED(LED_OFF, ALARM_LEVEL_3);
        break;

    default:
        break;
    }
}
