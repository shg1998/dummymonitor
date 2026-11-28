#include "bfa.h"

Bfa::Bfa(QObject *parent) : QObject(parent)
{

}

void Bfa::techAlarms()
{
    final_situation temporary;
    output O;
    O.alarmLevel = ALARM_LEVEL_3;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    O.alarmEndTime = formattedTime;
    if (CS.isValid)
    {
        if ((CS.status & LINK_OFF) == LINK_OFF)
        {
            O.alarmMsg = "BFA LINK OFF";
            temporary.alarmParam_BFA_LINK_OFF = O;
        }
        else
        {
            if ((CS.status & ARTIFACT) == ARTIFACT)
            {
                O.alarmMsg = "BFA ARTIFACT";
                temporary.alarmParam_BFA_ARTIFACT = O;
            }
            else if ((CS.status & ELECTRODE_ALARM) == ELECTRODE_ALARM)
            {
                O.alarmMsg = "BFA ELECTRODE ALARM";
                temporary.alarmParam_BFA_ELECTRODE_ALM = O;
            }
            else if ((CS.status & SQI_LOW) == SQI_LOW)
            {
                O.alarmMsg = "BFA SQI LOW";
                temporary.alarmParam_BFA_SQI_LOW = O;
            }
            else if ((CS.status & IMPEDANCE_HIGH) == IMPEDANCE_HIGH)
            {
                O.alarmMsg = "BFA IMPEDANCE HIGH";
                temporary.alarmParam_BFA_IMPEDANCE_HIGH = O;
            }
        }
    }

    Q_EMIT sendBfaAlarmBoard (BFA_TECH_ELECTRODE_ALM,   temporary.alarmParam_BFA_ELECTRODE_ALM);
    Q_EMIT sendBfaAlarmBoard (BFA_TECH_SQI_LOW,         temporary.alarmParam_BFA_SQI_LOW);
    Q_EMIT sendBfaAlarmBoard (BFA_TECH_IMPEDANCE_HIGH,  temporary.alarmParam_BFA_IMPEDANCE_HIGH);
    Q_EMIT sendBfaAlarmBoard (BFA_TECH_LINK_OFF,        temporary.alarmParam_BFA_LINK_OFF);
    Q_EMIT sendBfaAlarmBoard (BFA_TECH_ARTIFACT,        temporary.alarmParam_BFA_ARTIFACT);

}

void Bfa::physAlarms()
{
    final_situation temporary;
    output O;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    O.alarmEndTime = formattedTime;

    O.alarmParameterLimHigh = CS.bfiLimHigh;
    O.alarmParameterLimLow = CS.bfiLimLow;
    O.alarmParameterValue = CS.bfi;

    if (CS.status == NO_ERROR && CS.isValid && CS.bfi != BFA_INVALID_VALUE && bfaAlarmActivated)
    {
        if (CS.bfi > CS.bfiLimHigh)
        {
            O.alarmLevel = CS.bfiLevel;
            O.alarmMsg = "BFI HIGH";
            O.physioAlarmSituation = ALARM_SITUATION_HIGH;
            temporary.alarmParam_BFI_HIGH = O;
        }
        if (CS.bfi < CS.bfiLimLow)
        {
            O.alarmLevel = CS.bfiLevel;
            O.alarmMsg = "BFI LOW";
            O.physioAlarmSituation = ALARM_SITUATION_LOW;
            temporary.alarmParam_BFI_LOW = O;
        }
    }
    Q_EMIT sendBfaAlarmBoard (BFA_PHYS_BFI_HIGH,        temporary.alarmParam_BFI_HIGH);
    Q_EMIT sendBfaAlarmBoard (BFA_PHYS_BFI_LOW,         temporary.alarmParam_BFI_LOW);

}

void Bfa::getBFAData(RepBfa value)
{
    CS.bfi = value.csi();
    CS.status = value.blockStatus();

    timespec ts{};
    const bool clockReady = clock_gettime(CLOCK_MONOTONIC, &ts) == 0;

    const qint64 now = qint64(ts.tv_sec) * 1000
                     + qint64(ts.tv_nsec) / 1000000;

    const qint64 stamp = value.timestamp();

    CS.isValid = clockReady
            && stamp > 0
            && now >= stamp
            && now - stamp < 5000;

    if (CS.isModuleActive)
    {
        techAlarms();
        physAlarms();
    }
}

void Bfa::getBfaSettingData(RepBfaSetting value)
{
    CS.isModuleActive = value.isModuleActive ();
    if (!value.isModuleActive ())
    {
        Bfa::clearAlarms();
    }
}

void Bfa::getBFAAlarmSettingData(RepAlarmBfaSetting value)
{

    bfaAlarmActivated = value.enable ().value (ALARM_BFA_ITEM_SETTING_BFA);
    CS.bfiLimHigh = value.bfaHigh ();
    CS.bfiLimLow = value.bfaLow ();
    CS.bfiLevel = value.level().value(ALARM_BFA_ITEM_SETTING_BFA);
}


void Bfa::clearAlarms()
{
    Q_EMIT sendBfaAlarmBoard (BFA_PHYS_BFI_HIGH,        nullOutput);
    Q_EMIT sendBfaAlarmBoard (BFA_PHYS_BFI_LOW,         nullOutput);

    Q_EMIT sendBfaAlarmBoard (BFA_TECH_ELECTRODE_ALM,   nullOutput);
    Q_EMIT sendBfaAlarmBoard (BFA_TECH_SQI_LOW,         nullOutput);
    Q_EMIT sendBfaAlarmBoard (BFA_TECH_IMPEDANCE_HIGH,  nullOutput);
    Q_EMIT sendBfaAlarmBoard (BFA_TECH_LINK_OFF,        nullOutput);
    Q_EMIT sendBfaAlarmBoard (BFA_TECH_ARTIFACT,        nullOutput);


}
