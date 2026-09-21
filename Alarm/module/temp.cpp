#include "temp.h"

Temp::Temp(QObject *parent) : QObject(parent)
{


}

void Temp::getTempSettingData(RepTempSetting value)
{

}

void Temp::getTempAlarmSettingData(RepAlarmTempSetting value)
{
    CS.T1_LIM_LOW = value.tempT1Low ();
    CS.T1_LIM_HIGH= value.tempT1High ();

    CS.T2_LIM_LOW = value.tempT2Low ();
    CS.T2_LIM_HIGH = value.tempT2High ();

    CS.DT_LIM_LOW = value.tempDTLow ();
    CS.DT_LIM_HIGH = value.tempDTHigh ();

    CS.T1_ALARM_LEVEL = value.level ().value (ALARM_TEMP_ITEM_SETTING_1);
    CS.T2_ALARM_LEVEL = value.level ().value (ALARM_TEMP_ITEM_SETTING_2);
    CS.DT_ALARM_LEVEL = value.level ().value (ALARM_TEMP_ITEM_SETTING_DELTA);



    TEMP1AlarmActivated = value.enable ().value (ALARM_TEMP_ITEM_SETTING_1);
    TEMP2AlarmActivated = value.enable ().value (ALARM_TEMP_ITEM_SETTING_2);
    DELTAtAlarmActivated= value.enable ().value (ALARM_TEMP_ITEM_SETTING_DELTA);

    Temp::physAlarms();
}

void Temp::getTempResultParam(RepTempResult value)
{
    CS.T1 = value.t1 ();
    CS.T2 = value.t2 ();
    CS.DT = value.td ();

    Temp::physAlarms();
}

void Temp::physAlarms()
{


    final_situation temporary;


        if (CS.T1 != NO_DATA && TEMP1AlarmActivated)
        {
            if (CS.T1 < CS.T1_LIM_LOW)
                temporary.alarmParam_TEMP_T1_LOW  = handleLower  (CS, 1);
            if (CS.T1 > CS.T1_LIM_HIGH)
                temporary.alarmParam_TEMP_T1_HIGH = handleHigher (CS, 1);
        }

        if (CS.T2 != NO_DATA && TEMP2AlarmActivated)
        {
            if (CS.T2 < CS.T2_LIM_LOW)
                temporary.alarmParam_TEMP_T2_LOW  = handleLower  (CS, 2);
            if (CS.T2 > CS.T2_LIM_HIGH)
                temporary.alarmParam_TEMP_T2_HIGH = handleHigher (CS, 2);
        }

        if (CS.DT != NO_DATA && DELTAtAlarmActivated)
        {
            if (CS.DT < CS.DT_LIM_LOW)
                temporary.alarmParam_TEMP_DT_LOW  = handleLower  (CS, DIFF_TEMP);
            if (CS.DT > CS.DT_LIM_HIGH)
                temporary.alarmParam_TEMP_DT_HIGH = handleHigher (CS, DIFF_TEMP);
        }

    FS.alarmParam_TEMP_T1_HIGH    = temporary.alarmParam_TEMP_T1_HIGH;          Q_EMIT sendTEMPAlarmBoard (TEMP_PHYS_T1_HIGH, FS.alarmParam_TEMP_T1_HIGH);
    FS.alarmParam_TEMP_T2_HIGH    = temporary.alarmParam_TEMP_T2_HIGH;          Q_EMIT sendTEMPAlarmBoard (TEMP_PHYS_T2_HIGH, FS.alarmParam_TEMP_T2_HIGH);
    FS.alarmParam_TEMP_T1_LOW     = temporary.alarmParam_TEMP_T1_LOW;           Q_EMIT sendTEMPAlarmBoard (TEMP_PHYS_T1_LOW, FS.alarmParam_TEMP_T1_LOW);
    FS.alarmParam_TEMP_T2_LOW     = temporary.alarmParam_TEMP_T2_LOW;           Q_EMIT sendTEMPAlarmBoard (TEMP_PHYS_T2_LOW, FS.alarmParam_TEMP_T2_LOW);
    FS.alarmParam_TEMP_DT_HIGH    = temporary.alarmParam_TEMP_DT_HIGH;          Q_EMIT sendTEMPAlarmBoard (TEMP_PHYS_DT_HIGH, FS.alarmParam_TEMP_DT_HIGH);
    FS.alarmParam_TEMP_DT_LOW     = temporary.alarmParam_TEMP_DT_LOW;           Q_EMIT sendTEMPAlarmBoard (TEMP_PHYS_DT_LOW, FS.alarmParam_TEMP_DT_LOW);

}

moduleAlarm::output Temp::handleLower(currentSituation Cs, int channel)
{
    output p;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    p.alarmEndTime = formattedTime;
    p.physioAlarmSituation = ALARM_SITUATION_LOW;
    p.alarmMsg = "TEMP" + QString::number(channel) + " LOW";

    if (channel == 1)
    {
        p.alarmLevel            = Cs.T1_ALARM_LEVEL;
        p.alarmParameterLimLow  = Cs.T1_LIM_LOW;
        p.alarmParameterLimHigh = Cs.T1_LIM_HIGH;
        p.alarmParameterValue   = Cs.T1;
    }

    if (channel == 2)
    {
        p.alarmLevel            = Cs.T2_ALARM_LEVEL;
        p.alarmParameterLimLow  = Cs.T2_LIM_LOW;
        p.alarmParameterLimHigh = Cs.T2_LIM_HIGH;
        p.alarmParameterValue   = Cs.T2;
    }

    if (channel == DIFF_TEMP)
    {
        p.alarmLevel            = Cs.DT_ALARM_LEVEL;
        p.alarmParameterLimLow  = Cs.DT_LIM_LOW;
        p.alarmParameterLimHigh = Cs.DT_LIM_HIGH;
        p.alarmParameterValue   = Cs.DT;
        p.alarmMsg = "DIFF TEMP LOW";
    }

    return p;
}

moduleAlarm::output Temp::handleHigher(currentSituation Cs, int channel)
{
    output p;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    p.alarmEndTime = formattedTime;
    p.physioAlarmSituation = ALARM_SITUATION_HIGH;
    p.alarmMsg = "TEMP" + QString::number(channel) + " HIGH";

    if (channel == 1)
    {
        p.alarmLevel            = Cs.T1_ALARM_LEVEL;
        p.alarmParameterLimLow  = Cs.T1_LIM_LOW;
        p.alarmParameterLimHigh = Cs.T1_LIM_HIGH;
        p.alarmParameterValue   = Cs.T1;
    }

    if (channel == 2)
    {
        p.alarmLevel            = Cs.T2_ALARM_LEVEL;
        p.alarmParameterLimLow  = Cs.T2_LIM_LOW;
        p.alarmParameterLimHigh = Cs.T2_LIM_HIGH;
        p.alarmParameterValue   = Cs.T2;
    }

    if (channel == DIFF_TEMP)
    {
        p.alarmLevel            = Cs.DT_ALARM_LEVEL;
        p.alarmParameterLimLow  = Cs.DT_LIM_LOW;
        p.alarmParameterLimHigh = Cs.DT_LIM_HIGH;
        p.alarmParameterValue   = Cs.DT;
        p.alarmMsg = "DIFF TEMP HIGH";
    }

    return p;
}



