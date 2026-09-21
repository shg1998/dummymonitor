#ifndef NIBP_H
#define NIBP_H


#include <QObject>
#include <QTimer>
//#include "imodulealarm.h"
#include "modulealarm.h"
#include "rep_ipcGlobal_merged.h"
#include "enumeration/enibp.h"
#include "enumeration/ealarm.h"
using namespace EnumNIBP;
using namespace EnumALARM;





class Nibp : public QObject, public moduleAlarm
{

    Q_OBJECT
private:

    QPointer <QTimer> timer =  new QTimer(this);
    int validitySeconds = 5 * 60;

    struct currentSituation
    {

        // from getNibpResult
        int NIBP_DIA;
        int NIBP_SYS;
        int NIBP_MAP;
        int NIBP_PULSE_RATE;
        int NIBP_ERRORMESSAGE;

        // from getNibpAlarmSettingData
        int NIBP_DIA_LIMIT_LOW;
        int NIBP_DIA_LIMIT_HIGH;
        int NIBP_SYS_LIMIT_LOW;
        int NIBP_SYS_LIMIT_HIGH;
        int NIBP_MAP_LIMIT_LOW;
        int NIBP_MAP_LIMIT_HIGH;

        int NIBP_SYS_ALARM_LEVEL = -1;
        int NIBP_DIA_ALARM_LEVEL = -1;
        int NIBP_MAP_ALARM_LEVEL = -1;

        // from getNibpSetting
        int NIBP_UNIT = -1;
    };

    currentSituation CS = currentSituation();

    // finals to send to MGMT (setAlarmBoard)
    struct final_situation
    {
        output alarmParam_NIBP_DIA_HIGH;
        output alarmParam_NIBP_DIA_LOW;
        output alarmParam_NIBP_SYS_LOW;
        output alarmParam_NIBP_SYS_HIGH;
        output alarmParam_NIBP_MAP_LOW;
        output alarmParam_NIBP_MAP_HIGH;

        output alarmParam_NIBP_SELFTEST_FAILED;
        output alarmParam_NIBP_LOOSE_CUFF;
        output alarmParam_NIBP_MODE_ERROR;
        output alarmParam_NIBP_AIR_LEAK;
        output alarmParam_NIBP_AIR_PRESSURE_ERROR;
        output alarmParam_NIBP_WEAK_SIGNAL;
        output alarmParam_NIBP_RANGE_EXCEEDED;
        output alarmParam_NIBP_EXCESSIVE_MOTION;
        output alarmParam_NIBP_OVERPRESSURE;
        output alarmParam_NIBP_PNEUMATIC_LEAK;
        output alarmParam_NIBP_TIMEOUT;
        output alarmParam_NIBP_SYSTEM_FAILURE;
        output alarmParam_NIBP_USER_STOP;
    };
    final_situation FS = final_situation();

    void techAlarms() ;
    void nibpTechAlarms (int ErrorMessage);
    void physAlarms() ;
    void nibpCheckDIA (output P);
    void nibpCheckSYS (output P);
    void nibpCheckMAP (output P);

private Q_SLOT:
    void timedPhysAlarms();

public:

    explicit Nibp(QObject *parent = nullptr);


    inline static bool NIBPSysAlarmActivated = false;
    inline static bool NIBPDiaAlarmActivated = false;
    inline static bool NIBPMapAlarmActivated = false;
    inline static int counter = 0;       // CONSIDERING validity period ==> also used in MGMT
    inline static int NIBP_STATE = 0;    // CONSIDERING enum NIBP_STATE ==> using in MGMT



Q_SIGNALS:
    /* send to server. */
    void sendNIBPAlarmBoard (int alarmCondition, output alarmParam);

public Q_SLOTS:
    /* receive from server. */
    void getNibpResult  (RepNibpResult value);
    void getNibpSetting(RepNibpSetting value);
    void getNibpAlarmSettingData(RepAlarmNibpSetting value);




};

#endif // NIBP_H
