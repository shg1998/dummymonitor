#include "alarmlimits.h"
#include "enumeration/ealarm.h"

using namespace EnumALARM;

namespace {

// ALARM_LEVEL_1 (0) is the most urgent one. The protocol knows 1..3 (0 = alarm off).
int protocolLevel(const QMap<int, int> &levels, int item)
{
    const int level = levels.value(item, ALARM_LEVEL_2);
    return qBound(1, level + 1, 3);
}

// the setting holds the index of the menu (10, 20, 30, 40 s), the protocol wants the seconds
int apneaSeconds(int delayIndex)
{
    return (qBound(0, delayIndex, 3) + 1) * 10;
}

bool isEnabled(const QMap<int, bool> &enable, int item)
{
    return enable.value(item, true);
}

}

AlarmLimits::AlarmLimits(QObject *parent) :
    SMN(parent)
{
}

void AlarmLimits::getAlarmEcgSetting(RepAlarmEcgSetting value)
{
    // HR limits : tachy = high, brady = low
    getSMN_LIMIT(SMN_LIMIT_HR, value.tachyRate(), value.bradyRate(),
                 isEnabled(value.enable(), ALARM_ECG_ITEM_SETTING_HR_PR),
                 protocolLevel(value.level(), ALARM_ECG_ITEM_SETTING_HR_PR), 0);
}

void AlarmLimits::getAlarmNibpSetting(RepAlarmNibpSetting value)
{
    getSMN_LIMIT(SMN_LIMIT_NIBP_SYS, value.nibpSYSHigh(), value.nibpSYSLow(),
                 isEnabled(value.enable(), ALARM_NIBP_ITEM_SETTING_S),
                 protocolLevel(value.level(), ALARM_NIBP_ITEM_SETTING_S), 0);
    getSMN_LIMIT(SMN_LIMIT_NIBP_DIA, value.nibpDIAHigh(), value.nibpDIALow(),
                 isEnabled(value.enable(), ALARM_NIBP_ITEM_SETTING_D),
                 protocolLevel(value.level(), ALARM_NIBP_ITEM_SETTING_D), 0);
    getSMN_LIMIT(SMN_LIMIT_NIBP_MAP, value.nibpMAPHigh(), value.nibpMAPLow(),
                 isEnabled(value.enable(), ALARM_NIBP_ITEM_SETTING_M),
                 protocolLevel(value.level(), ALARM_NIBP_ITEM_SETTING_M), 0);
}

void AlarmLimits::getAlarmSpo2Setting(RepAlarmSpo2Setting value)
{
    getSMN_LIMIT(SMN_LIMIT_SPO2, value.spo2High(), value.spo2Low(),
                 isEnabled(value.enable(), ALARM_SPO2_ITEM_SETTING_SPO2),
                 protocolLevel(value.level(), ALARM_SPO2_ITEM_SETTING_SPO2), 0);
}

void AlarmLimits::getAlarmIbpSetting(const RepAlarmIbpSetting &value, int firstLimit)
{
    getSMN_LIMIT(firstLimit + 0, value.ibpSYSHigh(), value.ibpSYSLow(),
                 isEnabled(value.enable(), ALARM_IBP_ITEM_SETTING_S),
                 protocolLevel(value.level(), ALARM_IBP_ITEM_SETTING_S), 0);
    getSMN_LIMIT(firstLimit + 1, value.ibpDIAHigh(), value.ibpDIALow(),
                 isEnabled(value.enable(), ALARM_IBP_ITEM_SETTING_D),
                 protocolLevel(value.level(), ALARM_IBP_ITEM_SETTING_D), 0);
    getSMN_LIMIT(firstLimit + 2, value.ibpMEANHigh(), value.ibpMEANLow(),
                 isEnabled(value.enable(), ALARM_IBP_ITEM_SETTING_M),
                 protocolLevel(value.level(), ALARM_IBP_ITEM_SETTING_M), 0);
}

void AlarmLimits::getAlarmIbp1Setting(RepAlarmIbpSetting value)
{
    getAlarmIbpSetting(value, SMN_LIMIT_IBP1_SYS);
}

void AlarmLimits::getAlarmIbp2Setting(RepAlarmIbpSetting value)
{
    getAlarmIbpSetting(value, SMN_LIMIT_IBP2_SYS);
}

void AlarmLimits::getAlarmTempSetting(RepAlarmTempSetting value)
{
    getSMN_LIMIT(SMN_LIMIT_T1, value.tempT1High(), value.tempT1Low(),
                 isEnabled(value.enable(), ALARM_TEMP_ITEM_SETTING_1),
                 protocolLevel(value.level(), ALARM_TEMP_ITEM_SETTING_1), 0);
    getSMN_LIMIT(SMN_LIMIT_T2, value.tempT2High(), value.tempT2Low(),
                 isEnabled(value.enable(), ALARM_TEMP_ITEM_SETTING_2),
                 protocolLevel(value.level(), ALARM_TEMP_ITEM_SETTING_2), 0);
    getSMN_LIMIT(SMN_LIMIT_DT, value.tempDTHigh(), value.tempDTLow(),
                 isEnabled(value.enable(), ALARM_TEMP_ITEM_SETTING_DELTA),
                 protocolLevel(value.level(), ALARM_TEMP_ITEM_SETTING_DELTA), 0);
}

void AlarmLimits::getAlarmRespSetting(RepAlarmRespSetting value)
{
    getSMN_LIMIT(SMN_LIMIT_RR, value.respHigh(), value.respLow(),
                 isEnabled(value.enable(), ALARM_RESP_ITEM_SETTING_RATE),
                 protocolLevel(value.level(), ALARM_RESP_ITEM_SETTING_RATE), apneaSeconds(value.apneaDelay()));
}

void AlarmLimits::getAlarmGasSetting(RepAlarmGasSetting value)
{
    // the high limit of FiCO2 is the only one it has
    getSMN_LIMIT(SMN_LIMIT_ETCO2, value.etCo2High(), value.etCo2Low(),
                 isEnabled(value.enable(), ALARM_GAS_ITEM_SETTING_EtCO2),
                 protocolLevel(value.level(), ALARM_GAS_ITEM_SETTING_EtCO2), 0);
    getSMN_LIMIT(SMN_LIMIT_FICO2, value.fiCo2High(), 0,
                 isEnabled(value.enable(), ALARM_GAS_ITEM_SETTING_FiCO2),
                 protocolLevel(value.level(), ALARM_GAS_ITEM_SETTING_FiCO2), 0);
    getSMN_LIMIT(SMN_LIMIT_AWRR, value.awRRHigh(), value.awRRLow(),
                 isEnabled(value.enable(), ALARM_GAS_ITEM_SETTING_AWRR),
                 protocolLevel(value.level(), ALARM_GAS_ITEM_SETTING_AWRR), apneaSeconds(value.apneaDelay()));
}
