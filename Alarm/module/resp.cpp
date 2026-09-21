#include "resp.h"

Resp::Resp(QObject *parent) : QObject(parent)
{

}

void Resp::RespFlag(RepRespFlag value)
{
    CS.RESP_CHECKLEAD = value.checkLead ();
    Resp::techAlarms();
}

void Resp::getResp(RepRespParamResult value)
{
    CS.RESP_RATE = value.respRate ();

    if (value.apnea () == 0)
        CS.RESP_APNEA = false;
    else
        CS.RESP_APNEA = true;

    Resp::physAlarms ();
}

void Resp::getRespSetting(RepRespSetting value)
{

}

void Resp::getAlarmRespSetting(RepAlarmRespSetting value)
{
    RESPRateAlarmActivated = value.enable ().value (ALARM_RESP_ITEM_SETTING_RATE);
    RESPApneaAlarmActivated= value.enable ().value (ALARM_RESP_ITEM_SETTING_APNEA);


    CS.APNEA_ALARM_LEVEL = value.level ().value (ALARM_RESP_ITEM_SETTING_APNEA);
    CS.RESP_ALARM_LEVEL  = value.level ().value (ALARM_RESP_ITEM_SETTING_RATE);

    CS.RESP_RATE_LIM_HIGH = value.respHigh ();
    CS.RESP_RATE_LIM_LOW = value.respLow ();
}

void Resp::techAlarms()
{
    final_situation temporary_tech;

    output O;
    O.alarmLevel = ALARM_LEVEL_2;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    O.alarmEndTime = formattedTime;

    if (CS.RESP_CHECKLEAD)
    {
        O.alarmMsg = "RESP CHECK LEADS";
        temporary_tech.alarmParam_RESP_CHECK_LEADS = O;
    }
    FS.alarmParam_RESP_CHECK_LEADS           = temporary_tech.alarmParam_RESP_CHECK_LEADS;                Q_EMIT sendRESPAlarmBoard (RESP_TECH_CHECK_LEADS, FS.alarmParam_RESP_CHECK_LEADS);
}

void Resp::physAlarms()
{
    final_situation temporary_phys;

    output O;
    O.alarmLevel = CS.RESP_ALARM_LEVEL;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    O.alarmEndTime = formattedTime;
    O.alarmParameterValue = CS.RESP_RATE;
    O.alarmParameterLimHigh = CS.RESP_RATE_LIM_HIGH;
    O.alarmParameterLimLow = CS.RESP_RATE_LIM_LOW;


    if (CS.RESP_APNEA && RESPApneaAlarmActivated)
    {
        O.alarmLevel = CS.APNEA_ALARM_LEVEL;
        O.alarmMsg = "RESP APNEA";
        temporary_phys.alarmParam_RESP_APNEA = O;
    }
    else if (!CS.RESP_CHECKLEAD && RESPRateAlarmActivated)
    {
        if (CS.RESP_RATE > CS.RESP_RATE_LIM_HIGH && CS.RESP_RATE != INVALID_RESP_RATE)
        {
            O.physioAlarmSituation = ALARM_SITUATION_HIGH;
            O.alarmMsg = "RESP RATE HIGH";
            temporary_phys.alarmParam_RESP_RATE_HIGH = O;
        }

        if (CS.RESP_RATE < CS.RESP_RATE_LIM_LOW && CS.RESP_RATE != INVALID_RESP_RATE)
        {
            O.physioAlarmSituation = ALARM_SITUATION_LOW;
            O.alarmMsg = "RESP RATE LOW";
            temporary_phys.alarmParam_RESP_RATE_LOW = O;
        }

    }
    FS.alarmParam_RESP_RATE_HIGH    = temporary_phys.alarmParam_RESP_RATE_HIGH;     Q_EMIT sendRESPAlarmBoard (RESP_PHYS_RATE_HIGH, FS.alarmParam_RESP_RATE_HIGH);
    FS.alarmParam_RESP_RATE_LOW     = temporary_phys.alarmParam_RESP_RATE_LOW;      Q_EMIT sendRESPAlarmBoard (RESP_PHYS_RATE_LOW, FS.alarmParam_RESP_RATE_LOW);
    FS.alarmParam_RESP_APNEA        = temporary_phys.alarmParam_RESP_APNEA;         Q_EMIT sendRESPAlarmBoard (RESP_PHYS_APNEA, FS.alarmParam_RESP_APNEA);
}
