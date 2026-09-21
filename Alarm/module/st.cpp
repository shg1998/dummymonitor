#include "st.h"
#include "qdatetime.h"
#include "qdebug.h"

St::St()
{
    connect(&timer, SIGNAL(timeout()), this, SLOT(handleAlarms()));
    timer.start(1000);
}


void St::handleAlarms()
{
    stFinalSituation STFS;

    output O;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    O.alarmEndTime = formattedTime;



    if (temporarySTCS.stIValue != INVALID && temporarySTCS.stIAlarmActivated)
    {
        O.alarmParameterLimHigh = temporarySTCS.stILimHigh;
        O.alarmParameterLimLow  = temporarySTCS.stILimLow;

        if (temporarySTCS.stIValue > temporarySTCS.stILimHigh)
        {
            O.alarmMsg = "ST I HIGH";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_HIGH;
            O.alarmParameterValue = temporarySTCS.stIValue;
            O.alarmLevel = temporarySTCS.stIAlarmLevel;
            // Entrance Delay
            DELAYTIME.stI_high ++;
            if (DELAYTIME.stI_high == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_I_HIGH = O;
                DELAYTIME.stI_high --;
            }
        } else {DELAYTIME.stI_high = 0;}
        if (temporarySTCS.stIValue < temporarySTCS.stILimLow)
        {
            O.alarmMsg = "ST I LOW";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_LOW;
            O.alarmParameterValue = temporarySTCS.stIValue;
            O.alarmLevel = temporarySTCS.stIAlarmLevel;
            // Entrance Delay
            DELAYTIME.stI_low ++;
            if (DELAYTIME.stI_low == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_I_LOW = O;
                DELAYTIME.stI_low --;
            }
        } else {DELAYTIME.stI_low = 0;}
    } else {DELAYTIME.stI_high = 0; DELAYTIME.stI_low = 0;}

    if (temporarySTCS.stIIValue != INVALID && temporarySTCS.stIIAlarmActivated)
    {
        O.alarmParameterLimHigh = temporarySTCS.stIILimHigh;
        O.alarmParameterLimLow  = temporarySTCS.stIILimLow;

        if (temporarySTCS.stIIValue > temporarySTCS.stIILimHigh)
        {
            O.alarmMsg = "ST II HIGH";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_HIGH;
            O.alarmParameterValue = temporarySTCS.stIIValue;
            O.alarmLevel = temporarySTCS.stIIAlarmLevel;
            // Entrance Delay
            DELAYTIME.stII_high ++;
            if (DELAYTIME.stII_high ++ == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_II_HIGH = O;
                DELAYTIME.stII_high --;
            }
        } else {DELAYTIME.stII_high = 0;}
        if (temporarySTCS.stIIValue < temporarySTCS.stIILimLow)
        {
            O.alarmMsg = "ST II LOW";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_LOW;
            O.alarmParameterValue = temporarySTCS.stIIValue;
            O.alarmLevel = temporarySTCS.stIIAlarmLevel;
            // Entrance Delay
            DELAYTIME.stII_low ++;
            if (DELAYTIME.stII_low ++ == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_II_LOW = O;
                DELAYTIME.stII_low --;
            }
        } else {DELAYTIME.stII_low = 0;}
    } else {DELAYTIME.stII_high = 0; DELAYTIME.stII_low = 0;}

    if (temporarySTCS.stIIIValue != INVALID && temporarySTCS.stIIIAlarmActivated)
    {
        O.alarmParameterLimHigh = temporarySTCS.stIIILimHigh;
        O.alarmParameterLimLow  = temporarySTCS.stIIILimLow;

        if (temporarySTCS.stIIIValue > temporarySTCS.stIIILimHigh)
        {
            O.alarmMsg = "ST III HIGH";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_HIGH;
            O.alarmParameterValue = temporarySTCS.stIIIValue;
            O.alarmLevel = temporarySTCS.stIIIAlarmLevel;
            // Entrance Delay
            DELAYTIME.stIII_high ++;
            if (DELAYTIME.stIII_high == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_III_HIGH = O;
                DELAYTIME.stIII_high --;
            }
        } else {DELAYTIME.stIII_high = 0;}
        if (temporarySTCS.stIIIValue < temporarySTCS.stIIILimLow)
        {
            O.alarmMsg = "ST III LOW";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_LOW;
            O.alarmParameterValue = temporarySTCS.stIIIValue;
            O.alarmLevel = temporarySTCS.stIIIAlarmLevel;
            // Entrance Delay
            DELAYTIME.stIII_low ++;
            if (DELAYTIME.stIII_low == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_III_LOW = O;
                DELAYTIME.stIII_low --;
            }
        } else {DELAYTIME.stIII_low = 0;}
    } else {DELAYTIME.stIII_high = 0; DELAYTIME.stIII_low = 0;}

    if (temporarySTCS.stAVRValue != INVALID && temporarySTCS.stAVRAlarmActivated)
    {
        O.alarmParameterLimHigh = temporarySTCS.stAVRLimHigh;
        O.alarmParameterLimLow  = temporarySTCS.stAVRimLow;

        if (temporarySTCS.stAVRValue > temporarySTCS.stAVRLimHigh)
        {
            O.alarmMsg = "ST AVR HIGH";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_HIGH;
            O.alarmParameterValue = temporarySTCS.stAVRValue;
            O.alarmLevel = temporarySTCS.stAVRAlarmLevel;
            // Entrance Delay
            DELAYTIME.stAVR_high ++;
            if (DELAYTIME.stAVR_high == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_AVR_HIGH = O;
                DELAYTIME.stAVR_high --;
            }
        } else {DELAYTIME.stAVR_high = 0;}
        if (temporarySTCS.stAVRValue < temporarySTCS.stAVRimLow)
        {
            O.alarmMsg = "ST AVR LOW";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_LOW;
            O.alarmParameterValue = temporarySTCS.stAVRValue;
            O.alarmLevel = temporarySTCS.stAVRAlarmLevel;
            // Entrance Delay
            DELAYTIME.stAVR_low ++;
            if (DELAYTIME.stAVR_low == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_AVR_LOW = O;
                DELAYTIME.stAVR_low --;
            }
        } else {DELAYTIME.stAVR_low =0;}
    } else {DELAYTIME.stAVR_high = 0; DELAYTIME.stAVR_low = 0;}

    if (temporarySTCS.stAVLValue != INVALID && temporarySTCS.stAVLAlarmActivated)
    {
        O.alarmParameterLimHigh = temporarySTCS.stAVLLimHigh;
        O.alarmParameterLimLow  = temporarySTCS.stAVLLimLow;

        if (temporarySTCS.stAVLValue > temporarySTCS.stAVLLimHigh)
        {
            O.alarmMsg = "ST AVL HIGH";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_HIGH;
            O.alarmParameterValue = temporarySTCS.stAVLValue;
            O.alarmLevel = temporarySTCS.stAVLAlarmLevel;
            // Entrance Delay
            DELAYTIME.stAVL_high ++;
            if (DELAYTIME.stAVL_high == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_AVL_HIGH = O;
                DELAYTIME.stAVL_high --;
            }
        } else {DELAYTIME.stAVL_high = 0;}
        if (temporarySTCS.stAVLValue < temporarySTCS.stAVLLimLow)
        {
            O.alarmMsg = "ST AVL LOW";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_LOW;
            O.alarmParameterValue = temporarySTCS.stAVLValue;
            O.alarmLevel = temporarySTCS.stAVLAlarmLevel;
            // Entrance Delay
            DELAYTIME.stAVL_low ++;
            if (DELAYTIME.stAVL_low == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_AVL_LOW = O;
                DELAYTIME.stAVL_low --;
            }
        } else {DELAYTIME.stAVL_low = 0;}
    } else {DELAYTIME.stAVL_high = 0; DELAYTIME.stAVL_low = 0;}

    if (temporarySTCS.stAVFValue != INVALID && temporarySTCS.stAVFAlarmActivated)
    {
        O.alarmParameterLimHigh = temporarySTCS.stAVFLimHigh;
        O.alarmParameterLimLow  = temporarySTCS.stAVFLimLow;

        if (temporarySTCS.stAVFValue > temporarySTCS.stAVFLimHigh)
        {
            O.alarmMsg = "ST AVF HIGH";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_HIGH;
            O.alarmParameterValue = temporarySTCS.stAVFValue;
            O.alarmLevel = temporarySTCS.stAVFAlarmLevel;
            // Entrance Delay
            DELAYTIME.stAVF_high ++;
            if (DELAYTIME.stAVF_high == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_AVF_HIGH = O;
                DELAYTIME.stAVF_high --;
            }
        } else {DELAYTIME.stAVF_high = 0;}
        if (temporarySTCS.stAVFValue < temporarySTCS.stAVFLimLow)
        {
            O.alarmMsg = "ST AVF LOW";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_LOW;
            O.alarmParameterValue = temporarySTCS.stAVFValue;
            O.alarmLevel = temporarySTCS.stAVFAlarmLevel;
            // Entrance Delay
            DELAYTIME.stAVF_low ++;
            if (DELAYTIME.stAVF_low == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_AVF_LOW = O;
                DELAYTIME.stAVF_low --;
            }
        } else {DELAYTIME.stAVF_low = 0;}
    } else {DELAYTIME.stAVF_high = 0; DELAYTIME.stAVF_low = 0;}

    if (temporarySTCS.stV1Value != INVALID && temporarySTCS.stV1AlarmActivated)
    {
        O.alarmParameterLimHigh = temporarySTCS.stV1LimHigh;
        O.alarmParameterLimLow  = temporarySTCS.stV1LimLow;

        if (temporarySTCS.stV1Value > temporarySTCS.stV1LimHigh)
        {
            O.alarmMsg = "ST V1 HIGH";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_HIGH;
            O.alarmParameterValue = temporarySTCS.stV1Value;
            O.alarmLevel = temporarySTCS.stV1AlarmLevel;
            // Entrance Delay
            DELAYTIME.stV1_high ++;
            if (DELAYTIME.stV1_high == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_V1_HIGH = O;
                DELAYTIME.stV1_high --;
            }
        } else {DELAYTIME.stV1_high = 0;}
        if (temporarySTCS.stV1Value < temporarySTCS.stV1LimLow)
        {
            O.alarmMsg = "ST V1 LOW";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_LOW;
            O.alarmParameterValue = temporarySTCS.stV1Value;
            O.alarmLevel = temporarySTCS.stV1AlarmLevel;
            // Entrance Delay
            DELAYTIME.stV1_low ++;
            if (DELAYTIME.stV1_low == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_V1_LOW = O;
                DELAYTIME.stV1_low --;
            }
        } else {DELAYTIME.stV1_low = 0;}
    } else {DELAYTIME.stV1_high = 0; DELAYTIME.stV1_low = 0;}

    if (temporarySTCS.stV2Value != INVALID && temporarySTCS.stV2AlarmActivated)
    {
        O.alarmParameterLimHigh = temporarySTCS.stV2LimHigh;
        O.alarmParameterLimLow  = temporarySTCS.stV2LimLow;

        if (temporarySTCS.stV2Value > temporarySTCS.stV2LimHigh)
        {
            O.alarmMsg = "ST V2 HIGH";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_HIGH;
            O.alarmParameterValue = temporarySTCS.stV2Value;
            O.alarmLevel = temporarySTCS.stV2AlarmLevel;
            // Entrance Delay
            DELAYTIME.stV2_high ++;
            if (DELAYTIME.stV2_high == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_V2_HIGH = O;
                DELAYTIME.stV2_high --;
            }
        } else {DELAYTIME.stV2_high = 0;}
        if (temporarySTCS.stV2Value < temporarySTCS.stV2LimLow)
        {
            O.alarmMsg = "ST V2 LOW";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_LOW;
            O.alarmParameterValue = temporarySTCS.stV2Value;
            O.alarmLevel = temporarySTCS.stV2AlarmLevel;
            // Entrance Delay
            DELAYTIME.stV2_low ++;
            if (DELAYTIME.stV2_low == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_V2_LOW = O;
                DELAYTIME.stV2_low --;
            }
        } else {DELAYTIME.stV2_low = 0;}
    } else {DELAYTIME.stV2_high = 0; DELAYTIME.stV2_low = 0;}

    if (temporarySTCS.stV3Value != INVALID && temporarySTCS.stV3AlarmActivated)
    {
        O.alarmParameterLimHigh = temporarySTCS.stV3LimHigh;
        O.alarmParameterLimLow  = temporarySTCS.stV3LimLow;

        if (temporarySTCS.stV3Value > temporarySTCS.stV3LimHigh)
        {
            O.alarmMsg = "ST V3 HIGH";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_HIGH;
            O.alarmParameterValue = temporarySTCS.stV3Value;
            O.alarmLevel = temporarySTCS.stV3AlarmLevel;
            // Entrance Delay
            DELAYTIME.stV3_high ++;
            if (DELAYTIME.stV3_high == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_V3_HIGH = O;
                DELAYTIME.stV3_high --;
            }
        } else {DELAYTIME.stV3_high = 0;}
        if (temporarySTCS.stV3Value < temporarySTCS.stV3LimLow)
        {
            O.alarmMsg = "ST V3 LOW";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_LOW;
            O.alarmParameterValue = temporarySTCS.stV3Value;
            O.alarmLevel = temporarySTCS.stV3AlarmLevel;
            // Entrance Delay
            DELAYTIME.stV3_low ++;
            if (DELAYTIME.stV3_low == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_V3_LOW = O;
                DELAYTIME.stV3_low --;
            }
        } else {DELAYTIME.stV3_low = 0;}
    } else {DELAYTIME.stV3_high = 0; DELAYTIME.stV3_low = 0;}

    if (temporarySTCS.stV4Value != INVALID && temporarySTCS.stV4AlarmActivated)
    {
        O.alarmParameterLimHigh = temporarySTCS.stV4LimHigh;
        O.alarmParameterLimLow  = temporarySTCS.stV4LimLow;

        if (temporarySTCS.stV4Value > temporarySTCS.stV4LimHigh)
        {
            O.alarmMsg = "ST V4 HIGH";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_HIGH;
            O.alarmParameterValue = temporarySTCS.stV4Value;
            O.alarmLevel = temporarySTCS.stV4AlarmLevel;
            // Entrance Delay
            DELAYTIME.stV4_high ++;
            if (DELAYTIME.stV4_high == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_V4_HIGH = O;
                DELAYTIME.stV4_high --;
            }
        } else {DELAYTIME.stV4_high = 0;}
        if (temporarySTCS.stV4Value < temporarySTCS.stV4LimLow)
        {
            O.alarmMsg = "ST V4 LOW";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_LOW;
            O.alarmParameterValue = temporarySTCS.stV4Value;
            O.alarmLevel = temporarySTCS.stV4AlarmLevel;
            // Entrance Delay
            DELAYTIME.stV4_low ++;
            if (DELAYTIME.stV4_low == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_V4_LOW = O;
                DELAYTIME.stV4_low --;
            }
        } else {DELAYTIME.stV4_low = 0;}
    } else {DELAYTIME.stV4_high = 0; DELAYTIME.stV4_low = 0;}

    if (temporarySTCS.stV5Value != INVALID && temporarySTCS.stV5AlarmActivated)
    {
        O.alarmParameterLimHigh = temporarySTCS.stV5LimHigh;
        O.alarmParameterLimLow  = temporarySTCS.stV5LimLow;

        if (temporarySTCS.stV5Value > temporarySTCS.stV5LimHigh)
        {
            O.alarmMsg = "ST V5 HIGH";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_HIGH;
            O.alarmParameterValue = temporarySTCS.stV5Value;
            O.alarmLevel = temporarySTCS.stV5AlarmLevel;
            // Entrance Delay
            DELAYTIME.stV5_high ++;
            if (DELAYTIME.stV5_high == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_V5_HIGH = O;
                DELAYTIME.stV5_high --;
            }
        } else {DELAYTIME.stV5_high = 0;}
        if (temporarySTCS.stV5Value < temporarySTCS.stV5LimLow)
        {
            O.alarmMsg = "ST V5 LOW";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_LOW;
            O.alarmParameterValue = temporarySTCS.stV5Value;
            O.alarmLevel = temporarySTCS.stV5AlarmLevel;
            // Entrance Delay
            DELAYTIME.stV5_low ++;
            if (DELAYTIME.stV5_low == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_V5_LOW = O;
                DELAYTIME.stV5_low --;
            }
        } else {DELAYTIME.stV5_low = 0;}
    } else {DELAYTIME.stV5_high = 0; DELAYTIME.stV5_low = 0;}

    if (temporarySTCS.stV6Value != INVALID && temporarySTCS.stV6AlarmActivated)
    {
        O.alarmParameterLimHigh = temporarySTCS.stV6LimHigh;
        O.alarmParameterLimLow  = temporarySTCS.stV6LimLow;

        if (temporarySTCS.stV6Value > temporarySTCS.stV6LimHigh)
        {
            O.alarmMsg = "ST V6 HIGH";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_HIGH;
            O.alarmParameterValue = temporarySTCS.stV6Value;
            O.alarmLevel = temporarySTCS.stV6AlarmLevel;
            // Entrance Delay
            DELAYTIME.stV6_high ++;
            if (DELAYTIME.stV6_high == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_V6_HIGH = O;
                DELAYTIME.stV6_high --;
            }
        } else {DELAYTIME.stV6_high = 0;}
        if (temporarySTCS.stV6Value < temporarySTCS.stV6LimLow)
        {
            O.alarmMsg = "ST V6 LOW";
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_LOW;
            O.alarmParameterValue = temporarySTCS.stV6Value;
            O.alarmLevel = temporarySTCS.stV6AlarmLevel;
            // Entrance Delay
            DELAYTIME.stV6_low ++;
            if (DELAYTIME.stV6_low == ENTRANCE_DELAY)
            {
                STFS.alarmParam_ST_V6_LOW = O;
                DELAYTIME.stV6_low --;
            }
        } else {DELAYTIME.stV6_low = 0;}
    } else {DELAYTIME.stV6_high = 0; DELAYTIME.stV6_low = 0;}

    Q_EMIT sendStAlarmConditionToECG (STFS);
}

void St::getStConditions(const stCurrentSituation STCS)
{
    temporarySTCS = STCS;
}



