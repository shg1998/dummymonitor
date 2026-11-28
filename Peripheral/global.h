#ifndef __GLOBAL_H
#define __GLOBAL_H

#include <QTimer>
#include <enumeration/enum.h>

/* history in 1404-01-23 */
#define FORMAT_DEBUG(msg)     (QString("%1 ---> File: %2  Function: %3  Line: %4").arg(msg, __FILE__, Q_FUNC_INFO, QString::number(__LINE__))).toLatin1()
#define DEBUG_MSG(msg, ...)   qDebug(FORMAT_DEBUG(msg), __VA_ARGS__)
#define ERROR_MSG(msg, ...)   qDebug(FORMAT_DEBUG(msg), __VA_ARGS__)

#define BATTERY_DEBUG_MSG     DEBUG_MSG
#define BATTERY_ERROR_MSG     ERROR_MSG

#define BRIGHT_DEBUG_MSG      DEBUG_MSG
#define BRIGHT_ERROR_MSG      ERROR_MSG

#define DATE_FORMAT           QString("yyyy-MM-dd") //"yyyy/MM/dd"
#define TIME_FORMAT           QString("hh:mm:ss")
#define DATE_TIME_FORMAT      "yyyy-MM-dd hh:mm:ss:zzz"


#define VAR2FIELD(x) #x

#if defined(Q_PROCESSOR_ARM)
#define BED_DB_APP_ADDR    QString("/home/Monitor/")
#else
#define BED_DB_APP_ADDR    QString("./")
#endif



/************************************************************************************//*!**
* @berif Structure for send a block data from CU module to Charger module
*
* @author        Mohamamd shokri
* @version       1.0
* @date          ...
******************************************************************************************/
enum CHARGER_COMMAND
{
    CHARGER_COMMAND_BATTERY=0,
    CHARGER_COMMAND_SHUTTDOWN,
    CHARGER_COMMAND_SIZE
};

//struct ChargerInData
//{
//    bool ShuttingDown;
//    CHARGER_COMMAND Command;
//};

//struct ChargerOutData
//{
//    //TYPE_REQUEST TypeReq;
//    qreal Battery;           /* %-1 to %100. -1 is no battery. */
//    //bool  NoBattery;
//    bool  ACPlug;             /* Connect or disconnect AC cable */
//};

#include "rep_ipcGlobal_merged.h"
class RepPriph : public RepPrph
{
    public:
    RepPriph()
    {
        setAcplug(DONT_CARE);
        setBatteryValue(DONT_CARE);
        setBrightnessValue(DONT_CARE);
        setCpuTemp (DONT_CARE);
        setCpuTime (DONT_CARE);
        setShutDown(DONT_CARE);
        setReboot  (DONT_CARE);
        setLowBattery(DONT_CARE);
    }
};

#endif // GLOBAL_H
