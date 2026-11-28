#include "battery.h"
#include "global.h"

#define ADC_PIN_AC_PLUG        QString("in_voltage2_raw")
#define AC_PIN_BATTERY         QString("in_voltage1_raw")

#define ADC_PIN_BATTERY        QString("in_voltage1_raw")
#define ADC_DIV_VOLTAGE        ((float)1.43f/11.43f)        /* ~= (0.125f). resistance devision  */
/* Battery % from voltage (3S Li-ion pack, 12.6V full), piecewise linear between these points.
 * It is synchronized with the thresholds below:  9.9V (shutdown) = 0 %,  10.36V (low battery) = 15 %.
 * The UI draws the icon red/empty when low battery flag is set or % is under 15. */
struct BatteryPoint { float Voltage; float Percent; };
static const BatteryPoint BatteryCurve[] = {
    {  9.90f,   0.0f },       /* shutdown voltage                        */
    { 10.36f,  15.0f },       /* low battery voltage                     */
    { 11.10f,  40.0f },
    { 12.00f,  80.0f },
    { 12.60f, 100.0f },       /* full                                    */
};
#define BATTERY_CURVE_SIZE  (sizeof(BatteryCurve)/sizeof(BatteryCurve[0]))
/* ADS1015 (ti_ads1015): volts per raw step comes from the driver (in_voltage1_scale, in mV) and depends on the
 * gain set in /boot/config.txt (chb_gain=0 => 3.0 mV). This is used only when the file can't be read. */
#define ADC_PIN_BATTERY_SCALE  QString("in_voltage1_scale")
#define ADC_DEFAULT_STEP_MV    (3.0f)

/* Auto shutdown (no AC plugged):
 *  1. voltage <= 10.0V (just above the 9.9V limit) for 5 seconds  => 20 second countdown starts, UI shows it
 *  2. countdown is canceled if AC is plugged, or voltage rises above 10.2V
 *  3. if voltage reaches 9.9V during the countdown, the remaining time is cut to 5 seconds
 *  4. countdown ends => normal 'shutdown -h now' (systemd stops the services and syncs the disks itself)
 * RepPrph.shutDown carries it to the UI: >0 seconds left, 0 canceled, -2 shutting down now, -1 no information. */
#define BATTERY_SHUTDOWN_VOLTAGE          (9.9f)        /* critical voltage                       */
#define BATTERY_SHUTDOWN_WARN_VOLTAGE     (10.0f)       /* countdown starts at/under this voltage */
#define BATTERY_SHUTDOWN_CANCEL_VOLTAGE   (10.2f)       /* countdown is canceled above this       */
#define BATTERY_SHUTDOWN_DEBOUNCE_MS      5000          /* voltage must stay low this long        */
#define BATTERY_SHUTDOWN_COUNTDOWN_MS     20000
#define BATTERY_SHUTDOWN_CRITICAL_MS      5000
#define BATTERY_SHUTDOWN_CHECK_MS         1000
#define SHUTDOWN_NOW                      -2
#define SHUTDOWN_CANCELED                 0
/* Low battery: alarm + NIBP start is blocked while battery voltage <= 10.36V (for 5s).
 * It is released when voltage rises above the clear voltage (hysteresis, no flapping). */
#define BATTERY_LOW_VOLTAGE           (10.36f)
#define BATTERY_LOW_CLEAR_VOLTAGE     (10.50f)
#define BATTERY_LOW_HOLD_MS           5000

#define NO_BATTERY              -2
#define UI_BATTERY_BUFF_SIZE    5

#define PIN_AC_PLUG             6

/************************************************************************************//*!**
* @fn    Battery::Battery(QObject *parent)
*
* @author        Mohammad shokri
* @version       1.0
*
* @return        None
******************************************************************************************/
Battery::Battery(QObject *parent) :QObject(parent)
{
    initBattery();
    initAcPlug();

    acPlugDetect();       /* always send battery before ACplug inside of 'acPlugDetect' function. */
}

Battery::~Battery()
{
    file.close();
}

/************************************************************************************//*!**
* @fn            qint32 Battery::initBattery()
*
* @author        Mohammad shokri
* @version       1.0
* @Date          1404-01-30
*
* @return        None
******************************************************************************************/
bool Battery::initBattery()
{
    BatteryBuffIndex =0;

    /* /sys/class/i2c-dev/i2c-1/device/1-0049/iio:device0 */
    file.setFileName("/sys/bus/iio/devices/iio:device0/"+ADC_PIN_BATTERY);
    if(false ==file.open(QIODevice::ReadOnly))
    {
        BATTERY_ERROR_MSG("%s", "ADC file not open");
        return false;
    }

    /* volts per ADC step, from the driver, so a gain change in config.txt doesn't break the voltage. */
    QFile ScaleFile("/sys/bus/iio/devices/iio:device0/" + ADC_PIN_BATTERY_SCALE);
    if(true == ScaleFile.open(QIODevice::ReadOnly))
    {
        bool Ok = false;
        float ScaleMv = QString(ScaleFile.readAll()).trimmed().toFloat(&Ok);
        if(true == Ok && ScaleMv > 0.0f)
        {
            AdcStepMv = ScaleMv;
        }
        ScaleFile.close();
    }
    BATTERY_DEBUG_MSG("ADC step: %f mV", AdcStepMv);

    for(int i=1; i<=BATTERY_BUFF_SIZE+1; i++)          //+1: for send battery value in start time
    {
        QTimer::singleShot(i*100+400, this, SLOT(sendBattery()));
    }

    BattTimer.setInterval(30000); //30000
    connect(&BattTimer, SIGNAL(timeout()), this, SLOT(sendBattery()));
    BattTimer.start();

    ShutdownTimer.setInterval(BATTERY_SHUTDOWN_CHECK_MS);
    connect(&ShutdownTimer, SIGNAL(timeout()), this, SLOT(checkLowBatteryShutdown()));
    ShutdownTimer.start();

    return true;
}

/************************************************************************************//*!**
* @fn            qint32 Battery::initAcPlug()
*
* @author        Mohammad shokri
* @version       1.0
* @Date          1404-01-30
*
* @return        None
******************************************************************************************/
void Battery::initAcPlug()
{
    if(QFileInfo(QString("/sys/class/gpio/gpio%1/value").arg(PIN_AC_PLUG)).exists()==false)
    {
        QProcess::execute(QString("/bin/sh -c \"echo %1 > /sys/class/gpio/export\"").arg(PIN_AC_PLUG));
        QProcess::execute(QString("/bin/sh -c \"echo in > /sys/class/gpio/gpio%1/direction\"").arg(PIN_AC_PLUG));
        QProcess::execute(QString("/bin/sh -c \"echo both > /sys/class/gpio/gpio%1/edge\"").arg(PIN_AC_PLUG));
    }

    connect(&WatcherAcPlug, SIGNAL(fileChanged(const QString &)), this, SLOT(pinACPlugSlot(const QString &)));
    WatcherAcPlug.addPath(QString("/sys/class/gpio/gpio%1/value").arg(PIN_AC_PLUG));
}

/************************************************************************************//*!**
* @fn            qint32 Battery::getBattery()
*
* @author        Mohammad shokri
* @version       1.0
* @Date          1404-01-27
*
* @return        None
******************************************************************************************/
qint32 Battery::getBattery()
{
    qint32 Batt = 0;
    QByteArray TempArry;

    file.seek(0);
    TempArry = file.readAll();

    if(TempArry.size() > 0)
    {
        TempArry[TempArry.size()-1] = 0;
    }

    Batt = TempArry.toInt();
    if(Batt <= 10)
    {
        return  NO_BATTERY;
    }

    //BATTERY_DEBUG_MSG("battery: %d", Batt);
    float Voltage = rawToBatteryVoltage(Batt);
    float Percent = 100.0f;

    if(Voltage <= BatteryCurve[0].Voltage)
    {
        Percent = 0.0f;
    }
    else if(Voltage < BatteryCurve[BATTERY_CURVE_SIZE-1].Voltage)
    {
        for(unsigned i=1; i<BATTERY_CURVE_SIZE; i++)
        {
            if(Voltage <= BatteryCurve[i].Voltage)
            {
                float Span = BatteryCurve[i].Voltage - BatteryCurve[i-1].Voltage;
                float Frac = (Voltage - BatteryCurve[i-1].Voltage) / Span;
                Percent = BatteryCurve[i-1].Percent + Frac * (BatteryCurve[i].Percent - BatteryCurve[i-1].Percent);
                break;
            }
        }
    }
    return (qint32)Percent;                                 /* %0 to %100 */
}

/************************************************************************************//*!**
* @fn    float Battery::rawToBatteryVoltage(qint32 Raw)
*
* @brief battery voltage (V) from the raw ADC value: raw * step (mV) / 1000 / resistor divider.
******************************************************************************************/
float Battery::rawToBatteryVoltage(qint32 Raw)
{
    return ((float)Raw * AdcStepMv / 1000.0f) / ADC_DIV_VOLTAGE;
}

/************************************************************************************//*!**
* @fn    float Battery::getBatteryVoltage()
*
* @brief Raw (unfiltered) battery voltage in volts. Returns -1 when there is no battery.
******************************************************************************************/
float Battery::getBatteryVoltage()
{
    file.seek(0);
    QByteArray TempArry = file.readAll();

    if(TempArry.size() > 0)
    {
        TempArry[TempArry.size()-1] = 0;
    }

    qint32 Raw = TempArry.toInt();
    if(Raw <= 10)
    {
        return -1.0f;
    }
    return rawToBatteryVoltage(Raw);
}

/************************************************************************************//*!**
* @fn    void Battery::updateLowBatteryFlag(float Voltage)
*
* @brief Sets 'lowBattery' (RepPrph) to BOOL_TRUE when voltage stays <= 10.36V for 5s and
*        back to BOOL_FALSE when it rises above 10.5V (or battery is removed).
*        Used by Alarm (low battery alarm) and UI (NIBP start is blocked).
******************************************************************************************/
void Battery::updateLowBatteryFlag(float Voltage)
{
    int NewState = (BOOL_TRUE == OutData.lowBattery()) ? BOOL_TRUE : BOOL_FALSE;

    if(Voltage <= 0.0f)                                 /* no battery */
    {
        LowBatterySince.invalidate();
        NewState = BOOL_FALSE;
    }
    else if(Voltage <= BATTERY_LOW_VOLTAGE)
    {
        if(false == LowBatterySince.isValid())
        {
            LowBatterySince.start();
        }
        if(LowBatterySince.elapsed() >= BATTERY_LOW_HOLD_MS)
        {
            NewState = BOOL_TRUE;
        }
    }
    else
    {
        LowBatterySince.invalidate();
        if(Voltage > BATTERY_LOW_CLEAR_VOLTAGE)
        {
            NewState = BOOL_FALSE;
        }
    }

    if(NewState != OutData.lowBattery())
    {
        OutData.setLowBattery(NewState);
        BATTERY_DEBUG_MSG("Low battery state: %d (%f V)", NewState, Voltage);
        sendOutBatteryData(OutData);
    }
}

/************************************************************************************//*!**
* @fn    void Battery::checkLowBatteryShutdown()
*
* @brief Called every 1s. Shuts the system down if battery voltage stays <= 9.9V
*        for 20s continuously while AC is not plugged.
******************************************************************************************/
void Battery::checkLowBatteryShutdown()
{
    float Voltage = getBatteryVoltage();

    updateLowBatteryFlag(Voltage);

    if(true == ShutdownStarted)
    {
        return;
    }

    const bool Valid     = (Voltage > 0.0f);                    /* false: no battery / ADC not readable */
    const bool AcPlugged = (BOOL_TRUE == OutData.acplug());

    /* --- countdown is running --- */
    if(true == ShutdownCountdown.isValid())
    {
        if(true == AcPlugged)
        {
            cancelShutdownCountdown("AC plugged");
            return;
        }
        if(true == Valid && Voltage > BATTERY_SHUTDOWN_CANCEL_VOLTAGE)
        {
            cancelShutdownCountdown("voltage recovered");
            return;
        }

        const qint64 Elapsed = ShutdownCountdown.elapsed();
        if(true == Valid && Voltage <= BATTERY_SHUTDOWN_VOLTAGE)     /* critical: don't wait the whole time */
        {
            ShutdownDeadlineMs = qMin(ShutdownDeadlineMs, Elapsed + BATTERY_SHUTDOWN_CRITICAL_MS);
        }

        const qint64 LeftMs = ShutdownDeadlineMs - Elapsed;
        if(LeftMs <= 0)
        {
            doSafeShutdown();
            return;
        }
        sendShutdownState((int)((LeftMs + 999) / 1000));           /* seconds left, rounded up */
        return;
    }

    /* --- countdown not started: voltage must stay low (debounce, pump/load dips) --- */
    const bool IsLow = (true == Valid)
                       && (Voltage <= BATTERY_SHUTDOWN_WARN_VOLTAGE)
                       && (BOOL_FALSE == OutData.acplug());

    if(false == IsLow)
    {
        LowVoltageTimer.invalidate();       /* any recovery / AC plug => restart counting */
        return;
    }

    if(false == LowVoltageTimer.isValid())
    {
        LowVoltageTimer.start();
        return;
    }

    if(LowVoltageTimer.elapsed() >= BATTERY_SHUTDOWN_DEBOUNCE_MS)
    {
        startShutdownCountdown(Voltage);
    }
}

/************************************************************************************//*!**
* @brief Starts the 20s countdown, UI shows "shutdown in N seconds".
******************************************************************************************/
void Battery::startShutdownCountdown(float Voltage)
{
    BATTERY_DEBUG_MSG("Battery %f V: shutdown countdown started (%d s)", Voltage, BATTERY_SHUTDOWN_COUNTDOWN_MS/1000);
    ShutdownDeadlineMs = BATTERY_SHUTDOWN_COUNTDOWN_MS;
    if(Voltage <= BATTERY_SHUTDOWN_VOLTAGE)
    {
        ShutdownDeadlineMs = BATTERY_SHUTDOWN_CRITICAL_MS;
    }
    ShutdownCountdown.start();
    sendShutdownState((int)((ShutdownDeadlineMs + 999) / 1000));
}

/************************************************************************************//*!**
* @brief User plugged the AC (or voltage recovered): forget the countdown, UI hides the message.
******************************************************************************************/
void Battery::cancelShutdownCountdown(const char *Reason)
{
    BATTERY_DEBUG_MSG("Shutdown countdown canceled: %s", Reason);
    ShutdownCountdown.invalidate();
    LowVoltageTimer.invalidate();
    sendShutdownState(SHUTDOWN_CANCELED);
}

/************************************************************************************//*!**
* @brief Sends RepPrph.shutDown (seconds left / 0 canceled / -2 shutting down) when it changes.
******************************************************************************************/
void Battery::sendShutdownState(int Value)
{
    if(Value == OutData.shutDown())
    {
        return;
    }
    OutData.setShutDown(Value);
    sendOutBatteryData(OutData);
}

/************************************************************************************//*!**
* @brief Countdown finished: the same plain shutdown the program used before the countdown existed.
*        No extra disk work here on purpose (the battery is almost empty).
******************************************************************************************/
void Battery::doSafeShutdown()
{
    ShutdownStarted = true;
    BATTERY_DEBUG_MSG("%s", "Battery empty: shutdown now");
    sendShutdownState(SHUTDOWN_NOW);

#ifdef Q_OS_LINUX
    QProcess::startDetached("sudo", QStringList() << "shutdown" << "-h" << "now");
#endif
}

/************************************************************************************//*!**
* @fn
*
* @author        Mohammad shokri
* @version       1.0
* @date          1404/01/25
******************************************************************************************/
void Battery::sendBattery()
{
    qreal Sum = 0.0f;
    quint16 Cnt=0;
    quint16 Size = BatteryBuffer.size();
    qint32 BattValue;

    BattValue = getBattery();
    if(BattValue >= 0)   /* -2 is no battery. */
    {
        if(Size < BATTERY_BUFF_SIZE)
        {
            BatteryBuffer.append(BattValue);
            return;// false;                        /* battery buffer don't full yet */
        }
        else
        {
            BatteryBuffer[BatteryBuffIndex%BATTERY_BUFF_SIZE] = BattValue;
            BatteryBuffIndex++;
        }

        qSort(BatteryBuffer.begin(), BatteryBuffer.end());
        for(quint16 i=Size/4; i<(Size*3)/4; i++)
        {
            Sum += BatteryBuffer[i];
            Cnt++;
        }
        //BATTERY_DEBUG_MSG("Battery value: %f", (Sum/Cnt));
        OutData.setBatteryValue(Sum/Cnt);            /* %-2 to %100. -2 is no battery & -1, is don't care value */
    }
    else
    {
        OutData.setBatteryValue(NO_BATTERY);        /* -2 is no battery. */
    }

    //qDebug()<<"send battery...";
    sendOutBatteryData(OutData);
    //return true;
}

/************************************************************************************//*!**
* @fn    void pinACPlugSlot()
*
* @author        Mohammad shokri
* @version       1.0
* @date          1404/06/25
******************************************************************************************/
void Battery::acPlugDetect()
{
    QFile AcPlugFile(this);

    AcPlugFile.setFileName(QString("/sys/class/gpio/gpio%1/value").arg(PIN_AC_PLUG));
    char PinStatus = 0;
    if(true == AcPlugFile.open(QIODevice::ReadOnly))
    {
        if(true == AcPlugFile.getChar(&PinStatus))
        {
            if('1' == PinStatus)
            {
                OutData.setAcplug(BOOL_TRUE);  /* 1 => when connect AC */
            }
            else
            {
                OutData.setAcplug(BOOL_FALSE); /* 0 => when disconnect AC */
            }
            BATTERY_DEBUG_MSG("AC Plug: %d", OutData.acplug());
            sendOutBatteryData(OutData);
        }
        AcPlugFile.close();
    }
}

void Battery::pinACPlugSlot(const QString &In)
{
    acPlugDetect();
}
