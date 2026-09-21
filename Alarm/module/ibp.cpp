#include "ibp.h"
using namespace EnumIBP;

Ibp::Ibp(QObject *parent) : QObject(parent)
{

    CS1.firstTime = true;
    CS2.firstTime = true;
}

void Ibp::getIBP1Result(RepIbpParamResult value)
{
    CS1.IBP_SYS = value.sys ();
    CS1.IBP_DIA = value.dia ();
    CS1.IBP_MEAN= value.mean ();
    CS1.calibMsg = value.msgCalib ();
    CS1.flagMsg = value.msgFlag ();
    CS1.zeroMsg = value.msgZero ();


    if (CS1.firstTime && CS1.flagMsg == IBP_FLAG_INIT)
    {
        return;
    }

    if (CS1.flagMsg == IBP_FLAG_NO_SENSOR)
    {
        if (!CS1.firstTime)
        {
            IBPtechAlarms(CS1, 1);
        }
    }
    else
    {
        if (CS1.firstTime) {CS1.firstTime = false;}
        IBPtechAlarms(CS1, 1);
    }
}

void Ibp::getIBP2Result(RepIbpParamResult value)
{
    CS2.IBP_SYS = value.sys ();
    CS2.IBP_DIA = value.dia ();
    CS2.IBP_MEAN= value.mean ();
    CS2.calibMsg = value.msgCalib ();
    CS2.flagMsg = value.msgFlag ();
    CS2.zeroMsg = value.msgZero ();

    if (CS2.firstTime && CS2.flagMsg == IBP_FLAG_INIT)
    {
        return;
    }

    if (CS2.flagMsg == IBP_FLAG_NO_SENSOR)
    {
        if (!CS2.firstTime)
        {
            IBPtechAlarms(CS2, 2);
        }
    }
    else
    {
        if (CS2.firstTime) {CS2.firstTime = false;}
        IBPtechAlarms(CS2, 2);
    }
}
void Ibp::getIBP3Result(RepIbpParamResult value)
{

}
void Ibp::getIBP4Result(RepIbpParamResult value)
{

}

void Ibp::getIBP1SettingData(RepIbpSetting value)
{
    CS1.ART_CATH_DISCON_ALM_ACTIVATED = value.artCathDisconnectALM ();
    CS1.label = value.label ();
}
void Ibp::getIBP2SettingData(RepIbpSetting value)
{
    CS2.ART_CATH_DISCON_ALM_ACTIVATED = value.artCathDisconnectALM ();
    CS2.label = value.label ();
}
void Ibp::getIBP3SettingData(RepIbpSetting value)
{

}
void Ibp::getIBP4SettingData(RepIbpSetting value)
{

}

void Ibp::getIBP1AlarmSettingData(RepAlarmIbpSetting value)
{

    CS1.IBP_ALARM_SYS_ACTIVATED = value.enable ().value (ALARM_IBP_ITEM_SETTING_S);
    CS1.IBP_ALARM_DIA_ACTIVATED = value.enable ().value (ALARM_IBP_ITEM_SETTING_D);
    CS1.IBP_ALARM_MEAN_ACTIVATED= value.enable ().value (ALARM_IBP_ITEM_SETTING_M);


    CS1.IBP_SYS_LIM_LOW      = value.ibpSYSLow ();
    CS1.IBP_SYS_LIM_HIGH     = value.ibpSYSHigh ();
    CS1.IBP_DIA_LIM_LOW      = value.ibpDIALow ();
    CS1.IBP_DIA_LIM_HIGH     = value.ibpDIAHigh ();
    CS1.IBP_MEAN_LIM_LOW     = value.ibpMEANLow ();
    CS1.IBP_MEAN_LIM_HIGH    = value.ibpMEANHigh ();
    CS1.IBP_MEAN_ALARM_LEVEL = value.level ().value (ALARM_IBP_ITEM_SETTING_M);
    CS1.IBP_SYS_ALARM_LEVEL  = value.level ().value (ALARM_IBP_ITEM_SETTING_S);
    CS1.IBP_DIA_ALARM_LEVEL  = value.level ().value (ALARM_IBP_ITEM_SETTING_D);

}
void Ibp::getIBP2AlarmSettingData(RepAlarmIbpSetting value)
{
    CS2.IBP_ALARM_SYS_ACTIVATED = value.enable ().value (ALARM_IBP_ITEM_SETTING_S);
    CS2.IBP_ALARM_DIA_ACTIVATED = value.enable ().value (ALARM_IBP_ITEM_SETTING_D);
    CS2.IBP_ALARM_MEAN_ACTIVATED= value.enable ().value (ALARM_IBP_ITEM_SETTING_M);


    CS2.IBP_SYS_LIM_LOW      = value.ibpSYSLow ();
    CS2.IBP_SYS_LIM_HIGH     = value.ibpSYSHigh ();
    CS2.IBP_DIA_LIM_LOW      = value.ibpDIALow ();
    CS2.IBP_DIA_LIM_HIGH     = value.ibpDIAHigh ();
    CS2.IBP_MEAN_LIM_LOW     = value.ibpMEANLow ();
    CS2.IBP_MEAN_LIM_HIGH    = value.ibpMEANHigh ();
    CS2.IBP_MEAN_ALARM_LEVEL = value.level ().value (ALARM_IBP_ITEM_SETTING_M);
    CS2.IBP_SYS_ALARM_LEVEL  = value.level ().value (ALARM_IBP_ITEM_SETTING_S);
    CS2.IBP_DIA_ALARM_LEVEL  = value.level ().value (ALARM_IBP_ITEM_SETTING_D);
}
void Ibp::getIBP3AlarmSettingData(RepAlarmIbpSetting value)
{

}
void Ibp::getIBP4AlarmSettingData(RepAlarmIbpSetting value)
{

}

void Ibp::IBPtechAlarms(currentSituation CS, int channel)
{
    final_situation temporary1;

    output O;
    O.alarmLevel = ALARM_LEVEL_2;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    O.alarmEndTime = formattedTime;



    if (!CS.firstTime && CS.flagMsg == IBP_FLAG_NO_SENSOR)
    {
        O.alarmMsg = "IBP" + QString::number(channel) + " NO SENSOR";
        temporary1.alarmParam_IBP_NO_SENSOR = O;
    }
    else if (CS.flagMsg == IBP_FLAG_ART_CATH_DISCONNECT && CS.ART_CATH_DISCON_ALM_ACTIVATED)
    {
        O.alarmMsg = "IBP" + QString::number(channel) + " CATHETER DISCONNECT";
        O.alarmLevel = ALARM_LEVEL_1;
        temporary1.alarmParam_IBP_CATH_DISCON = O;
    }
    else
    {
        if (CS.flagMsg == IBP_FLAG_STATIC_PRESSURE)
        {
            O.alarmMsg = "IBP" + QString::number(channel) + " STATIC PRESSURE";
            temporary1.alarmParam_IBP_STATIC_PRESSURE = O;
        }












        //-----------------------------------------
        // the followings are MSGs
        O.alarmLevel = ALARM_LEVEL_4;
        //-----------------------------------------





        //****************************************FLAG Messages
        if (CS.flagMsg == IBP_FLAG_SEARCH)
        {
            O.alarmMsg = "IBP" + QString::number(channel) + " SEARCH";
            temporary1.alarmParam_IBP_SEARCH = O;
        }
        else if (CS.flagMsg == IBP_FLAG_OUT_OF_SCALE)
        {
            O.alarmMsg = "IBP" + QString::number(channel) + " ADJUST SCALE";
            temporary1.alarmParam_IBP_ADJUST_SCALE = O;
        }


        //****************************************ZERO Messages
        if (CS.zeroMsg == IBP_ZERO_OVER_RANGE)
        {
            O.alarmMsg = "IBP" + QString::number(channel) + " OVERRANGE FAILED ZERO";
            temporary1.alarmParam_IBP_OVERRANGE_FAILED_ZEROING = O;
        }
        else if (CS.zeroMsg == IBP_ZERO_UNSTABLE_PRESSURE)
        {
            O.alarmMsg = "IBP" + QString::number(channel) + " UNSTABLE PRESSURE UNABLE ZERO";
            temporary1.alarmParam_IBP_UNSTABLE_PRESSURE_UNABLE_ZERO = O;
        }
        // NOTE zero buton pressed but there is no sensor
        // IBP_ZERO_MSG needs a new definition.
//        else if (CS.zeroMsg == /*IBP_ZERO_UNSTABLE_PRESSURE*/)
//        {
//            O.alarmMsg = "IBP" + QString::number(channel) + "NO SENSOR UNABLE ZERO";
//            temporary1.alarmParam_IBP_NO_SENSOR_UNABLE_ZERO = O;
//        }

        //****************************************CALIB Messages
        if (CS.calibMsg == IBP_CALIB_OVER_RANGE)
        {
            O.alarmMsg = "IBP" + QString::number(channel) + " OVERRANGE FAILED CALIB";
            temporary1.alarmParam_IBP_OVERRANGE_UNABLE_CALIBRATE = O;
        }
        else if (CS.calibMsg == IBP_CALIB_UNSTABLE_PRESSURE)
        {
            O.alarmMsg = "IBP" + QString::number(channel) + " UNSTABLE PRESSURE UNABLE CALIB";
            temporary1.alarmParam_IBP_UNSTABLE_PRESSURE_UNABLE_CALIBRATE = O;
        }
        // NOTE calib buton pressed but there is no sensor
        // IBP_CALIB_MSG needs a new definition.
//        else if (CS.calibMsg == /*IBP_ZERO_UNSTABLE_PRESSURE*/)
//        {
//            O.alarmMsg = "IBP" + QString::number(channel) + "NO SENSOR UNABLE CALIB";
//            temporary1.alarmParam_IBP_NO_SENSOR_UNABLE_CALIBRATE = O;
//        }










    }

    IBPphysAlarms(CS, channel);






    FS.alarmParam_IBP_NO_SENSOR                             = temporary1.alarmParam_IBP_NO_SENSOR;
    FS.alarmParam_IBP_STATIC_PRESSURE                       = temporary1.alarmParam_IBP_STATIC_PRESSURE;
    FS.alarmParam_IBP_CATH_DISCON                           = temporary1.alarmParam_IBP_CATH_DISCON;
    FS.alarmParam_IBP_ADJUST_SCALE                          = temporary1.alarmParam_IBP_ADJUST_SCALE;
    FS.alarmParam_IBP_SEARCH                                = temporary1.alarmParam_IBP_SEARCH;
    //FS.alarmParam_IBP_NO_SENSOR_UNABLE_CALIBRATE            = temporary1.alarmParam_IBP_NO_SENSOR_UNABLE_CALIBRATE;
    FS.alarmParam_IBP_OVERRANGE_UNABLE_CALIBRATE            = temporary1.alarmParam_IBP_OVERRANGE_UNABLE_CALIBRATE;
    FS.alarmParam_IBP_UNSTABLE_PRESSURE_UNABLE_CALIBRATE    = temporary1.alarmParam_IBP_UNSTABLE_PRESSURE_UNABLE_CALIBRATE;
    //FS.alarmParam_IBP_NO_SENSOR_UNABLE_ZERO                 = temporary1.alarmParam_IBP_NO_SENSOR_UNABLE_ZERO;
    FS.alarmParam_IBP_OVERRANGE_FAILED_ZEROING              = temporary1.alarmParam_IBP_OVERRANGE_FAILED_ZEROING;
    FS.alarmParam_IBP_UNSTABLE_PRESSURE_UNABLE_ZERO         = temporary1.alarmParam_IBP_UNSTABLE_PRESSURE_UNABLE_ZERO;








    // send final situation (all fields here)...
    setIBPAlarmBoardChannel(channel, FS);
}

void Ibp::IBPphysAlarms(currentSituation CS, int channel)
{
    final_situation temporary;

    if (CS.flagMsg == IBP_FLAG_INIT)
    {
        switch (ibpMode(CS))
        {
        case ONLY_MEAN:
            // MEAN
            if (CS.IBP_ALARM_MEAN_ACTIVATED)
            {
                if (CS.IBP_MEAN > CS.IBP_MEAN_LIM_HIGH)
                    temporary.alarmParam_IBP_MEAN_HIGH  = handleHigher  (CS, channel, "MEAN");
                if (CS.IBP_MEAN < CS.IBP_MEAN_LIM_LOW)
                    temporary.alarmParam_IBP_MEAN_LOW   = handleLower   (CS, channel, "MEAN");
            }
            break;

        case SYS_DIA_MEAN:
            // SYS
            if (CS.IBP_ALARM_SYS_ACTIVATED)
            {
                if (CS.IBP_SYS < CS.IBP_SYS_LIM_LOW)
                    temporary.alarmParam_IBP_SYS_LOW    = handleLower   (CS, channel, "SYS");
                if (CS.IBP_SYS > CS.IBP_SYS_LIM_HIGH)
                    temporary.alarmParam_IBP_SYS_HIGH   = handleHigher  (CS, channel, "SYS");
            }

            // MEAN
            if (CS.IBP_ALARM_MEAN_ACTIVATED)
            {
                if (CS.IBP_MEAN > CS.IBP_MEAN_LIM_HIGH)
                    temporary.alarmParam_IBP_MEAN_HIGH  = handleHigher  (CS, channel, "MEAN");
                if (CS.IBP_MEAN < CS.IBP_MEAN_LIM_LOW)
                    temporary.alarmParam_IBP_MEAN_LOW   = handleLower   (CS, channel, "MEAN");
            }

            // DIA
            if (CS.IBP_ALARM_DIA_ACTIVATED)
            {
                if (CS.IBP_DIA > CS.IBP_DIA_LIM_HIGH)
                    temporary.alarmParam_IBP_DIA_HIGH   = handleHigher  (CS, channel, "DIA");
                if (CS.IBP_DIA < CS.IBP_DIA_LIM_LOW)
                    temporary.alarmParam_IBP_DIA_LOW    = handleLower   (CS, channel, "DIA");
            }
            break;
        case 0:
            break;
        }
    }




    FS.alarmParam_IBP_SYS_LOW   = temporary.alarmParam_IBP_SYS_LOW;
    FS.alarmParam_IBP_MEAN_HIGH = temporary.alarmParam_IBP_MEAN_HIGH;
    FS.alarmParam_IBP_SYS_HIGH  = temporary.alarmParam_IBP_SYS_HIGH;
    FS.alarmParam_IBP_MEAN_LOW  = temporary.alarmParam_IBP_MEAN_LOW;
    FS.alarmParam_IBP_DIA_HIGH  = temporary.alarmParam_IBP_DIA_HIGH;
    FS.alarmParam_IBP_DIA_LOW   = temporary.alarmParam_IBP_DIA_LOW;

}

moduleAlarm::output Ibp::handleLower (currentSituation CS, int channel, QString type)
{
    output p;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    p.alarmEndTime = formattedTime;
    p.physioAlarmSituation = ALARM_SITUATION_LOW;
    p.alarmMsg = "IBP" + QString::number(channel) + " " + type + " LOW";

    if (type == "MEAN")
    {
        p.alarmLevel            = CS.IBP_MEAN_ALARM_LEVEL;
        p.alarmParameterLimLow  = CS.IBP_MEAN_LIM_LOW;
        p.alarmParameterLimHigh = CS.IBP_MEAN_LIM_HIGH;
        p.alarmParameterValue   = CS.IBP_MEAN;
    }
    if (type == "DIA")
    {
        p.alarmLevel            = CS.IBP_DIA_ALARM_LEVEL;
        p.alarmParameterLimLow  = CS.IBP_DIA_LIM_LOW;
        p.alarmParameterLimHigh = CS.IBP_DIA_LIM_HIGH;
        p.alarmParameterValue   = CS.IBP_DIA;
    }
    if (type == "SYS")
    {
        p.alarmLevel            = CS.IBP_SYS_ALARM_LEVEL;
        p.alarmParameterLimLow  = CS.IBP_SYS_LIM_LOW;
        p.alarmParameterLimHigh = CS.IBP_SYS_LIM_HIGH;
        p.alarmParameterValue   = CS.IBP_SYS;
    }

    return p;
}

moduleAlarm::output Ibp::handleHigher(currentSituation CS, int channel, QString type)
{
    output p;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    p.alarmEndTime = formattedTime;
    p.physioAlarmSituation = ALARM_SITUATION_HIGH;
    p.alarmMsg = "IBP" + QString::number(channel) + " " + type + " HIGH";

    if (type == "MEAN")
    {
        p.alarmLevel            = CS.IBP_MEAN_ALARM_LEVEL;
        p.alarmParameterLimLow  = CS.IBP_MEAN_LIM_LOW;
        p.alarmParameterLimHigh = CS.IBP_MEAN_LIM_HIGH;
        p.alarmParameterValue   = CS.IBP_MEAN;
    }
    if (type == "DIA")
    {
        p.alarmLevel            = CS.IBP_DIA_ALARM_LEVEL;
        p.alarmParameterLimLow  = CS.IBP_DIA_LIM_LOW;
        p.alarmParameterLimHigh = CS.IBP_DIA_LIM_HIGH;
        p.alarmParameterValue   = CS.IBP_DIA;
    }
    if (type == "SYS")
    {
        p.alarmLevel            = CS.IBP_SYS_ALARM_LEVEL;
        p.alarmParameterLimLow  = CS.IBP_SYS_LIM_LOW;
        p.alarmParameterLimHigh = CS.IBP_SYS_LIM_HIGH;
        p.alarmParameterValue   = CS.IBP_SYS;
    }

    return p;
}

void Ibp::setIBPAlarmBoardChannel(int channel, final_situation O)
{
    switch (channel)
    {
    case 1:
        Q_EMIT sendIBPAlarmBoard (IBP1_TECH_NO_SENSOR, O.alarmParam_IBP_NO_SENSOR);
        Q_EMIT sendIBPAlarmBoard (IBP1_TECH_STATIC_PRESSURE, O.alarmParam_IBP_STATIC_PRESSURE);
        Q_EMIT sendIBPAlarmBoard (IBP1_PHYS_CATH_DISCON, O.alarmParam_IBP_CATH_DISCON);
        Q_EMIT sendIBPAlarmBoard (IBP1_PHYS_SYS_HIGH, O.alarmParam_IBP_SYS_HIGH);
        Q_EMIT sendIBPAlarmBoard (IBP1_PHYS_SYS_LOW, O.alarmParam_IBP_SYS_LOW);
        Q_EMIT sendIBPAlarmBoard (IBP1_PHYS_DIA_HIGH, O.alarmParam_IBP_DIA_HIGH);
        Q_EMIT sendIBPAlarmBoard (IBP1_PHYS_DIA_LOW, O.alarmParam_IBP_DIA_LOW);
        Q_EMIT sendIBPAlarmBoard (IBP1_PHYS_MEAN_HIGH, O.alarmParam_IBP_MEAN_HIGH);
        Q_EMIT sendIBPAlarmBoard (IBP1_PHYS_MEAN_LOW, O.alarmParam_IBP_MEAN_LOW);
        Q_EMIT sendIBPAlarmBoard (IBP1_TECH_ADJUST_SCALE, O.alarmParam_IBP_ADJUST_SCALE);
        Q_EMIT sendIBPAlarmBoard (IBP1_TECH_SEARCH, O.alarmParam_IBP_SEARCH);
        //Q_EMIT sendIBPAlarmBoard (IBP1_TECH_OVERRANGE_UNABLE_CALIBRATE, O.alarmParam_IBP_OVERRANGE_UNABLE_CALIBRATE);
        //Q_EMIT sendIBPAlarmBoard (IBP1_TECH_UNSTABLE_PRESSURE_UNABLE_CALIBRATE, O.alarmParam_IBP_UNSTABLE_PRESSURE_UNABLE_CALIBRATE);
        //Q_EMIT sendIBPAlarmBoard (IBP1_TECH_OVERRANGE_FAILED_ZEROING, O.alarmParam_IBP_OVERRANGE_FAILED_ZEROING);
        //Q_EMIT sendIBPAlarmBoard (IBP1_TECH_UNSTABLE_PRESSURE_UNABLE_ZERO, O.alarmParam_IBP_UNSTABLE_PRESSURE_UNABLE_ZERO);

        break;

    case 2:
        Q_EMIT sendIBPAlarmBoard (IBP2_TECH_NO_SENSOR, O.alarmParam_IBP_NO_SENSOR);
        Q_EMIT sendIBPAlarmBoard (IBP2_TECH_STATIC_PRESSURE, O.alarmParam_IBP_STATIC_PRESSURE);
        Q_EMIT sendIBPAlarmBoard (IBP2_PHYS_CATH_DISCON, O.alarmParam_IBP_CATH_DISCON);
        Q_EMIT sendIBPAlarmBoard (IBP2_PHYS_SYS_HIGH, O.alarmParam_IBP_SYS_HIGH);
        Q_EMIT sendIBPAlarmBoard (IBP2_PHYS_SYS_LOW, O.alarmParam_IBP_SYS_LOW);
        Q_EMIT sendIBPAlarmBoard (IBP2_PHYS_DIA_HIGH, O.alarmParam_IBP_DIA_HIGH);
        Q_EMIT sendIBPAlarmBoard (IBP2_PHYS_DIA_LOW, O.alarmParam_IBP_DIA_LOW);
        Q_EMIT sendIBPAlarmBoard (IBP2_PHYS_MEAN_HIGH, O.alarmParam_IBP_MEAN_HIGH);
        Q_EMIT sendIBPAlarmBoard (IBP2_PHYS_MEAN_LOW, O.alarmParam_IBP_MEAN_LOW);
        Q_EMIT sendIBPAlarmBoard (IBP2_TECH_ADJUST_SCALE, O.alarmParam_IBP_ADJUST_SCALE);
        Q_EMIT sendIBPAlarmBoard (IBP2_TECH_SEARCH, O.alarmParam_IBP_SEARCH);
        break;

    //case 3:       // should be repeated for IBP3
    //case 4:       // should be repeated for IBP4

    }
}

int Ibp::ibpMode(currentSituation CS)
{
    if ((CS.label == IBP_LABEL_ICP || CS.label == IBP_LABEL_RAP || CS.label == IBP_LABEL_LAP || CS.label == IBP_LABEL_CVP) && (CS.IBP_MEAN != IBP_BLANK_NUMBER && CS.IBP_MEAN != IBP_INVALID_NUMBER))
        return ONLY_MEAN;
    else if (
             !(CS.label == IBP_LABEL_ICP || CS.label == IBP_LABEL_RAP || CS.label == IBP_LABEL_LAP || CS.label == IBP_LABEL_CVP) &&
             (CS.IBP_DIA != IBP_BLANK_NUMBER && CS.IBP_DIA != IBP_INVALID_NUMBER) &&
             (CS.IBP_SYS != IBP_BLANK_NUMBER && CS.IBP_SYS != IBP_INVALID_NUMBER) &&
             (CS.IBP_MEAN != IBP_BLANK_NUMBER && CS.IBP_MEAN != IBP_INVALID_NUMBER)
             )
        return SYS_DIA_MEAN;
    else
        return 0;
}


