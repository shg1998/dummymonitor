#include "battery.h"
#include "global.h"

#define ADC_PIN_AC_PLUG        QString("in_voltage2_raw")
#define AC_PIN_BATTERY         QString("in_voltage1_raw")

#define ADC_PIN_BATTERY        QString("in_voltage1_raw")
#define ADC_DIV_VOLTAGE        ((float)1.43f/11.43f)        /* ~= (0.125f). resistance devision  */
#define BATTERY_MAX_VOLTAGE    (12.6f * ADC_DIV_VOLTAGE)    /* ~= 1.575                          */
#define BATTERY_MIN_VOLTAGE    (9.0f  * ADC_DIV_VOLTAGE)    /*  = 1.125                          */
#define ADC_REF_VOLTAGE        (3.3f) //5.0
#define ADC_EACH_STEP_VALUE    (ADC_REF_VOLTAGE/1024.0f)     /* ADC is 8bit => 2^8 = 256          */
#define ADC_VOL_TO_VALUE(in)   ((in*1024.0f)/ADC_REF_VOLTAGE)
#define BATTERY_DIV_TO_PERCENT ((ADC_VOL_TO_VALUE(BATTERY_MAX_VOLTAGE) - ADC_VOL_TO_VALUE(BATTERY_MIN_VOLTAGE))/100.0f)  //2993-
#define BATTERY_PERCENT(in)    ((in - ADC_VOL_TO_VALUE(BATTERY_MIN_VOLTAGE)) / BATTERY_DIV_TO_PERCENT)    /* Output id %0 to %100*/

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

    for(int i=1; i<=BATTERY_BUFF_SIZE+1; i++)          //+1: for send battery value in start time
    {
        QTimer::singleShot(i*100+400, this, SLOT(sendBattery()));
    }

    BattTimer.setInterval(30000); //30000
    connect(&BattTimer, SIGNAL(timeout()), this, SLOT(sendBattery()));
    BattTimer.start();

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
    Batt  = BATTERY_PERCENT(Batt) > 100 ? 100 : BATTERY_PERCENT(Batt);
    return (Batt < 0 ? 0 : Batt);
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
