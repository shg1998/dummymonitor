#ifndef GAS_H
#define GAS_H

#include <QObject>
#include <QTimer>
#include "modulealarm.h"
#include "rep_ipcGlobal_merged.h"
#include "enumeration/egas.h"
#include "enumeration/eresp.h"

using namespace EnumALARM;
using namespace EnumRESP;



#define INVALID_RESP_RATE       255

// sensor error register
#define     SOFTWARE_ERROR      0x1
#define     HARDWARE_ERROR      0x2
#define     MOTOR_SPEED_OUT     0x4
#define     FACTORY_CAL_LOST    0x8

// adapter status register
#define     REPLACE_ADAPTER     0x1
#define     NO_ADAPTER          0x2
#define     O2_PORT_FAILURE     0x4

// data valid register
#define     CO2_INVALID         0x1
#define     N2O_INVALID         0x2
#define     AGENT_INVALID       0x4
#define     O2_INVALID          0x8
#define     INT_TEMP_INVLD      0x10
#define     AMBI_PRESS_INVLD    0x20
#define     ZERO_REF_CAL_REQ    0x40
#define     AGENT_UNRELIABLE    0x80

// sensor service status register
#define     ZERO_CAL_DISABLED   0x1
#define     ZERO_IN_PROGRESS    0x2



//// invalid mom vals
//#define     INVALID_CO2_MOM_VAL (float)25.5
//#define     INVALID_RR_MOM_VAL 255

class Gas: public QObject, public moduleAlarm
{
    Q_OBJECT
public:
    explicit Gas(QObject *parent = nullptr);
    inline static bool EtCO2AlarmActivated      = true;
    inline static bool FiCO2AlarmActivated      = true;
    inline static bool ApneaGasAlarmActivated   = true;
    inline static bool AWRRAlarmActivated       = true;

    inline static bool RESPRateAlarmActivated  = false;
    inline static bool RESPApneaAlarmActivated = true;


Q_SIGNALS:
    /* send to server. */
    void sendGasAlarmBoard (int alarmCondition, output alarmParam);
    void sendRESPAlarmBoard (int alarmCondition, output alarmParam);


public Q_SLOTS:
    /* receive from server. */
    void getGasData(RepGasParamResult value);
    void getGasSettingData(RepGasSetting value);
    void getGasAlarmSettingData(RepAlarmGasSetting value);

    void RespFlag(RepRespFlag value);
    void getResp(RepRespParamResult value);
    void getRespSetting (RepRespSetting value);
    void getAlarmRespSetting (RepAlarmRespSetting value);
    void delayedOnsetApnea();




private:

    // invalids
    static constexpr float INVALID_CO2_MOM_VAL = 25.5f;
    static constexpr int   INVALID_RR_MOM_VAL  = 255;
    static constexpr uint8_t APNEA = 0x02; // STATUS (STS - in data frame layout)
    QTimer* apneaDelayTimer = new QTimer;
    int apneaDelay = -1;
    bool apneaTimerRunning = false;

    struct currentSituation
    {
        // values
        float   EtCO2;
        float   FiCO2;
        float   co2MomVal;
        int     AWRR;
        bool    gasApnea;




        // limits
        float   EtCO2_LIM_LOW;
        float   EtCO2_LIM_HIGH;

        float   FiCO2_LIM_HIGH;

        int     AWRR_LIM_HIGH;
        int     AWRR_LIM_LOW;


        // levels
        int     EtCO2_LEVEL = ALARM_LEVEL_1;
        int     FiCO2_LEVEL = ALARM_LEVEL_2;
        int     AWRR_LEVEL = ALARM_LEVEL_3;

        // others
        int     WorkMode;
        int     AdapterStatus;
        int     DataValidReg;
        int     serviceStatusReg;
        int     sensorErrorReg;
        bool    noSensorFlag = true;
        bool    firstTime = true;




        int RESP_RATE;
        int RESP_RATE_LIM_LOW;
        int RESP_RATE_LIM_HIGH;

        int RESP_ALARM_LEVEL;
        int APNEA_ALARM_LEVEL;


        bool RESP_APNEA;
        bool RESP_CHECKLEAD;
        bool respModuleActive;
    };
    currentSituation CS = currentSituation();




    // finals to send to MGMT
    struct final_situation
    {
        // GAS PHYSIOLOGICALS
        output alarmParam_GAS_AWRR_HIGH;
        output alarmParam_GAS_AWRR_LOW;

        output alarmParam_GAS_EtCO2_HIGH;
        output alarmParam_GAS_EtCO2_LOW;

        output alarmParam_GAS_FiCO2_HIGH;

        output alarmParam_GAS_CO2_APNEA;


        // GAS TECHNICALS
        output alarmParam_GAS_SYSTEM_FAULT1;
        output alarmParam_GAS_SYSTEM_FAULT2;
        output alarmParam_GAS_SYSTEM_FAULT3;
        output alarmParam_GAS_SYSTEM_FAULT4;
        output alarmParam_GAS_CO2_INVALID;
        output alarmParam_GAS_CO2_REPLACE_ADAPTER;
        output alarmParam_GAS_INVALID_INTERNAL_TEMP;
        output alarmParam_GAS_INVALID_AMBI_PRESS;
        output alarmParam_GAS_ZERO_REF_CALIB_REQ;
        output alarmParam_GAS_CO2_NO_ADAPTER;
        output alarmParam_GAS_CO2_NO_SENSOR;
        output alarmParam_GAS_ZERO_IN_PROGRESS;

        // message
        output alarmParam_GAS_CO2_STANDBY;
        //output alarmParam_GAS_UNABLE_ZERO_WARMUP;// no need. the zero button is deactivated on starting up and during zeroing.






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
    void clearRespAlarms();
    void clearGasAlarms();

};

#endif // GAS_H
