#ifndef RESP_H
#define RESP_H

#include <QObject>
#include <QTimer>
#include "rep_ipcGlobal_merged.h"
#include "modulealarm.h"
#include <enumeration/ealarm.h>
using namespace EnumALARM;

#include <enumeration/eresp.h>
using namespace EnumRESP;

#define INVALID_RESP_RATE   255

class Resp : public QObject, public moduleAlarm
{
    Q_OBJECT
public:
    explicit Resp(QObject *parent = nullptr);
    inline static bool RESPRateAlarmActivated  = false;
    inline static bool RESPApneaAlarmActivated = true;


Q_SIGNALS:
    /* send to server. */
    void sendRESPAlarmBoard (int alarmCondition, output alarmParam);


public Q_SLOTS:
    /* receive from server. */
    void RespFlag(RepRespFlag value);
    void getResp(RepRespParamResult value);
    void getRespSetting (RepRespSetting value);
    void getAlarmRespSetting (RepAlarmRespSetting value);













private:


    struct currentSituation
    {

        int RESP_RATE;
        int RESP_RATE_LIM_LOW;
        int RESP_RATE_LIM_HIGH;

        int RESP_ALARM_LEVEL;
        int APNEA_ALARM_LEVEL;


        bool RESP_APNEA;
        bool RESP_CHECKLEAD;
    };
    currentSituation CS = currentSituation();




    // finals to send to MGMT (setAlarmBoard)
    struct final_situation
    {
        // RESP PHYSIOLOGICALS
        output alarmParam_RESP_RATE_HIGH;
        output alarmParam_RESP_RATE_LOW;
        output alarmParam_RESP_APNEA;


        // RESP TECHNICALS
        output alarmParam_RESP_CHECK_LEADS;
    };
    final_situation FS = final_situation();

    void techAlarms() ;
    void physAlarms() ;


};

#endif // RESP_H
