#ifndef IBP_H
#define IBP_H

#include <QObject>
#include <QTimer>
#include "modulealarm.h"
#include "rep_ipcGlobal_merged.h"
#include <enumeration/eibp.h>
#include <enumeration/ealarm.h>
using namespace EnumALARM;


#define IBP_BLANK_NUMBER        9999
#define IBP_INVALID_NUMBER      9998


#define ONLY_MEAN       1
#define SYS_DIA_MEAN    2






class Ibp : public QObject, public moduleAlarm
{
    Q_OBJECT


private:


    struct currentSituation
    {
        // ALARM ENABLED
        bool IBP_ALARM_SYS_ACTIVATED;
        bool IBP_ALARM_DIA_ACTIVATED;
        bool IBP_ALARM_MEAN_ACTIVATED;


        // MEASUREMENTS
        int IBP_SYS;
        int IBP_DIA;
        int IBP_MEAN;

        // LIMITS
        int IBP_SYS_LIM_LOW;
        int IBP_SYS_LIM_HIGH;

        int IBP_DIA_LIM_LOW;
        int IBP_DIA_LIM_HIGH;

        int IBP_MEAN_LIM_LOW;
        int IBP_MEAN_LIM_HIGH;



        // LEVEL
        int IBP_SYS_ALARM_LEVEL;
        int IBP_DIA_ALARM_LEVEL;
        int IBP_MEAN_ALARM_LEVEL;

        // LABEL
        int label;


        bool ART_CATH_DISCON_ALM_ACTIVATED;

        int calibMsg;
        int zeroMsg;
        int flagMsg;

        bool firstTime;
    };



    // finals to send to MGMT (setAlarmBoard)
    struct final_situation
    {
        // TECHNICALS
        output alarmParam_IBP_NO_SENSOR;
        output alarmParam_IBP_STATIC_PRESSURE;
        output alarmParam_IBP_CATH_DISCON;



        // PHYSIOLOGICALS
        output alarmParam_IBP_SYS_HIGH;
        output alarmParam_IBP_SYS_LOW;
        output alarmParam_IBP_DIA_HIGH;
        output alarmParam_IBP_DIA_LOW;
        output alarmParam_IBP_MEAN_HIGH;
        output alarmParam_IBP_MEAN_LOW;


        // MSGs
        output alarmParam_IBP_ADJUST_SCALE;
        output alarmParam_IBP_SEARCH;
        output alarmParam_IBP_OVERRANGE_UNABLE_CALIBRATE;
        output alarmParam_IBP_UNSTABLE_PRESSURE_UNABLE_CALIBRATE;
        output alarmParam_IBP_OVERRANGE_FAILED_ZEROING;
        output alarmParam_IBP_UNSTABLE_PRESSURE_UNABLE_ZERO;



    };
    final_situation FS = final_situation();

    void IBPtechAlarms(currentSituation CS, int channel) ;
    void IBPphysAlarms(currentSituation CS, int channel) ;
    output handleLower  (currentSituation CS, int channel, QString type);
    output handleHigher (currentSituation CS, int channel, QString type);
    void setIBPAlarmBoardChannel (int channel, final_situation O);
    int ibpMode (currentSituation CS);


public:
    explicit Ibp(QObject *parent = nullptr);


    inline static currentSituation CS1 = currentSituation();
    inline static currentSituation CS2 = currentSituation();
    currentSituation CS3 = currentSituation();
    currentSituation CS4 = currentSituation();




Q_SIGNALS:
    /* send to server. */
    void sendIBPAlarmBoard (int alarmCondition, output alarmParam);


public Q_SLOTS:
    /* receive from server. */
    void getIBP1Result (RepIbpParamResult value);
    void getIBP2Result (RepIbpParamResult value);
    void getIBP3Result (RepIbpParamResult value);
    void getIBP4Result (RepIbpParamResult value);

    void getIBP1SettingData(RepIbpSetting value);
    void getIBP2SettingData(RepIbpSetting value);
    void getIBP3SettingData(RepIbpSetting value);
    void getIBP4SettingData(RepIbpSetting value);

    void getIBP1AlarmSettingData(RepAlarmIbpSetting value);
    void getIBP2AlarmSettingData(RepAlarmIbpSetting value);
    void getIBP3AlarmSettingData(RepAlarmIbpSetting value);
    void getIBP4AlarmSettingData(RepAlarmIbpSetting value);
};

#endif // IBP_H
