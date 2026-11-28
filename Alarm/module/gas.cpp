#include "gas.h"

Gas::Gas(QObject *parent) : QObject(parent)
{
    QObject::connect(apneaDelayTimer, &QTimer::timeout, this, &Gas::delayedOnsetApnea);
    apneaDelayTimer->setSingleShot (true);

}

void Gas::getGasData(RepGasParamResult value)
{
    CS.AWRR = value.respiratoryrate ();
    CS.EtCO2= value.expvals_co2 (); // TODO ??
    CS.FiCO2= value.inspvals_co2 (); // TODO ??
    CS.co2MomVal = value.momVals_co2 ();
    CS.gasApnea =  static_cast<bool> (value.status() & APNEA);

    CS.sensorErrorReg = value.sensorerrorregister ();
    CS.AdapterStatus = value.adapterstatusregister ();
    CS.DataValidReg = value.datavalidregister ();

    //CS.WorkMode = value.sensormoderegister ();     // NOTE: not useful here. it comes here repeatedly. better use the RepGasSetting.sensormoderegister from UI.

    CS.serviceStatusReg = value.servicestatusregister ();


    CS.noSensorFlag = !value.isConnected();
    if (value.isConnected())
        CS.firstTime = false;


    Gas::techAlarms();
    Gas::physAlarms ();

}

void Gas::getGasSettingData(RepGasSetting value)
{
    CS.WorkMode = value.workMode ();
    if (value.isModuleActive ()) {CS.respModuleActive = false; clearRespAlarms ();}
    else {CS.respModuleActive = true; clearGasAlarms ();}
}

void Gas::getGasAlarmSettingData(RepAlarmGasSetting value)
{
    EtCO2AlarmActivated= value.enable ().value (ALARM_GAS_ITEM_SETTING_EtCO2);
    FiCO2AlarmActivated= value.enable ().value (ALARM_GAS_ITEM_SETTING_FiCO2);
    AWRRAlarmActivated= value.enable ().value (ALARM_GAS_ITEM_SETTING_AWRR);
    ApneaGasAlarmActivated= value.enable ().value (ALARM_GAS_ITEM_SETTING_APNEA);


    apneaDelay = value.apneaDelay (); // for what?? is needed??
    CS.APNEA_ALARM_LEVEL = value.level ().value (ALARM_GAS_ITEM_SETTING_APNEA);
    CS.AWRR_LEVEL        = value.level ().value (ALARM_GAS_ITEM_SETTING_AWRR);
    CS.EtCO2_LEVEL       = value.level ().value (ALARM_GAS_ITEM_SETTING_EtCO2);
    CS.FiCO2_LEVEL       = value.level ().value (ALARM_GAS_ITEM_SETTING_FiCO2);

    CS.AWRR_LIM_HIGH = value.awRRHigh ();
    CS.AWRR_LIM_LOW  = value.awRRLow ();

    CS.EtCO2_LIM_HIGH = value.etCo2High ();
    CS.EtCO2_LIM_LOW  = value.etCo2Low ();

    CS.FiCO2_LIM_HIGH = value.fiCo2High ();

    if (!CS.respModuleActive)
        physAlarms();
    else
        clearGasAlarms();
}

void Gas::RespFlag(RepRespFlag value)
{
    CS.RESP_CHECKLEAD = value.checkLead ();
    Gas::techAlarms();
}

void Gas::getResp(RepRespParamResult value)
{
    CS.RESP_RATE = value.respRate ();
    //    qInfo() << "resp rate: " << CS.RESP_RATE ;

    if (value.apnea () == 0)
    {
        CS.RESP_APNEA = false;
        apneaTimerRunning = false; // ready for starting the timer
        apneaDelayTimer->stop ();
    }
    else if (!apneaTimerRunning)
    {
        apneaTimerRunning = true; // prevents frequent executions.

        switch (apneaDelay)
        {
        case RESP_APNEA_DELAY_10:
            apneaDelayTimer->start (10000);
            break;

        case RESP_APNEA_DELAY_20:
            apneaDelayTimer->start (20000);
            break;

        case RESP_APNEA_DELAY_30:
            apneaDelayTimer->start (30000);
            break;

        case RESP_APNEA_DELAY_40:
            apneaDelayTimer->start (40000);
            break;

        default:
            break;
        }
    }

    Gas::physAlarms ();
}

void Gas::getRespSetting(RepRespSetting value)
{
    if (value.isModuleActive ()) {CS.respModuleActive = true; clearGasAlarms ();}
    else {CS.respModuleActive = false; clearRespAlarms ();}}

void Gas::getAlarmRespSetting(RepAlarmRespSetting value)
{
    RESPRateAlarmActivated = value.enable ().value (ALARM_RESP_ITEM_SETTING_RATE);
    RESPApneaAlarmActivated= value.enable ().value (ALARM_RESP_ITEM_SETTING_APNEA);




    CS.APNEA_ALARM_LEVEL = value.level ().value (ALARM_RESP_ITEM_SETTING_APNEA);
    CS.RESP_ALARM_LEVEL  = value.level ().value (ALARM_RESP_ITEM_SETTING_RATE);

    CS.RESP_RATE_LIM_HIGH = value.respHigh ();
    CS.RESP_RATE_LIM_LOW = value.respLow ();

    apneaDelay = value.apneaDelay ();

    if (CS.respModuleActive)
        physAlarms();
    else
        clearRespAlarms();
}

void Gas::techAlarms()
{
    final_situation temporary;

    output O;
    O.alarmLevel = ALARM_LEVEL_2;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    O.alarmEndTime = formattedTime;

    if (CS.respModuleActive)
    {
        if (CS.RESP_CHECKLEAD)
        {
            O.alarmMsg = "RESP CHECK LEADS";
            temporary.alarmParam_RESP_CHECK_LEADS = O;
        }
        Q_EMIT sendRESPAlarmBoard (RESP_TECH_CHECK_LEADS,           temporary.alarmParam_RESP_CHECK_LEADS);
    }
    else
    {
        if (CS.noSensorFlag && !CS.firstTime)
        {
            O.alarmMsg = "CO2 NO SENSOR";
            temporary.alarmParam_GAS_CO2_NO_SENSOR = O;
        }
        else
        {
            // Zero in progress (serviceStatusReg)
            if (((CS.serviceStatusReg & ZERO_IN_PROGRESS) != 0) && ((CS.serviceStatusReg & ZERO_CAL_DISABLED) == 0))
            {
                O.alarmMsg = "CO2 ZERO IN PROGRESS";
                temporary.alarmParam_GAS_ZERO_IN_PROGRESS= O;
            }

            // sensor error register:
            if ((CS.sensorErrorReg & SOFTWARE_ERROR) == SOFTWARE_ERROR)
            {
                O.alarmMsg = "CO2 SYSTEM FAULT #1";
                temporary.alarmParam_GAS_SYSTEM_FAULT1= O;
            }
            else if ((CS.sensorErrorReg & HARDWARE_ERROR) == HARDWARE_ERROR)
            {
                O.alarmMsg = "CO2 SYSTEM FAULT #2";
                temporary.alarmParam_GAS_SYSTEM_FAULT2= O;
            }
            else if ((CS.sensorErrorReg & MOTOR_SPEED_OUT) == MOTOR_SPEED_OUT)
            {
                O.alarmMsg = "CO2 SYSTEM FAULT #3";
                temporary.alarmParam_GAS_SYSTEM_FAULT3= O;
            }
            else if ((CS.sensorErrorReg & FACTORY_CAL_LOST) == FACTORY_CAL_LOST)
            {
                O.alarmMsg = "CO2 SYSTEM FAULT #4";
                temporary.alarmParam_GAS_SYSTEM_FAULT4= O;
            }

            // adapter status register
            else if ((CS.AdapterStatus & NO_ADAPTER) == NO_ADAPTER)
            {
                O.alarmMsg = "CO2 NO ADAPTER";
                temporary.alarmParam_GAS_CO2_NO_ADAPTER= O;
            }
            else if ((CS.AdapterStatus & REPLACE_ADAPTER) == REPLACE_ADAPTER)
            {
                O.alarmMsg = "CO2 REPLACE ADAPTER";
                temporary.alarmParam_GAS_CO2_REPLACE_ADAPTER= O;
            }

            // data valid register
            else if ((CS.DataValidReg & AMBI_PRESS_INVLD) == AMBI_PRESS_INVLD)
            {
                O.alarmMsg = "CO2 INVALID AMBI. PRESS.";
                temporary.alarmParam_GAS_INVALID_AMBI_PRESS= O;
            }
            else if ((CS.DataValidReg & INT_TEMP_INVLD) == INT_TEMP_INVLD)
            {
                O.alarmMsg = "CO2 INVALID INT. TEMP.";
                temporary.alarmParam_GAS_INVALID_INTERNAL_TEMP= O;
            }
            else if ((CS.DataValidReg & ZERO_REF_CAL_REQ) == ZERO_REF_CAL_REQ)
            {
                O.alarmMsg = "CO2 ZERO REF. CAL. REQUIRED";
                temporary.alarmParam_GAS_ZERO_REF_CALIB_REQ= O;
            }
            if ((CS.DataValidReg & CO2_INVALID) == CO2_INVALID)
            {
                O.alarmMsg = "CO2 INVALID";
                temporary.alarmParam_GAS_CO2_INVALID= O;
            }

            // sensor mode register/work mode.   using enum from UI
            if (CS.WorkMode== EnumGAS::Sleep)
            {
                O.alarmMsg = "CO2 STANDBY";
                temporary.alarmParam_GAS_CO2_STANDBY= O;
            }
        }


        Q_EMIT sendGasAlarmBoard (GAS_TECH_CO2_NO_SENSOR,           temporary.alarmParam_GAS_CO2_NO_SENSOR);
        Q_EMIT sendGasAlarmBoard (GAS_TECH_SYSTEM_FAULT1,           temporary.alarmParam_GAS_SYSTEM_FAULT1);
        Q_EMIT sendGasAlarmBoard (GAS_TECH_SYSTEM_FAULT2,           temporary.alarmParam_GAS_SYSTEM_FAULT2);
        Q_EMIT sendGasAlarmBoard (GAS_TECH_SYSTEM_FAULT3,           temporary.alarmParam_GAS_SYSTEM_FAULT3);
        Q_EMIT sendGasAlarmBoard (GAS_TECH_SYSTEM_FAULT4,           temporary.alarmParam_GAS_SYSTEM_FAULT4);
        Q_EMIT sendGasAlarmBoard (GAS_TECH_CO2_INVALID,             temporary.alarmParam_GAS_CO2_INVALID);
        Q_EMIT sendGasAlarmBoard (GAS_TECH_REPLACE_ADAPTER,         temporary.alarmParam_GAS_CO2_REPLACE_ADAPTER);
        Q_EMIT sendGasAlarmBoard (GAS_TECH_INVALID_AMBI_PRESSURE,   temporary.alarmParam_GAS_INVALID_AMBI_PRESS);
        Q_EMIT sendGasAlarmBoard (GAS_TECH_INVALID_INTERNAL_TEMP,   temporary.alarmParam_GAS_INVALID_INTERNAL_TEMP);
        Q_EMIT sendGasAlarmBoard (GAS_TECH_ZERO_REF_CALIB_REQ,      temporary.alarmParam_GAS_ZERO_REF_CALIB_REQ);
        Q_EMIT sendGasAlarmBoard (GAS_TECH_CO2_NO_ADAPTER,          temporary.alarmParam_GAS_CO2_NO_ADAPTER);
        Q_EMIT sendGasAlarmBoard (GAS_TECH_CO2_STANDBY,             temporary.alarmParam_GAS_CO2_STANDBY);
        Q_EMIT sendGasAlarmBoard (GAS_TECH_ZERO_IN_PROGRESS,        temporary.alarmParam_GAS_ZERO_IN_PROGRESS);
    }
}

void Gas::physAlarms()
{
    final_situation temporary2;
    output O;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    O.alarmEndTime = formattedTime;

    // resp
    if (CS.respModuleActive)
    {
        O.alarmParameterValue = CS.RESP_RATE;
        O.alarmParameterLimHigh = CS.RESP_RATE_LIM_HIGH;
        O.alarmParameterLimLow = CS.RESP_RATE_LIM_LOW;
        if (CS.RESP_APNEA && RESPApneaAlarmActivated)
        {
            O.alarmLevel = CS.APNEA_ALARM_LEVEL;
            O.alarmMsg = "RESP APNEA";
            temporary2.alarmParam_RESP_APNEA = O;
        }
        else if (!CS.RESP_CHECKLEAD && RESPRateAlarmActivated)
        {
            if (CS.RESP_RATE > CS.RESP_RATE_LIM_HIGH && CS.RESP_RATE != INVALID_RESP_RATE)
            {
                O.alarmLevel = CS.RESP_ALARM_LEVEL;
                O.physioAlarmSituation = ALARM_SITUATION_HIGH;
                O.alarmMsg = "RESP RATE HIGH";
                temporary2.alarmParam_RESP_RATE_HIGH = O;
            }

            if (CS.RESP_RATE < CS.RESP_RATE_LIM_LOW && CS.RESP_RATE != INVALID_RESP_RATE)
            {
                O.alarmLevel = CS.RESP_ALARM_LEVEL;
                O.physioAlarmSituation = ALARM_SITUATION_LOW;
                O.alarmMsg = "RESP RATE LOW";
                temporary2.alarmParam_RESP_RATE_LOW = O;
            }
        }

        Q_EMIT sendRESPAlarmBoard (RESP_PHYS_RATE_HIGH, temporary2.alarmParam_RESP_RATE_HIGH);
        Q_EMIT sendRESPAlarmBoard (RESP_PHYS_RATE_LOW,  temporary2.alarmParam_RESP_RATE_LOW);
        Q_EMIT sendRESPAlarmBoard (RESP_PHYS_APNEA,     temporary2.alarmParam_RESP_APNEA);


    }

    // gas
    else
    {
        if (CS.WorkMode == EnumGAS::Measurement && !CS.noSensorFlag)
        {
            if (CS.gasApnea && ApneaGasAlarmActivated)
            {
                O.alarmLevel = ALARM_LEVEL_1;
                O.alarmMsg = "CO2 APNEA";
                temporary2.alarmParam_GAS_CO2_APNEA = O;
            }

            else
            {
                if (EtCO2AlarmActivated && CS.co2MomVal != INVALID_CO2_MOM_VAL)
                {
                    O.alarmLevel = CS.EtCO2_LEVEL;
                    O.alarmParameterValue = CS.EtCO2;
                    O.alarmParameterLimHigh = CS.EtCO2_LIM_HIGH;
                    O.alarmParameterLimLow = CS.EtCO2_LIM_LOW;
                    if (CS.EtCO2 > CS.EtCO2_LIM_HIGH)
                    {
                        O.alarmMsg = "EtCO2 HIGH";
                        O.physioAlarmSituation = ALARM_SITUATION_HIGH;
                        temporary2.alarmParam_GAS_EtCO2_HIGH = O;
                    }
                    if (CS.EtCO2 < CS.EtCO2_LIM_LOW)
                    {
                        O.alarmMsg = "EtCO2 LOW";
                        O.physioAlarmSituation = ALARM_SITUATION_LOW;
                        temporary2.alarmParam_GAS_EtCO2_LOW = O;
                    }
                }

                if (FiCO2AlarmActivated && CS.co2MomVal != INVALID_CO2_MOM_VAL)
                {
                    O.alarmLevel = CS.FiCO2_LEVEL;
                    O.alarmParameterValue = CS.FiCO2;
                    O.alarmParameterLimHigh = CS.FiCO2_LIM_HIGH;
                    if (CS.FiCO2 > CS.FiCO2_LIM_HIGH)
                    {
                        O.alarmMsg = "FiCO2 HIGH";
                        O.physioAlarmSituation = ALARM_SITUATION_HIGH;
                        temporary2.alarmParam_GAS_FiCO2_HIGH = O;
                    }
                }

                if (AWRRAlarmActivated && CS.AWRR != INVALID_RR_MOM_VAL)
                {
                    O.alarmLevel = CS.AWRR_LEVEL;
                    O.alarmParameterValue = CS.AWRR;
                    O.alarmParameterLimHigh = CS.AWRR_LIM_HIGH;
                    O.alarmParameterLimLow = CS.AWRR_LIM_LOW;
                    if (CS.AWRR > CS.AWRR_LIM_HIGH)
                    {
                        O.alarmMsg = "AWRR HIGH";
                        O.physioAlarmSituation = ALARM_SITUATION_HIGH;
                        temporary2.alarmParam_GAS_AWRR_HIGH = O;
                    }
                    if (CS.AWRR < CS.AWRR_LIM_LOW)
                    {
                        O.alarmMsg = "AWRR LOW";
                        O.physioAlarmSituation = ALARM_SITUATION_LOW;
                        temporary2.alarmParam_GAS_AWRR_LOW = O;
                    }
                }
            }
        }

        Q_EMIT sendGasAlarmBoard (GAS_PHYS_AWRR_HIGH,   temporary2.alarmParam_GAS_AWRR_HIGH);
        Q_EMIT sendGasAlarmBoard (GAS_PHYS_AWRR_LOW,    temporary2.alarmParam_GAS_AWRR_LOW);
        Q_EMIT sendGasAlarmBoard (GAS_PHYS_EtCO2_HIGH,  temporary2.alarmParam_GAS_EtCO2_HIGH);
        Q_EMIT sendGasAlarmBoard (GAS_PHYS_EtCO2_LOW,   temporary2.alarmParam_GAS_EtCO2_LOW);
        Q_EMIT sendGasAlarmBoard (GAS_PHYS_FiCO2_HIGH,  temporary2.alarmParam_GAS_FiCO2_HIGH);
        Q_EMIT sendGasAlarmBoard (GAS_PHYS_CO2_APNEA,   temporary2.alarmParam_GAS_CO2_APNEA);
    }
}

void Gas::delayedOnsetApnea()
{
    CS.RESP_APNEA = true;
    apneaTimerRunning = false; // ready for the next execution.
    Gas::physAlarms ();
}

void Gas::clearRespAlarms()
{
    Q_EMIT sendRESPAlarmBoard (RESP_PHYS_RATE_HIGH, nullOutput);
    Q_EMIT sendRESPAlarmBoard (RESP_PHYS_RATE_LOW,  nullOutput);
    Q_EMIT sendRESPAlarmBoard (RESP_PHYS_APNEA,     nullOutput);

    Q_EMIT sendRESPAlarmBoard (RESP_TECH_CHECK_LEADS,           nullOutput);

}

void Gas::clearGasAlarms()
{
    Q_EMIT sendGasAlarmBoard (GAS_PHYS_AWRR_HIGH,   nullOutput);
    Q_EMIT sendGasAlarmBoard (GAS_PHYS_AWRR_LOW,    nullOutput);
    Q_EMIT sendGasAlarmBoard (GAS_PHYS_EtCO2_HIGH,  nullOutput);
    Q_EMIT sendGasAlarmBoard (GAS_PHYS_EtCO2_LOW,   nullOutput);
    Q_EMIT sendGasAlarmBoard (GAS_PHYS_FiCO2_HIGH,  nullOutput);
    Q_EMIT sendGasAlarmBoard (GAS_PHYS_CO2_APNEA,   nullOutput);

    Q_EMIT sendGasAlarmBoard (GAS_TECH_CO2_NO_SENSOR,           nullOutput);
    Q_EMIT sendGasAlarmBoard (GAS_TECH_SYSTEM_FAULT1,           nullOutput);
    Q_EMIT sendGasAlarmBoard (GAS_TECH_SYSTEM_FAULT2,           nullOutput);
    Q_EMIT sendGasAlarmBoard (GAS_TECH_SYSTEM_FAULT3,           nullOutput);
    Q_EMIT sendGasAlarmBoard (GAS_TECH_SYSTEM_FAULT4,           nullOutput);
    Q_EMIT sendGasAlarmBoard (GAS_TECH_CO2_INVALID,             nullOutput);
    Q_EMIT sendGasAlarmBoard (GAS_TECH_REPLACE_ADAPTER,         nullOutput);
    Q_EMIT sendGasAlarmBoard (GAS_TECH_INVALID_AMBI_PRESSURE,   nullOutput);
    Q_EMIT sendGasAlarmBoard (GAS_TECH_INVALID_INTERNAL_TEMP,   nullOutput);
    Q_EMIT sendGasAlarmBoard (GAS_TECH_ZERO_REF_CALIB_REQ,      nullOutput);
    Q_EMIT sendGasAlarmBoard (GAS_TECH_CO2_NO_ADAPTER,          nullOutput);
    Q_EMIT sendGasAlarmBoard (GAS_TECH_CO2_STANDBY,             nullOutput);

}
