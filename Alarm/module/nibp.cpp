#include "nibp.h"

Nibp::Nibp(QObject *parent) : QObject(parent)
{
    connect(timer, &QTimer::timeout, this, &Nibp::timedPhysAlarms);
}

void Nibp::getNibpResult(RepNibpResult value)
{
    CS.NIBP_DIA = value.dia ();
    CS.NIBP_MAP = value.map ();
    CS.NIBP_SYS = value.sys ();
    CS.NIBP_PULSE_RATE = value.pulseRate ();
    CS.NIBP_ERRORMESSAGE = value.msgError ();

//TODO: this should be better...initial data should be received from DB
    if (CS.NIBP_SYS_ALARM_LEVEL != -1 && CS.NIBP_UNIT != -1)   // module settings & alarm settings are set.
    {
        Nibp::techAlarms();
        if (!(CS.NIBP_DIA == 0 && CS.NIBP_SYS == 0 && CS.NIBP_MAP == 0)) // no action for (0, 0, 0); first time, etc...
        {
            timer->stop ();
            counter = validitySeconds;
            timer->start (1000);
        }
    }
}

void Nibp::getNibpSetting(RepNibpSetting value)
{
        CS.NIBP_UNIT = value.unit();
        NIBP_STATE = value.state ();

        if (NIBP_STATE == NIBP_STATE_START)
        {
            timer->stop (); // no more validity when it starts over.
        }

        int oldValidity = validitySeconds;
        switch (value.timeout ())
        {
        case 0:
            validitySeconds = 5 * 60;
            break;
        case 1:
            validitySeconds = 10 * 60;
            break;
        case 2:
            validitySeconds = 15 * 60;
            break;
        case 3:
            validitySeconds = 30 * 60;
            break;
        case 4:
            validitySeconds = 45 * 60;
            break;
        case 5:
            validitySeconds = 60 * 60;
            break;
        default:
            validitySeconds = 5 * 60;
            break;
        }
        if (timer->isActive())
        {
            int elapsed = oldValidity - counter;
            counter = validitySeconds - elapsed;
            if (counter <= 0)
            {
                counter = 0;
                timer->stop();
            }
        }
}

void Nibp::getNibpAlarmSettingData(RepAlarmNibpSetting value)
{
    NIBPSysAlarmActivated = value.enable ().value (ALARM_NIBP_ITEM_SETTING_S);
    NIBPDiaAlarmActivated = value.enable ().value (ALARM_NIBP_ITEM_SETTING_D);
    NIBPMapAlarmActivated = value.enable ().value (ALARM_NIBP_ITEM_SETTING_M);


    CS.NIBP_DIA_LIMIT_HIGH  = value.nibpDIAHigh ();
    CS.NIBP_DIA_LIMIT_LOW   = value.nibpDIALow ();
    CS.NIBP_MAP_LIMIT_LOW   = value.nibpMAPLow ();
    CS.NIBP_MAP_LIMIT_HIGH  = value.nibpMAPHigh ();
    CS.NIBP_SYS_LIMIT_LOW   = value.nibpSYSLow ();
    CS.NIBP_SYS_LIMIT_HIGH  = value.nibpSYSHigh ();

    CS.NIBP_DIA_ALARM_LEVEL = value.level ().value (ALARM_NIBP_ITEM_SETTING_D);
    CS.NIBP_SYS_ALARM_LEVEL = value.level ().value (ALARM_NIBP_ITEM_SETTING_S);
    CS.NIBP_MAP_ALARM_LEVEL = value.level ().value (ALARM_NIBP_ITEM_SETTING_M);

}

void Nibp::techAlarms()
{
    nibpTechAlarms(CS.NIBP_ERRORMESSAGE);
}

void Nibp::physAlarms()
{
    output O;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    O.alarmEndTime = formattedTime;
    nibpCheckSYS(O);
    nibpCheckDIA(O);
    nibpCheckMAP(O);
}

void Nibp::nibpTechAlarms(int ErrorMessage)
{
    final_situation temporary1;
    if (CS.NIBP_ERRORMESSAGE != NIBP_ERROR_MESSAGE_N0_ERROR)
    {
        output O;
        O.alarmLevel = ALARM_LEVEL_2;
        QDateTime date = QDateTime::currentDateTime ();
        QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
        O.alarmEndTime = formattedTime;

        switch (ErrorMessage)
        {
        case NIBP_ERROR_MESSAGE_SELFTEST_FAILED:
            O.alarmMsg = "NIBP SELF TEST FAILED";
            temporary1.alarmParam_NIBP_SELFTEST_FAILED = O;
            break;

        case NIBP_ERROR_MESSAGE_LOOSE_CUFF:
            O.alarmMsg = "NIBP LOOSE CUFF";
            temporary1.alarmParam_NIBP_LOOSE_CUFF = O;
            break;

        case NIBP_ERROR_MESSAGE_MODE_ERROR:
            O.alarmMsg = "NIBP MODE ERROR";
            temporary1.alarmParam_NIBP_MODE_ERROR = O;
            break;

        case NIBP_ERROR_MESSAGE_AIR_LEAK:
            O.alarmMsg = "NIBP AIR LEAK";
            temporary1.alarmParam_NIBP_AIR_LEAK = O;
            break;

        case NIBP_ERROR_MESSAGE_AIR_PRESSURE_ERROR:
            O.alarmMsg = "NIBP AIR PRESSURE ERROR";
            temporary1.alarmParam_NIBP_AIR_PRESSURE_ERROR = O;
            break;

        case NIBP_ERROR_MESSAGE_WEAK_SIGNAL:
            O.alarmMsg = "NIBP SIGNAL WEAK";
            temporary1.alarmParam_NIBP_WEAK_SIGNAL = O;
            break;

        case NIBP_ERROR_MESSAGE_RANGE_EXCEEDED:
            O.alarmMsg = "NIBP RANGE EXCEED";
            temporary1.alarmParam_NIBP_RANGE_EXCEEDED = O;
            break;

        case NIBP_ERROR_MESSAGE_EXCESSIVE_MOTION:
            O.alarmMsg = "NIBP EXCESSIVE MOTION";
            temporary1.alarmParam_NIBP_EXCESSIVE_MOTION = O;
            break;

        case NIBP_ERROR_MESSAGE_OVERPRESSURE:
            O.alarmMsg = "NIBP OVER PRESSURE";
            temporary1.alarmParam_NIBP_OVERPRESSURE = O;
            break;

        case NIBP_ERROR_MESSAGE_PNEUMATIC_LEAK:
            O.alarmMsg = "NIBP PNEUMATIC LEAK";
            temporary1.alarmParam_NIBP_PNEUMATIC_LEAK = O;
            break;

        case NIBP_ERROR_MESSAGE_TIMEOUT:
            O.alarmMsg = "NIBP TIMEOUT";
            temporary1.alarmParam_NIBP_TIMEOUT = O;
            break;

        case NIBP_ERROR_MESSAGE_SYSTEM_FAILURE:
            O.alarmMsg = "NIBP SYSTEM FAILURE";
            temporary1.alarmParam_NIBP_SYSTEM_FAILURE = O;
            break;

        case NIBP_ERROR_MESSAGE_USER_STOP:
            O.alarmMsg = "NIBP USER STOP";
            O.alarmLevel = ALARM_LEVEL_4;
            temporary1.alarmParam_NIBP_USER_STOP = O;
            break;

            // TODO:
            // low batt
            // signal saturated
        }

    }



    FS.alarmParam_NIBP_SELFTEST_FAILED     = temporary1.alarmParam_NIBP_SELFTEST_FAILED;    Q_EMIT sendNIBPAlarmBoard(NIBP_TECH_SELFTEST_FAILED,     FS.alarmParam_NIBP_SELFTEST_FAILED);
    FS.alarmParam_NIBP_LOOSE_CUFF          = temporary1.alarmParam_NIBP_LOOSE_CUFF;         Q_EMIT sendNIBPAlarmBoard(NIBP_TECH_LOOSE_CUFF,          FS.alarmParam_NIBP_LOOSE_CUFF);
    FS.alarmParam_NIBP_MODE_ERROR          = temporary1.alarmParam_NIBP_MODE_ERROR;         Q_EMIT sendNIBPAlarmBoard(NIBP_TECH_MODE_ERROR,          FS.alarmParam_NIBP_MODE_ERROR);
    FS.alarmParam_NIBP_AIR_LEAK            = temporary1.alarmParam_NIBP_AIR_LEAK;           Q_EMIT sendNIBPAlarmBoard(NIBP_TECH_AIR_LEAK,            FS.alarmParam_NIBP_AIR_LEAK);
    FS.alarmParam_NIBP_AIR_PRESSURE_ERROR  = temporary1.alarmParam_NIBP_AIR_PRESSURE_ERROR; Q_EMIT sendNIBPAlarmBoard(NIBP_TECH_AIR_PRESSURE_ERROR,  FS.alarmParam_NIBP_AIR_PRESSURE_ERROR);
    FS.alarmParam_NIBP_WEAK_SIGNAL         = temporary1.alarmParam_NIBP_WEAK_SIGNAL;        Q_EMIT sendNIBPAlarmBoard(NIBP_TECH_WEAK_SIGNAL,         FS.alarmParam_NIBP_WEAK_SIGNAL);
    FS.alarmParam_NIBP_RANGE_EXCEEDED      = temporary1.alarmParam_NIBP_RANGE_EXCEEDED;     Q_EMIT sendNIBPAlarmBoard(NIBP_TECH_RANGE_EXCEEDED,      FS.alarmParam_NIBP_RANGE_EXCEEDED);
    FS.alarmParam_NIBP_EXCESSIVE_MOTION    = temporary1.alarmParam_NIBP_EXCESSIVE_MOTION;   Q_EMIT sendNIBPAlarmBoard(NIBP_TECH_EXCESSIVE_MOTION,    FS.alarmParam_NIBP_EXCESSIVE_MOTION);
    FS.alarmParam_NIBP_OVERPRESSURE        = temporary1.alarmParam_NIBP_OVERPRESSURE;       Q_EMIT sendNIBPAlarmBoard(NIBP_TECH_OVERPRESSURE,        FS.alarmParam_NIBP_OVERPRESSURE);
    FS.alarmParam_NIBP_PNEUMATIC_LEAK      = temporary1.alarmParam_NIBP_PNEUMATIC_LEAK;     Q_EMIT sendNIBPAlarmBoard(NIBP_TECH_PNEUMATIC_LEAK,      FS.alarmParam_NIBP_PNEUMATIC_LEAK);
    FS.alarmParam_NIBP_TIMEOUT             = temporary1.alarmParam_NIBP_TIMEOUT;            Q_EMIT sendNIBPAlarmBoard(NIBP_TECH_TIMEOUT,             FS.alarmParam_NIBP_TIMEOUT);
    FS.alarmParam_NIBP_SYSTEM_FAILURE      = temporary1.alarmParam_NIBP_SYSTEM_FAILURE;     Q_EMIT sendNIBPAlarmBoard(NIBP_TECH_SYSTEM_FAILURE,      FS.alarmParam_NIBP_SYSTEM_FAILURE);
    FS.alarmParam_NIBP_USER_STOP           = temporary1.alarmParam_NIBP_USER_STOP;          Q_EMIT sendNIBPAlarmBoard(NIBP_TECH_USER_STOP,           FS.alarmParam_NIBP_USER_STOP);

}

void Nibp::nibpCheckDIA(output P)
{
    final_situation temporary2;
    if (CS.NIBP_ERRORMESSAGE == NIBP_ERROR_MESSAGE_N0_ERROR && NIBPDiaAlarmActivated)
    {
        P.alarmParameterLimHigh = CS.NIBP_DIA_LIMIT_HIGH;
        P.alarmParameterLimLow = CS.NIBP_DIA_LIMIT_LOW;
        P.alarmParameterValue = CS.NIBP_DIA;

        if (CS.NIBP_DIA > CS.NIBP_DIA_LIMIT_HIGH)
        {
            P.alarmLevel = CS.NIBP_DIA_ALARM_LEVEL;
            P.alarmMsg = "NIBP DIA HIGH";
            P.physioAlarmSituation = ALARM_SITUATION_HIGH;
            temporary2.alarmParam_NIBP_DIA_HIGH = P;
        }


        if (CS.NIBP_DIA < CS.NIBP_DIA_LIMIT_LOW)
        {
            P.alarmLevel = CS.NIBP_DIA_ALARM_LEVEL;
            P.alarmMsg = "NIBP DIA LOW";
            P.physioAlarmSituation = ALARM_SITUATION_LOW;
            temporary2.alarmParam_NIBP_DIA_LOW = P;
        }
    }
    FS.alarmParam_NIBP_DIA_HIGH     = temporary2.alarmParam_NIBP_DIA_HIGH;   Q_EMIT sendNIBPAlarmBoard(NIBP_PHYS_DIA_HIGH,     FS.alarmParam_NIBP_DIA_HIGH);
    FS.alarmParam_NIBP_DIA_LOW      = temporary2.alarmParam_NIBP_DIA_LOW;    Q_EMIT sendNIBPAlarmBoard(NIBP_PHYS_DIA_LOW,     FS.alarmParam_NIBP_DIA_LOW);
}

void Nibp::nibpCheckSYS(output P)
{
    final_situation temporary3;
    if (CS.NIBP_ERRORMESSAGE == NIBP_ERROR_MESSAGE_N0_ERROR && NIBPSysAlarmActivated)
    {
        P.alarmParameterLimHigh = CS.NIBP_SYS_LIMIT_HIGH;
        P.alarmParameterLimLow = CS .NIBP_SYS_LIMIT_LOW;
        P.alarmParameterValue = CS .NIBP_SYS;

        if (CS .NIBP_SYS > CS .NIBP_SYS_LIMIT_HIGH)
        {
            P.alarmLevel = CS.NIBP_SYS_ALARM_LEVEL;
            P.alarmMsg = "NIBP SYS HIGH";
            P.physioAlarmSituation = ALARM_SITUATION_HIGH;
            temporary3.alarmParam_NIBP_SYS_HIGH = P;
        }


        if (CS .NIBP_SYS < CS .NIBP_SYS_LIMIT_LOW)
        {
            P.alarmLevel = CS.NIBP_SYS_ALARM_LEVEL;
            P.alarmMsg = "NIBP SYS LOW";
            P.physioAlarmSituation = ALARM_SITUATION_LOW;
            temporary3.alarmParam_NIBP_SYS_LOW = P;
        }
    }
    FS.alarmParam_NIBP_SYS_HIGH     = temporary3.alarmParam_NIBP_SYS_HIGH;   Q_EMIT sendNIBPAlarmBoard(NIBP_PHYS_SYS_HIGH,     FS.alarmParam_NIBP_SYS_HIGH);
    FS.alarmParam_NIBP_SYS_LOW      = temporary3.alarmParam_NIBP_SYS_LOW;    Q_EMIT sendNIBPAlarmBoard(NIBP_PHYS_SYS_LOW,     FS.alarmParam_NIBP_SYS_LOW);

}

void Nibp::nibpCheckMAP(output P)
{
    final_situation temporary4;
    if (CS.NIBP_ERRORMESSAGE == NIBP_ERROR_MESSAGE_N0_ERROR && NIBPMapAlarmActivated)
    {
        P.alarmParameterLimHigh = CS .NIBP_MAP_LIMIT_HIGH;
        P.alarmParameterLimLow = CS .NIBP_MAP_LIMIT_LOW;
        P.alarmParameterValue = CS .NIBP_MAP;

        if (CS .NIBP_MAP > CS .NIBP_MAP_LIMIT_HIGH)
        {
            P.alarmLevel = CS.NIBP_MAP_ALARM_LEVEL;
            P.alarmMsg = "NIBP MAP HIGH";
            P.physioAlarmSituation = ALARM_SITUATION_HIGH;
            temporary4.alarmParam_NIBP_MAP_HIGH = P;
        }


        if (CS .NIBP_MAP < CS.NIBP_MAP_LIMIT_LOW)
        {
            P.alarmLevel = CS.NIBP_MAP_ALARM_LEVEL;
            P.alarmMsg = "NIBP MAP LOW";
            P.physioAlarmSituation = ALARM_SITUATION_LOW;
            temporary4.alarmParam_NIBP_MAP_LOW = P;
        }
    }
    FS.alarmParam_NIBP_MAP_HIGH     = temporary4.alarmParam_NIBP_MAP_HIGH;   Q_EMIT sendNIBPAlarmBoard(NIBP_PHYS_MAP_HIGH,     FS.alarmParam_NIBP_MAP_HIGH);
    FS.alarmParam_NIBP_MAP_LOW      = temporary4.alarmParam_NIBP_MAP_LOW;    Q_EMIT sendNIBPAlarmBoard(NIBP_PHYS_MAP_LOW,     FS.alarmParam_NIBP_MAP_LOW);

}

void Nibp::timedPhysAlarms()
{
    Nibp::physAlarms();
    counter--;
    if (counter == 0) // end of the validity period
    {
        timer->stop ();
    }
}




