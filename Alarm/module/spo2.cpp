#include "spo2.h"

Spo2::Spo2(QObject *parent) : QObject(parent)
{

}

void Spo2::getRainbow(RepRainbow value)
{
//    CS.SPO2     = /*qRound (*/value.spo2 ()/* / 10.0)*/;
//    CS.SPO2     = roundRainbowToInt (value.spo2 (), 100, 10, 1);


    // handling raw data!!! (shouldn't be here, should be done in smm)
    // for both DEMO & MONITORING states
    // -------------------------------
    CS.SPO2 = [this](quint16 raw) -> int {
        const quint16 limit = 100, divide = 10;
        if (raw > limit /** divide*/)  // invalid
            return roundRainbowToInt(raw, limit, divide, 1);
        return raw;
    }(value.spo2());
    // -------------------------------





//    qDebug () << "spo2= " << CS.SPO2 << "raw value= " << value.spo2 ();
    CS.PI       = value.pi ();
//    qDebug () << "[ALARM] spo2= " << CS.SPO2 << "raw value= " << value.spo2 ()
//              << "pi  = " << CS.PI   << "raw value= " << value.pi ();

    PR          = value.pr ();
    CS.PVI      = value.pvi ();

    CS.Exception2   = value.exceptions2 ();
    CS.Exception3_1 = value.exceptions3_1 ();
    CS.Exception3_2 = value.exceptions3_2 ();

    if (!m_boardReady)
        {
            bool exception3x = ((CS.Exception3_1 & VALID_EX3_1_MASK) |
                                (CS.Exception3_2 & VALID_EX3_2_MASK)) != 0;
            bool exception2valid = (CS.Exception2 == AMBIENT_LIGHT) ||
                                   (CS.Exception2 == LOW_SIG_IQ);
            bool hasException = exception3x || exception2valid;

            bool hasValidVital = (CS.SPO2 > 50) || (PR > 30);

            if (hasException || hasValidVital)
            {
                m_boardReady = true;
            }
        }

        if (m_boardReady)
        {
            if (m_boardReady)
            {
                if ((CS.Exception3_1 & NO_CABLE) != 0)
                {
                    m_hasSeenNoCable = true;
                }

                if (CS.fisrtTime)
                {
                    bool noCableError = ((CS.Exception3_1 & NO_CABLE) == 0);
                    bool otherEvidence = ((CS.Exception3_1 & ~NO_CABLE) != 0) ||
                                         (CS.Exception3_2 != 0) ||
                                         ((CS.Exception2 == AMBIENT_LIGHT) || (CS.Exception2 == LOW_SIG_IQ)) ||
                                         (CS.SPO2 > 50) || (PR > 30);


                    if (noCableError)
                    {
                        if (m_hasSeenNoCable || otherEvidence)
                        {
                            CS.fisrtTime = false;
                        }
                    }
                }
            }
        }

    Spo2::techAlarms();
    Spo2::physAlarms();
}

void Spo2::getAlarmSpo2Setting(RepAlarmSpo2Setting value)
{

    SPO2AlarmActivated = value.enable ().value (ALARM_SPO2_ITEM_SETTING_SPO2);
    SPO2DesatAlarmActivated = value.enable ().value (ALARM_SPO2_ITEM_SETTING_DESAT);

    CS.SPO2_LIM_LOW = value.spo2Low ();
    CS.SPO2_LIM_HIGH = value.spo2High ();
    CS.SPO2_ALARM_LEVEL  = value.level ().value (ALARM_SPO2_ITEM_SETTING_SPO2);
    CS.DESAT_ALARM_LEVEL = value.level ().value (ALARM_SPO2_ITEM_SETTING_DESAT); // TODO get and handle desat.
}

void Spo2::getSpo2Setting(RepSpo2Setting value)
{
}

void Spo2::techAlarms()
{
    final_situation temporary1;

    output O;
    O.alarmLevel = ALARM_LEVEL_2;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    O.alarmEndTime = formattedTime;

    if (!CS.fisrtTime)
    {
        switch (CS.Exception3_1)
        {
        case NO_CABLE:
            O.alarmMsg = "SPO2 NO CABLE";
            temporary1.alarmParam_MASIMO_NO_CABLE = O;
            break;


        case CABLE_EXPIRED:
            O.alarmMsg = "SPO2 CABLE EXPIRED";
            temporary1.alarmParam_MASIMO_CABLE_EXPIRED = O;
            break;

        case INCOMPATIBLE_CABLE:
            O.alarmMsg = "SPO2 INCOMPATIBLE CABLE";
            temporary1.alarmParam_MASIMO_INCOMPATIBLE_CABLE = O;
            break;

        case UNRECOGNIZED_CABLE:
            O.alarmMsg = "SPO2 UNRECOGNIZED CABLE";
            temporary1.alarmParam_MASIMO_UNRECOGNIZED_CABLE = O;
            break;

        case DEFECTIVE_CABLE:
            O.alarmMsg = "SPO2 DEFECTIVE CABLE";
            temporary1.alarmParam_MASIMO_DEFECTIVE_CABLE = O;
            break;

        case CABLE_NEAR_EXPIRATION:
            O.alarmMsg = "SPO2 CABLE NEAR EXPIRATION";
            temporary1.alarmParam_MASIMO_CABLE_NEAR_EXPIRATION = O;
            break;

        case NO_SENSOR:
            O.alarmMsg = "SPO2 NO SENSOR";
            temporary1.alarmParam_MASIMO_NO_SENSOR = O;
            break;

        case SENSOR_EXPIRED:
            O.alarmMsg = "SPO2 SENSOR EXPIRED";
            temporary1.alarmParam_MASIMO_SENSOR_EXPIRED = O;
            break;

        case INCOMPATIBLE_SENSOR:
            O.alarmMsg = "SPO2 INCOMPATIBLE SENSOR";
            temporary1.alarmParam_MASIMO_INCOMPATIBLE_SENSOR = O;
            break;

        case UNRECOGNIZED_SENSOR:
            O.alarmMsg = "SPO2 UNRECOGNIZED SENSOR";
            temporary1.alarmParam_MASIMO_UNRECOGNIZED_SENSOR = O;
            break;

        case DEFECTIVE_SENSOR:
            O.alarmMsg = "SPO2 DEFECTIVE SENSOR";
            temporary1.alarmParam_MASIMO_DEFECTIVE_SENSOR = O;
            break;

        case SENSOR_NEAR_EXPIRATION:
            O.alarmMsg = "SPO2 SENSOR NEAR EXPIRATION";
            temporary1.alarmParam_MASIMO_SENSOR_NEAR_EXPIRATION = O;
            break;

        case NO_ADHESIVE_SENSOR:
            O.alarmMsg = "SPO2 NO ADHESIVE SENSOR";
            temporary1.alarmParam_MASIMO_NO_ADHESIVE_SENSOR = O;
            break;
        }

        switch (CS.Exception3_2)
        {
        case ADHESIVE_SENSOR_EXPIRED:
            O.alarmMsg = "SPO2 ADHESIVE SENSOR EXPIRED";
            temporary1.alarmParam_MASIMO_ADHESIVE_SENSOR_EXPIRED = O;
            break;

        case INCOMPATIBLE_ADHESIVE_SENSOR:
            O.alarmMsg = "SPO2 INCOMPATIBLE ADHESIVE SENSOR";
            temporary1.alarmParam_MASIMO_INCOMPATIBLE_ADHESIVE_SENSOR = O;
            break;

        case UNRECOGNIZED_ADHESIVE_SENSOR:
            O.alarmMsg = "SPO2 UNRECOGNIZED ADHESIVE SENSOR";
            temporary1.alarmParam_MASIMO_UNRECOGNIZED_ADHESIVE_SENSOR = O;
            break;

        case DEFECTIVE_ADHESIVE_SENSOR:
            O.alarmMsg = "SPO2 DEFECTIVE ADHESIVE SENSOR";
            temporary1.alarmParam_MASIMO_DEFECTIVE_ADHESIVE_SENSOR = O;
            break;

        case SENSOR_OFF:
            O.alarmMsg = "SPO2 SENSOR OFF";
            temporary1.alarmParam_MASIMO_SENSOR_OFF = O;
            break;

        case PULSE_SEARCH:
            O.alarmMsg = "SPO2 SEARCH";
            O.alarmLevel = ALARM_LEVEL_4;
            temporary1.alarmParam_MASIMO_PULSE_SEARCH = O;
            break;

        case INTERFERENCE_DETECTED:
            O.alarmMsg = "SPO2 INTERFERENCE DETECTED";
            temporary1.alarmParam_MASIMO_INTERFERECE_DETECTED = O;
            break;

        case LOW_PERFUSION_INDEX:
            O.alarmMsg = "SPO2 LOW PERFUSION INDEX";
            temporary1.alarmParam_MASIMO_LOW_PERFUSION_INDEX = O;
            break;

        case DEMO:
            O.alarmMsg = "SPO2 DEMO";
            O.alarmLevel = ALARM_LEVEL_4;
            temporary1.alarmParam_MASIMO_DEMO = O;
            break;

        case ADHESIVE_SENSOR_NEAR_EXPIRATION:
            O.alarmMsg = "SPO2 ADHESIVE SENSOR NEAR EXPIRATION";
            temporary1.alarmParam_MASIMO_ADHESIVE_SENSOR_NEAR_EXPIRATION = O;
            break;

        case CHECK_SENSOR_CONNECTION:
            O.alarmMsg = "SPO2 CHECK SENSOR CONNECTION";
            temporary1.alarmParam_MASIMO_CHECK_SENSOR_CONNECTION = O;
            break;

        case ONLY_MODE:
            O.alarmMsg = "SPO2 ONLY MODE";
            temporary1.alarmParam_MASIMO_ONLY_MODE = O;
            break;
        }

        switch (CS.Exception2)
        {
        case AMBIENT_LIGHT:
            O.alarmMsg = "SPO2 AMBIENT LIGHT";
            temporary1.alarmParam_MASIMO_AMBIENT_LIGHT = O;
            break;
        case LOW_SIG_IQ:
            O.alarmMsg = "SPO2 LOW SIGNAL IQ";
            temporary1.alarmParam_MASIMO_LOW_SIG_IQ = O;
            break;
        }

    }
//    set & send final situation...
    FS.alarmParam_MASIMO_NO_CABLE           = temporary1.alarmParam_MASIMO_NO_CABLE;                Q_EMIT sendSPO2AlarmBoard (MASIMO_TECH_NO_CABLE, FS.alarmParam_MASIMO_NO_CABLE);
    FS.alarmParam_MASIMO_NO_SENSOR          = temporary1.alarmParam_MASIMO_NO_SENSOR;               Q_EMIT sendSPO2AlarmBoard (MASIMO_TECH_NO_SENSOR, FS.alarmParam_MASIMO_NO_SENSOR);
    FS.alarmParam_MASIMO_PULSE_SEARCH       = temporary1.alarmParam_MASIMO_PULSE_SEARCH;            Q_EMIT sendSPO2AlarmBoard (MASIMO_TECH_PULSE_SEARCH, FS.alarmParam_MASIMO_PULSE_SEARCH);
    FS.alarmParam_MASIMO_SENSOR_OFF         = temporary1.alarmParam_MASIMO_SENSOR_OFF;              Q_EMIT sendSPO2AlarmBoard (MASIMO_TECH_SENSOR_OFF, FS.alarmParam_MASIMO_SENSOR_OFF);
    FS.alarmParam_MASIMO_AMBIENT_LIGHT      = temporary1.alarmParam_MASIMO_AMBIENT_LIGHT;           Q_EMIT sendSPO2AlarmBoard (MASIMO_TECH_AMBIENT_LIGHT, FS.alarmParam_MASIMO_AMBIENT_LIGHT);
}

void Spo2::physAlarms()
{
    final_situation temporary_phys;

    output O;
    O.alarmLevel = CS.SPO2_ALARM_LEVEL;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    O.alarmEndTime = formattedTime;


    if (SPO2AlarmActivated && !CS.fisrtTime)
    {
        O.alarmParameterLimLow = CS.SPO2_LIM_LOW;
        O.alarmParameterLimHigh = CS.SPO2_LIM_HIGH;
        O.alarmParameterValue = CS.SPO2;

        if (CS.SPO2 > 1 && CS.SPO2 < CS.SPO2_LIM_LOW)//CS.SPO2 > 1 --> masimo doc.
        {
            O.physioAlarmSituation = ALARM_SITUATION_LOW;
            O.alarmMsg = "SPO2 LOW";
            temporary_phys.alarmParam_MASIMO_SPO2_LOW = O;
        }

        if (CS.SPO2 > 1 && CS.SPO2 > CS.SPO2_LIM_HIGH)//CS.SPO2 > 1 --> masimo doc.
        {
            O.physioAlarmSituation = ALARM_SITUATION_HIGH;
            O.alarmMsg = "SPO2 HIGH";
            temporary_phys.alarmParam_MASIMO_SPO2_HIGH = O;
        }
    }
    FS.alarmParam_MASIMO_SPO2_LOW    = temporary_phys.alarmParam_MASIMO_SPO2_LOW;          Q_EMIT sendSPO2AlarmBoard (MASIMO_PHYS_SPO2_LOW, FS.alarmParam_MASIMO_SPO2_LOW);
    FS.alarmParam_MASIMO_SPO2_HIGH   = temporary_phys.alarmParam_MASIMO_SPO2_HIGH;         Q_EMIT sendSPO2AlarmBoard (MASIMO_PHYS_SPO2_HIGH, FS.alarmParam_MASIMO_SPO2_HIGH);
}

int Spo2::roundRainbowToInt(quint16 rawValue, quint16 limit, quint16 divide, quint8 digitPoint)
{
    if (divide == 0) return 0;
    if (rawValue > limit * divide) return -1;

    float data1 = static_cast<float>(rawValue) / divide;

    if (digitPoint == 1) {
        float frac = data1 - static_cast<int>(data1);
        if (frac >= 0.5f) data1 += 1.0f;
        return static_cast<int>(data1);
    }
    else if (digitPoint == 2) {
        float temp = data1 * 10.0f;
        float frac = temp - static_cast<int>(temp);
        if (frac >= 0.5f) temp += 1.0f;
        temp /= 10.0f;
        return static_cast<int>(temp);
    }
    else if (digitPoint == 3) {
        float temp = data1 * 100.0f;
        float frac = temp - static_cast<int>(temp);
        if (frac >= 0.5f) temp += 1.0f;
        temp /= 100.0f;
        return static_cast<int>(temp);
    }
    return static_cast<int>(data1);
}
