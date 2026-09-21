#ifndef TEMP_H
#define TEMP_H

#include <QObject>
#include <QTimer>
#include "rep_ipcGlobal_merged.h"
#include "enumeration/etemp.h"
#include "enumeration/ealarm.h"
#include "modulealarm.h"
using namespace EnumTEMP;
using namespace EnumALARM;


#define DIFF_TEMP  3
#define NO_DATA 255

class Temp : public QObject, public moduleAlarm
{
    Q_OBJECT
public:
    explicit Temp(QObject *parent = nullptr);

    inline static bool TEMP1AlarmActivated = false;
    inline static bool TEMP2AlarmActivated = false;
    inline static bool DELTAtAlarmActivated= false;



Q_SIGNALS:
    /* send to server. */
    void sendTEMPAlarmBoard (int alarmCondition, output alarmParam);




public Q_SLOTS:
    /* receive from server. */
    void getTempSettingData (RepTempSetting value);
    void getTempAlarmSettingData (RepAlarmTempSetting value);
    void getTempResultParam(RepTempResult value);





private:


    struct currentSituation
    {
        float T1;
        float T2;
        float DT;

        float T1_LIM_LOW;
        float T1_LIM_HIGH;

        float T2_LIM_LOW;
        float T2_LIM_HIGH;

        float DT_LIM_LOW;
        float DT_LIM_HIGH;

        int T1_ALARM_LEVEL;
        int T2_ALARM_LEVEL;
        int DT_ALARM_LEVEL;
    };
    currentSituation CS = currentSituation();




    // finals to send to MGMT (setAlarmBoard)
    struct final_situation
    {
        output alarmParam_TEMP_T1_HIGH;
        output alarmParam_TEMP_T1_LOW;
        output alarmParam_TEMP_T2_HIGH;
        output alarmParam_TEMP_T2_LOW;
        output alarmParam_TEMP_DT_HIGH;
        output alarmParam_TEMP_DT_LOW;
    };
    final_situation FS = final_situation();

    void physAlarms() ;

    output handleLower  (currentSituation Cs, int channel);
    output handleHigher (currentSituation Cs, int channel);

};

#endif // TEMP_H
