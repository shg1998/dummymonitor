#ifndef QCONVERTER_H
#define QCONVERTER_H

//#include <QColor>
#include <QDebug>
#include <QMetaEnum>
#include <QObject>
#include <QtMath>

#include "QtQml/qqml.h"
#include "propertyhelper.h"
#include "qenumeration.h"
#include "qutilitis.h"
#include "ibppressure.h"

class QConverter : public QObject
{
    Q_OBJECT
    QML_ANONYMOUS

public:
    explicit QConverter(QObject *parent = nullptr) {}

    //  EnumUI
    QMETA_ENUM(EnumUI, LAYOUT)
    QMETA_ENUM(EnumUI, THEME)
    QMETA_ENUM(EnumUI, BATTERY)
    QMETA_ENUM(EnumUI, BIG_LAYOUT_COUNT)
    QMETA_ENUM(EnumUI, DOCK_BUTTON_STYLE)
    QMETA_ENUM(EnumUI, PAGE_NAME)
    QMETA_ENUM(EnumUI, PARAMETER_NAME)

    //  EnumALARM
    QMETA_ENUM(EnumALARM, ALARM_LEVEL)

    //PATIENT
    QMETA_ENUM(EnumPATIENT, PATIENT_MODE)
    QMETA_ENUM(EnumPATIENT, PATIENT_GENDER)
    QMETA_ENUM(EnumPATIENT, PATIENT_BOOLDTYPE)

    // IBP
    QMETA_ENUM(EnumIBP, IBP_CHANNEL)
    QMETA_ENUM(EnumIBP, IBP_FLAG_MSG)
    QMETA_ENUM(EnumIBP, IBP_ZERO_MSG)
    QMETA_ENUM(EnumIBP, IBP_ADJUST_SCALE_MSG)
    QMETA_ENUM(EnumIBP, IBP_CALIB_MSG)
    QMETA_ENUM(EnumIBP, IBP_LABEL_TYPE)
    QMETA_ENUM(EnumIBP, IBP_SWEEP_TYPE)
    QMETA_ENUM(EnumIBP, IBP_FILTER_TYPE)
    QMETA_ENUM(EnumIBP, IBP_UNIT_TYPE)

    // ECG
    QMETA_ENUM(EnumECG, ECG_LEAD_TYPE)
    QMETA_ENUM(EnumECG, ECG_GAIN_TYPE)
    QMETA_ENUM(EnumECG, ECG_SWEEP_TYPE)
    QMETA_ENUM(EnumECG, ECG_FILTER_TYPE)
    QMETA_ENUM(EnumECG, ECG_AVERAGE_TYPE)
    QMETA_ENUM(EnumECG, ECG_SOURCE_TYPE)
    QMETA_ENUM(EnumECG, ECG_WIRE_TYPE)
    QMETA_ENUM(EnumECG, ECG_LEAD_3_WIRE_TYPE)
    QMETA_ENUM(EnumECG, ECG_LEAD_5_WIRE_TYPE)
    QMETA_ENUM(EnumECG, ECG_ASYSTOLE_DELAY)
    QMETA_ENUM(EnumECG, ECG_ST_POINT)

    // NIBP
    QMETA_ENUM(EnumNIBP, NIBP_INTERVL)
    QMETA_ENUM(EnumNIBP, NIBP_MODULE_STATUS)
    QMETA_ENUM(EnumNIBP, NIBP_ERROR_MESSAGE)
    QMETA_ENUM(EnumNIBP, NIBP_UNIT)
    QMETA_ENUM(EnumNIBP, NIBP_INITIALPRESSURE_NEO)
    QMETA_ENUM(EnumNIBP, NIBP_INITIALPRESSURE_ADULT)
    QMETA_ENUM(EnumNIBP, NIBP_DISPLAYFORMAT)
    QMETA_ENUM(EnumNIBP, NIBP_STARTMODE)
    QMETA_ENUM(EnumNIBP, NIBP_VENIPUNCTURE)
    QMETA_ENUM(EnumNIBP, NIBP_INTERVAL_AUTO_TIME)
    QMETA_ENUM(EnumNIBP, NIBP_PARAM_NAME)
    QMETA_ENUM(EnumNIBP, NIBP_TIMEOUT)

    // SPO2
    QMETA_ENUM(EnumSPO2, SPO2_AVERAGETIME)
    QMETA_ENUM(EnumSPO2, SPO2_ALGORITHM_SENSIVITY)
    QMETA_ENUM(EnumSPO2, SPO2_DISPLAYMODE)
    QMETA_ENUM(EnumSPO2, SPO2_SWEEP_TYPE)
    QMETA_ENUM(EnumSPO2, SPO2_PRSOURCE)

    // TEMP
    QMETA_ENUM(EnumTEMP, TEMP_T1_LABEL)
    QMETA_ENUM(EnumTEMP, TEMP_T2_LABEL)
    QMETA_ENUM(EnumTEMP, TEMP_UNIT_TYPE)
    QMETA_ENUM(EnumTEMP, TEMP_DISPLAYMODE)

    // RESP
    QMETA_ENUM(EnumRESP, RESP_LEAD_TYPE)
    QMETA_ENUM(EnumRESP, RESP_GAIN_TYPE)
    QMETA_ENUM(EnumRESP, RESP_SWEEP_TYPE)

    //GAS
    QMETA_ENUM(EnumGAS,GAS_PRODUCT)
    QMETA_ENUM(EnumGAS,GAS_UNIT)
    QMETA_ENUM(EnumGAS,GAS_WAVEFORM)
    QMETA_ENUM(EnumGAS,GAS_SCALE_V)
    QMETA_ENUM(EnumGAS,GAS_SCALE_mmHg)
    QMETA_ENUM(EnumGAS,GAS_SCALE_KPa)
    QMETA_ENUM(EnumGAS,GAS_SWEEP)
    QMETA_ENUM(EnumGAS,GAS_CO2_UNIT)
    QMETA_ENUM(EnumGAS,GAS_SENSOR_MODE)
    QMETA_ENUM(EnumGAS,GAS_AGENT_ID)

    //recorder
    QMETA_ENUM(EnumREC,REC_WAVEFORM)

    // TO STRING CONVERTER //

    //UI

    Q_INVOKABLE inline QString layoutToString(const int enumValue)
    {
        return QString(metaLAYOUT.valueToKey(enumValue));
    }

    Q_INVOKABLE inline QString themeToString(const int enumValue)
    {
        return QString(metaTHEME.valueToKey(enumValue)).split("_")[1];
    }

    Q_INVOKABLE inline QString battetyToString(const int enumValue)
    {
        return QString(metaBATTERY.valueToKey(enumValue)).split("_")[1];
    }

    Q_INVOKABLE inline QString bigLayoutCountToString(const int enumValue)
    {
        QString str = "%1 %2";
        return str.arg(QString(metaBIG_LAYOUT_COUNT.valueToKey(enumValue)).split("_")[1],
                QString(metaBIG_LAYOUT_COUNT.valueToKey(enumValue)).split("_")[2]);
    }

    Q_INVOKABLE inline QString dockButtonStyleToString(const int enumValue)
    {
        return QString(metaDOCK_BUTTON_STYLE.valueToKey(enumValue)).split("_")[2];
    }

    Q_INVOKABLE inline QString alarmLevelToString(const int enumValue)
    {
        return QString(metaALARM_LEVEL.valueToKey(enumValue))
                .replace("ALARM_LEVEL_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString pageNameToString(const int enumValue)
    {
        return QString(metaPAGE_NAME.valueToKey(enumValue)).replace("PAGE_", "").replace("_", " ");
    }

    Q_INVOKABLE inline QString parameterNameToString(const int enumValue)
    {
        return QString(metaPARAMETER_NAME.valueToKey(enumValue))
                .replace("PARAMETER_", "")
                .replace("_", " ");
    }

    //PATIENT

    Q_INVOKABLE inline QString patientCategotyToString(const int enumValue)
    {
        return QString(metaPATIENT_MODE.valueToKey(enumValue))
                .replace("PATIENT_MODE_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString patientGenderToString(const int enumValue)
    {
        return QString(metaPATIENT_GENDER.valueToKey(enumValue))
                .replace("PATIENT_GENDER_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString patientBloodTypeToString(const int enumValue)
    {
        switch (enumValue)
            {
        case EnumPATIENT::PATIENT_BOOLDTYPE_AP:
                return "A+";

        case EnumPATIENT::PATIENT_BOOLDTYPE_AN:
                return "A-";

        case EnumPATIENT::PATIENT_BOOLDTYPE_BP:
                return "B+";

        case EnumPATIENT::PATIENT_BOOLDTYPE_BN:
                return "B-";

        case EnumPATIENT::PATIENT_BOOLDTYPE_OP:
                return "O+";

        case EnumPATIENT::PATIENT_BOOLDTYPE_ON:
                return "O-";

        case EnumPATIENT::PATIENT_BOOLDTYPE_ABP:
                return "AB+";

        case EnumPATIENT::PATIENT_BOOLDTYPE_ABN:
                return "AB-";

        case EnumPATIENT::PATIENT_BOOLDTYPE_UNSPECIFIED:
                return "UNSPECIFIED";

            default:
                return "";
            }
    }

    // IBP

    Q_INVOKABLE inline QString ibpChannelToString(const int enumValue)
    {
        return QString(metaIBP_CHANNEL.valueToKey(enumValue))
                .replace("IBP_CHANNEL_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString ibpLabelTypeToString(const int enumValue)
    {
        return QString(metaIBP_LABEL_TYPE.valueToKey(enumValue))
                .replace("IBP_LABEL_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString ibpSweepTypeToString(const int enumValue)
    {
        return QString(metaIBP_SWEEP_TYPE.valueToKey(enumValue))
                .replace("IBP_SWEEP_", "")
                .replace("_", " ")
                .replace(" ", ".");
    }

    Q_INVOKABLE inline QString ibpFilterTypeToString(const int enumValue)
    {
        return QString(metaIBP_FILTER_TYPE.valueToKey(enumValue))
                .replace("IBP_FILTER_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString ibpUnitTypeToString(const int enumValue)
    {
        return QString(metaIBP_UNIT_TYPE.valueToKey(enumValue))
                .replace("IBP_UNIT_", "")
                .replace("_", " ");
    }

    //ECG

    Q_INVOKABLE inline QString ecgLeadTypeToString(const int enumValue,int wire = EnumECG::ECG_WIRE_10)
    {
        switch (wire) {
        case EnumECG::ECG_WIRE_5:
            return QString(metaECG_LEAD_5_WIRE_TYPE.valueToKey(enumValue))
                    .replace("ECG_LEAD_5WIRE_", "")
                    .replace("_", " ");
            break;
        case EnumECG::ECG_WIRE_3:
        case EnumECG::ECG_WIRE_10:
            return QString(metaECG_LEAD_TYPE.valueToKey(enumValue))
                    .replace("ECG_LEAD_", "")
                    .replace("_", " ");
            break;
        }
    }

    Q_INVOKABLE inline QString ecgLead3TypeToString(const int enumValue)
    {
        return QString(metaECG_LEAD_3_WIRE_TYPE.valueToKey(enumValue))
                .replace("ECG_LEAD_3WIRE_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString ecgLead5TypeToString(const int enumValue)
    {
        return QString(metaECG_LEAD_5_WIRE_TYPE.valueToKey(enumValue))
                .replace("ECG_LEAD_5WIRE_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString ecgGainTypeToString(const int enumValue)
    {
        return QString(metaECG_GAIN_TYPE.valueToKey(enumValue))
                .replace("ECG_GAIN_", "")
                .replace("_", " ")
                .replace(" ", ".");
    }

    Q_INVOKABLE inline QString ecgSweepTypeToString(const int enumValue)
    {
        return QString(metaECG_SWEEP_TYPE.valueToKey(enumValue))
                .replace("ECG_SWEEP_", "")
                .replace("_", " ")
                .replace(" ", ".");
    }

    Q_INVOKABLE inline QString ecgFilterTypeToString(const int enumValue)
    {
        return QString(metaECG_FILTER_TYPE.valueToKey(enumValue))
                .replace("ECG_FILTER_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString ecgAverageToString(const int enumValue)
    {
        return QString(metaECG_AVERAGE_TYPE.valueToKey(enumValue))
                .replace("ECG_AVERAGE_", "")
                .replace("_", " ");
    }
    Q_INVOKABLE inline QString ecgHrSourceToString(const int enumValue)
    {
        return QString(metaECG_SOURCE_TYPE.valueToKey(enumValue))
                .replace("ECG_SOURCE_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString ecgWireTypeToString(const int enumValue)
    {
        return QString(metaECG_WIRE_TYPE.valueToKey(enumValue))
                .replace("ECG_WIRE_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString ecgAsystoleTypeToString(const int enumValue)
    {
        return QString(metaECG_ASYSTOLE_DELAY.valueToKey(enumValue))
                .replace("ECG_ASYSTOLE_", "")
                .replace("_", " ");
    }

    // ECG_ST_POINT_J_60_80 -> "J+60/80 msec"
    Q_INVOKABLE inline QString ecgStPointToString(const int enumValue)
    {
        QStringList parts = QString(metaECG_ST_POINT.valueToKey(enumValue))
                .replace("ECG_ST_POINT_", "")
                .split("_");
        if (parts.size() < 2 || parts.first() != "J")
            return QString();
        return parts.takeFirst() + "+" + parts.join("/") + " msec";
    }

    //NIBP
    Q_INVOKABLE inline QString nibpIntervalTypeToString(const int enumValue)
    {
        return QString(metaNIBP_INTERVL.valueToKey(enumValue))
                .replace("NIBP_INTERVL_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString nibpUnitTypeToString(const int enumValue)
    {
        return QString(metaNIBP_UNIT.valueToKey(enumValue))
                .replace("NIBP_UNIT_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString nibpPressureNeoToString(const int enumValue)
    {
        return QString(metaNIBP_INITIALPRESSURE_NEO.valueToKey(enumValue))
                .replace("NIBP_INITIALPRESSURE_NEO_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString nibpPressureAdultToString(const int enumValue)
    {
        return QString(metaNIBP_INITIALPRESSURE_ADULT.valueToKey(enumValue))
                .replace("NIBP_INITIALPRESSURE_ADULT_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString nibpDisPlayFormatToString(const int enumValue)
    {
        return QString(metaNIBP_DISPLAYFORMAT.valueToKey(enumValue))
                .replace("NIBP_DISPLAYFORMAT_", "")
                .replace("_", "-");
    }

    Q_INVOKABLE inline QString nibpStartModeToString(const int enumValue)
    {
        return QString(metaNIBP_STARTMODE.valueToKey(enumValue))
                .replace("NIBP_STARTMODE_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString nibpVenipunctureToString(const int enumValue)
    {
        return QString(metaNIBP_VENIPUNCTURE.valueToKey(enumValue))
                .replace("NIBP_VENIPUNCTURE_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString nibpAutoTimeToString(const int enumValue)
    {
        return QString(metaNIBP_INTERVAL_AUTO_TIME.valueToKey(enumValue))
                .replace("NIBP_INTERVAL_AUTO_TIME_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString nibpErrorMessageToString(const int enumValue)
    {
        return QString(metaNIBP_ERROR_MESSAGE.valueToKey(enumValue))
                .replace("NIBP_ERROR_MESSAGE_", "");
    }
    Q_INVOKABLE inline QString nibpTimeoutToString(const int enumValue)
    {
        return QString(metaNIBP_TIMEOUT.valueToKey(enumValue))
                .replace("NIBP_TIMEOUT_", "")
                .replace("_", " ");
    }

    // SPO2

    Q_INVOKABLE inline QString spo2AverageTimeToString(const int enumValue)
    {
        return QString(metaSPO2_AVERAGETIME.valueToKey(enumValue))
                .replace("SPO2_AVERAGETIME_", "")
                .replace("_", "-");
    }

    Q_INVOKABLE inline QString spo2SensivityModeToString(const int enumValue)
    {
        return QString(metaSPO2_ALGORITHM_SENSIVITY.valueToKey(enumValue))
                .replace("SPO2_SENSIVITYMODE_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString spo2DisplayModeToString(const int enumValue)
    {
        return QString(metaSPO2_DISPLAYMODE.valueToKey(enumValue))
                .replace("SPO2_DISPLAYMODE_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString spo2SweepTypeToString(const int enumValue)
    {
        return QString(metaSPO2_SWEEP_TYPE.valueToKey(enumValue))
                .replace("SPO2_SWEEP_", "")
                .replace("_", " ")
                .replace(" ", ".");
    }

    Q_INVOKABLE inline QString spo2PrSourceToString(const int enumValue)
    {
        return QString(metaSPO2_PRSOURCE.valueToKey(enumValue))
                .replace("SPO2_PRSOURCE_", "")
                .replace("_", " ");
    }

    //RESP

    Q_INVOKABLE inline QString respLeadTypeToString(const int enumValue)
    {
        return QString(metaRESP_LEAD_TYPE.valueToKey(enumValue))
                .replace("RESP_LEAD_", "")
                .replace("_", "-");
    }

    Q_INVOKABLE inline QString respGainTypeToString(const int enumValue)
    {
        return QString(metaRESP_GAIN_TYPE.valueToKey(enumValue))
                .replace("RESP_GAIN_", "")
                .replace("_", " ")
                .replace(" ", ".");
    }

    Q_INVOKABLE inline QString respSweepTypeToString(const int enumValue)
    {
        return QString(metaRESP_SWEEP_TYPE.valueToKey(enumValue))
                .replace("RESP_SWEEP_", "")
                .replace("_", " ")
                .replace(" ", ".");
    }

    //GAS
    Q_INVOKABLE inline QString gasGainTypeToString(const int enumValue,const int unit)
    {
        switch (unit) {
        case EnumGAS::GAS_CO2_UNIT_V:
            return QString(metaGAS_SCALE_V.valueToKey(enumValue))
                    .replace("GAS_SCALE_V_", "")
                    .replace("_", " ")
                    .replace(" ", ".");
            break;
        case EnumGAS::GAS_CO2_UNIT_mmHg:
            return QString(metaGAS_SCALE_mmHg.valueToKey(enumValue))
                    .replace("GAS_SCALE_mmHg_", "")
                    .replace("_", " ")
                    .replace(" ", ".");
            break;
        case EnumGAS::GAS_CO2_UNIT_KPa:
            return QString(metaGAS_SCALE_KPa.valueToKey(enumValue))
                    .replace("GAS_SCALE_KPa_", "")
                    .replace("_", " ")
                    .replace(" ", ".");
            break;
        }

    }
    Q_INVOKABLE inline QString gasCO2UnitTypeToString(const int unit)
    {
        if (unit == EnumGAS::GAS_CO2_UNIT_V)
            return QStringLiteral("%V");

        return QString(metaGAS_CO2_UNIT.valueToKey(unit))
                .replace("GAS_CO2_UNIT_", "")
                .replace("_", " ")
                .replace(" ", ".");

    }

    // TEMP
    Q_INVOKABLE inline QString tempT1TypeToString(const int enumValue)
    {
        return QString(metaTEMP_T1_LABEL.valueToKey(enumValue))
                .replace("TEMP_T1_LABEL_", "")
                .replace("_", " ");
    }
    Q_INVOKABLE inline QString tempT2TypeToString(const int enumValue)
    {
        return QString(metaTEMP_T2_LABEL.valueToKey(enumValue))
                .replace("TEMP_T2_LABEL_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString tempUnitTypeToString(const int enumValue)
    {
        return QString(metaTEMP_UNIT_TYPE.valueToKey(enumValue))
                .replace("TEMP_UNIT_", "")
                .replace("_", " ");
    }

    Q_INVOKABLE inline QString tempDisplayModeToString(const int enumValue)
    {
        return QString(metaTEMP_DISPLAYMODE.valueToKey(enumValue))
                .replace("TEMP_DISPLAYMODE_", "")
                .replace("_", " ");
    }

    // TO INT CONVERTER //

    //UI
    Q_INVOKABLE inline int layoutToInt(const QString enumKey)
    {
        std::string str = QString("LAYOUT_%1").arg(enumKey).toUpper().toStdString();
        return metaLAYOUT.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int themeToInt(const QString enumKey)
    {
        std::string str = QString("THEME_%1").arg(enumKey).toUpper().toStdString();
        return metaTHEME.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int battetyToInt(const QString enumKey)
    {
        std::string str = QString("BATTERY_%1").arg(enumKey).toUpper().toStdString();
        return metaBATTERY.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int bigLayoutCountToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("BIGLAYOUT_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaBIG_LAYOUT_COUNT.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int dockButtonStyleCountToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("DOCK_BUTTON_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaDOCK_BUTTON_STYLE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int alarmLevelToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("ALARM_LEVEL_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaALARM_LEVEL.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int pageNameToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str = QString("PAGE_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaPAGE_NAME.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int parameterNameToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("PARAMETER_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaPARAMETER_NAME.keyToValue(str.c_str());
    }

    //PATIENT

    Q_INVOKABLE inline int patientCategotyToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("PATIENT_MODE_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaPATIENT_MODE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int patientGenderToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("PATIENT_GENDER_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaPATIENT_GENDER.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int patientBooldTypeToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str = QString("PATIENT_BOOLDTYPE_%1")
                .arg(_enumKey.replace(" ", "_").replace("+", "P").replace("-", "N"))
                .toUpper()
                .toStdString();
        return metaPATIENT_BOOLDTYPE.keyToValue(str.c_str());
    }

    //IBP

    Q_INVOKABLE inline int ibpChannelToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("IBP_CHANNEL_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaIBP_CHANNEL.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int ibpLabelTypeToInt(const QString enumKey, const QString type = "")
    {
        QString _enumKey = enumKey;
        _enumKey.replace(" ", "");
        _enumKey.replace(type, "");
        std::string str
                = QString("IBP_LABEL_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaIBP_LABEL_TYPE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int ibpSweepTypeToInt(const QString enumKey, const QString type = "")
    {
        QString _enumKey = enumKey;
        _enumKey.replace(" " + type, "");
        _enumKey.replace(".", " ");
        std::string str
                = QString("IBP_SWEEP_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaIBP_SWEEP_TYPE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int ibpFilterTypeToInt(const QString enumKey, const QString type = "")
    {
        QString _enumKey = enumKey;
        _enumKey.replace(" " + type, "");
        std::string str
                = QString("IBP_FILTER_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaIBP_FILTER_TYPE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int ibpUnitTypeToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str = QString("IBP_UNIT_%1").arg(_enumKey.replace(" ", "_")).toStdString();
        return metaIBP_UNIT_TYPE.keyToValue(str.c_str());
    }

    //ECG
    Q_INVOKABLE inline int ecgLeadTypeToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("ECG_LEAD_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaECG_LEAD_TYPE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int ecgLead5TypeToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("ECG_LEAD_5WIRE_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaECG_LEAD_5_WIRE_TYPE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int ecgLead3TypeToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("ECG_LEAD_3WIRE_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaECG_LEAD_3_WIRE_TYPE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int ecgGainTypeToInt(const QString enumKey, const QString type = "")
    {
        QString _enumKey = enumKey;
        _enumKey.replace(type, "");
        _enumKey.replace(".", " ");
        std::string str
                = QString("ECG_GAIN_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaECG_GAIN_TYPE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int ecgSweepTypeToInt(const QString enumKey, const QString type = "")
    {
        QString _enumKey = enumKey;
        _enumKey.replace(" " + type, "");
        _enumKey.replace(".", " ");
        std::string str
                = QString("ECG_SWEEP_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaECG_SWEEP_TYPE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int ecgFilterTypeToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("ECG_FILTER_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaECG_FILTER_TYPE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int ecgAverageToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("ECG_AVERAGE_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaECG_AVERAGE_TYPE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int ecgHrSourceToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("ECG_SOURCE_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaECG_SOURCE_TYPE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int ecgWireTypeToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("ECG_WIRE_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaECG_WIRE_TYPE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int ecgAsystoleTypeToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("ECG_ASYSTOLE_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaECG_ASYSTOLE_DELAY.keyToValue(str.c_str());
    }

    // NIBP
    Q_INVOKABLE inline int nibpIntervalTypeToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str = QString("NIBP_INTERVL_%1").arg(_enumKey.replace(" ", "_")).toStdString();
        return metaNIBP_INTERVL.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int nibpUnitTypeToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str = QString("NIBP_UNIT_%1").arg(_enumKey.replace(" ", "_")).toStdString();
        return metaNIBP_UNIT.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int nibpPressureNeoToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("NIBP_INITIALPRESSURE_NEO_%1").arg(_enumKey.replace(" ", "_")).toStdString();
        return metaNIBP_INITIALPRESSURE_NEO.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int nibpPressureAdultToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("NIBP_INITIALPRESSURE_ADULT_%1").arg(_enumKey.replace(" ", "_")).toStdString();
        return metaNIBP_INITIALPRESSURE_ADULT.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int nibpDisPlayFormatToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        _enumKey.replace("-", "_");
        std::string str
                = QString("NIBP_DISPLAYFORMAT_%1").arg(_enumKey.replace(" ", "_")).toStdString();
        return metaNIBP_DISPLAYFORMAT.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int nibpStartModeToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str = QString("NIBP_STARTMODE_%1").arg(_enumKey.replace(" ", "_")).toStdString();
        return metaNIBP_STARTMODE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int nibpVenipunctureToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("NIBP_VENIPUNCTURE_%1").arg(_enumKey.replace(" ", "_")).toStdString();
        return metaNIBP_VENIPUNCTURE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int nibpAutoTimeToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("NIBP_INTERVAL_AUTO_TIME_%1").arg(_enumKey.replace(" ", "_")).toStdString();
        return metaNIBP_INTERVAL_AUTO_TIME.keyToValue(str.c_str());
    }

    // SPO2

    Q_INVOKABLE inline int spo2AverageTimeToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("SPO2_AVERAGETIME_%1").arg(_enumKey.replace("-", "_")).toStdString();
        return metaSPO2_AVERAGETIME.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int spo2SensivityModeToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("SPO2_SENSIVITYMODE__%1").arg(_enumKey.replace(" ", "_")).toStdString();
        return metaSPO2_ALGORITHM_SENSIVITY.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int spo2DisplayModeToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str
                = QString("SPO2_DISPLAYMODE_%1").arg(_enumKey.replace("-", "_")).toStdString();
        return metaSPO2_DISPLAYMODE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int spo2SweepTypeToInt(const QString enumKey, const QString type = "")
    {
        QString _enumKey = enumKey;
        _enumKey.replace(" " + type, "");
        _enumKey.replace(".", " ");
        std::string str
                = QString("SPO2_SWEEP_%1").arg(_enumKey.replace(" ", "_")).toUpper().toStdString();
        return metaSPO2_SWEEP_TYPE.keyToValue(str.c_str());
    }

    Q_INVOKABLE inline int spo2PrSourceToInt(const QString enumKey)
    {
        QString _enumKey = enumKey;
        std::string str = QString("SPO2_PRSOURCE_%1").arg(_enumKey.replace(" ", "_")).toStdString();
        return metaSPO2_PRSOURCE.keyToValue(str.c_str());
    }

    // TO LIST CONVERTER //

    //UI
    Q_INVOKABLE inline QStringList layoutToList()
    {
        QStringList keys;
        for (int key = 0; key < metaLAYOUT.keyCount(); key++) {
            keys.push_back(layoutToString(key));
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList themeToList()
    {
        QStringList keys;
        for (int key = 0; key < metaTHEME.keyCount(); key++) {
            keys.push_back(themeToString(key));
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList battetyNameToList()
    {
        QStringList keys;
        for (int key = 0; key < metaBATTERY.keyCount(); key++) {
            keys.push_back(battetyToString(key));
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList bigLayoutCountToList()
    {
        QStringList keys;
        for (int key = 0; key < metaBIG_LAYOUT_COUNT.keyCount(); key++) {
            keys.push_back(bigLayoutCountToString(key));
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList dockButtonStyleToList()
    {
        QStringList keys;
        for (int key = 0; key < metaDOCK_BUTTON_STYLE.keyCount(); key++) {
            keys.push_back(dockButtonStyleToString(key));
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList alarmLevelToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaALARM_LEVEL.keyCount(); key++) {
            keys.push_back(alarmLevelToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList pageNameToList()
    {
        QStringList keys;
        for (int key = 0; key < metaPAGE_NAME.keyCount(); key++) {
            keys.push_back(pageNameToString(key));
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList parameterNameToList()
    {
        QStringList keys;
        for (int key = 0; key < metaPARAMETER_NAME.keyCount(); key++) {
            keys.push_back(parameterNameToString(key));
        }
        return keys;
    }

    //PATIENT
    Q_INVOKABLE inline QStringList patientCategotyToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaPATIENT_MODE.keyCount(); key++) {
            keys.push_back(patientCategotyToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList patientGenderToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaPATIENT_GENDER.keyCount(); key++) {
            keys.push_back(patientGenderToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList patientBloodTypeToList()
    {
        QStringList keys;
        QString sizeKey = "-UM SIZE";
        for (int key = 0; key < metaPATIENT_BOOLDTYPE.keyCount(); key++) {
            keys.push_back(patientBloodTypeToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    //IBP
    Q_INVOKABLE inline QStringList ibpChannelTypeToList(const QString type = "")
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE %1";
        for (int key = 0; key < metaIBP_CHANNEL.keyCount(); key++) {
            keys.push_back(ibpChannelToString(key) + " " + type);
        }
        if (keys.contains(sizeKey.arg(type))) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList ibpLabelTypeToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaIBP_LABEL_TYPE.keyCount(); key++) {
            keys.push_back(ibpLabelTypeToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList ibpSweepTypeToList(const QString type = "")
    {
        QStringList keys;
        QString sizeKey = "NUM.SIZE %1";
        for (int key = 0; key < metaIBP_SWEEP_TYPE.keyCount(); key++) {
            keys.push_back(ibpSweepTypeToString(key) + " " + type);
        }
        if (keys.contains(sizeKey.arg(type))) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList ibpFilterTypeToList(const QString type = "")
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE %1";
        for (int key = 0; key < metaIBP_FILTER_TYPE.keyCount(); key++) {
            keys.push_back(ibpFilterTypeToString(key) + " " + type);
        }
        if (keys.contains(sizeKey.arg(type))) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList ibpUnitTypeToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaIBP_UNIT_TYPE.keyCount(); key++) {
            keys.push_back(ibpUnitTypeToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    //ECG
    Q_INVOKABLE inline QStringList ecgLeadTypeToList(int wire = EnumECG::ECG_WIRE_10)
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";

        switch (wire) {
        case EnumECG::ECG_WIRE_3:
            for (int key = 0; key < metaECG_LEAD_3_WIRE_TYPE.keyCount(); key++) {
                keys.push_back(ecgLead3TypeToString(key));
            }
            if (keys.contains(sizeKey)) {
                keys.removeLast();
            }
            return keys;

            break;
        case EnumECG::ECG_WIRE_5:
            for (int key = 0; key < metaECG_LEAD_5_WIRE_TYPE.keyCount(); key++) {
                keys.push_back(ecgLead5TypeToString(key));
            }
            if (keys.contains(sizeKey)) {
                keys.removeLast();
            }
            return keys;
            break;
        case EnumECG::ECG_WIRE_10:

            for (int key = 0; key < metaECG_LEAD_TYPE.keyCount(); key++) {
                keys.push_back(ecgLeadTypeToString(key));
            }
            if (keys.contains(sizeKey)) {
                keys.removeLast();
            }
            return keys;
            break;
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList ecgGainTypeToList(const QString type = "")
    {
        QStringList keys;
        QString sizeKey = "%1NUM.SIZE"; // to string fucntion repaced all space to dot
        QString specialValue = "%1AUTO";
        for (int key = 0; key < metaECG_GAIN_TYPE.keyCount(); key++) {
            keys.push_back(type + ecgGainTypeToString(key));
        }
        if (keys.contains(sizeKey.arg(type))) {
            keys.removeLast();
        }
        if (keys.contains(specialValue.arg(type))) {
            keys.replace(keys.indexOf(specialValue.arg(type)), specialValue.arg(""));
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList ecgSweepTypeToList(const QString type = "")
    {
        QStringList keys;
        QString sizeKey = "NUM.SIZE %1"; // to string fucntion repaced all space to dot
        for (int key = 0; key < metaECG_SWEEP_TYPE.keyCount(); key++) {
            keys.push_back(ecgSweepTypeToString(key) + " " + type);
        }
        if (keys.contains(sizeKey.arg(type))) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList ecgFilterTypeToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaECG_FILTER_TYPE.keyCount(); key++) {
            QString value = ecgFilterTypeToString(key);
            if (!value.isEmpty()) {
                keys.push_back(value);
            }
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList ecgAverageToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaECG_AVERAGE_TYPE.keyCount(); key++) {
            keys.push_back(ecgAverageToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList ecgHrSourceToList()
    {
        QStringList keys;

        for (int source = EnumECG::ECG_SOURCE_AUTO;
             source <= EnumECG::ECG_SOURCE_IBP2;
             ++source) {
            keys.push_back(ecgHrSourceToString(source));
        }

        return keys;
    }

    Q_INVOKABLE inline QStringList ecgWireTypeToList(bool isWire10)
    {
        QStringList keys;

            for (int key = 0; key < metaECG_WIRE_TYPE.keyCount() - 1; ++key) // حذف NUM_SIZE
            {
                if (!isWire10 && key == EnumECG::ECG_WIRE_10)
                    continue;

                keys << ecgWireTypeToString(key);
            }

            return keys;
    }

    Q_INVOKABLE inline QStringList ecgAsystoleTypeToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaECG_ASYSTOLE_DELAY.keyCount(); key++) {
            keys.push_back(ecgAsystoleTypeToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList ecgStPointToList()
    {
        QStringList keys;
        for (int key = 0; key < EnumECG::ECG_ST_POINT_NUM_SIZE; key++) {
            keys.push_back(ecgStPointToString(key));
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList nibpIntervalTypeToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaNIBP_INTERVL.keyCount(); key++) {
            keys.push_back(nibpIntervalTypeToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList nibpUnitTypeToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaNIBP_UNIT.keyCount(); key++) {
            keys.push_back(nibpUnitTypeToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList nibpPressureAdultToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaNIBP_INITIALPRESSURE_ADULT.keyCount(); key++) {
            keys.push_back(nibpPressureAdultToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList nibpPressureNeoToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaNIBP_INITIALPRESSURE_NEO.keyCount(); key++) {
            keys.push_back(nibpPressureNeoToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList nibpDisPlayFormatToList()
    {
        QStringList keys;
        QString sizeKey = "NUM-SIZE";
        for (int key = 0; key < metaNIBP_DISPLAYFORMAT.keyCount(); key++) {
            keys.push_back(nibpDisPlayFormatToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList nibpStartModeToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaNIBP_STARTMODE.keyCount(); key++) {
            keys.push_back(nibpStartModeToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList nibpVenipunctureToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaNIBP_VENIPUNCTURE.keyCount(); key++) {
            keys.push_back(nibpVenipunctureToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList nibpAutoTimeToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaNIBP_INTERVAL_AUTO_TIME.keyCount(); key++) {
            keys.push_back(nibpAutoTimeToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }
    Q_INVOKABLE inline QStringList nibpTimeoutToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaNIBP_TIMEOUT.keyCount(); key++) {
            keys.push_back(nibpTimeoutToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    // SPO2

    Q_INVOKABLE inline QStringList spo2AverageTimeToList()
    {
        QStringList keys;
        QString sizeKey = "NUM-SIZE";
        for (int key = 0; key < metaSPO2_AVERAGETIME.keyCount(); key++) {
            keys.push_back(spo2AverageTimeToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList spo2SensivityModeToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaSPO2_ALGORITHM_SENSIVITY.keyCount(); key++) {
            keys.push_back(spo2SensivityModeToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList spo2DisplayModeToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaSPO2_DISPLAYMODE.keyCount(); key++) {
            keys.push_back(spo2DisplayModeToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList spo2SweepTypeToList(const QString type = "")
    {
        QStringList keys;
        QString sizeKey = "NUM.SIZE %1";
        for (int key = 0; key < metaSPO2_SWEEP_TYPE.keyCount(); key++) {
            keys.push_back(spo2SweepTypeToString(key) + " " + type);
        }
        if (keys.contains(sizeKey.arg(type))) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList spo2PrSourceToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaSPO2_PRSOURCE.keyCount(); key++) {
            keys.push_back(spo2PrSourceToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    // RESP

    Q_INVOKABLE inline QStringList respLeadTypeToList()
    {
        QStringList keys;
        QString sizeKey = "NUM-SIZE";
        for (int key = 0; key < metaRESP_LEAD_TYPE.keyCount(); key++) {
            keys.push_back(respLeadTypeToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList respGainTypeToList(const QString type = "")
    {
        QStringList keys;
        QString sizeKey = "%1NUM.SIZE"; // to string fucntion repaced all space to dot
        QString specialValue = "%1AUTO";
        for (int key = 0; key < metaRESP_GAIN_TYPE.keyCount(); key++) {
            keys.push_back(type + respGainTypeToString(key));
        }
        if (keys.contains(sizeKey.arg(type))) {
            keys.removeLast();
        }
        if (keys.contains(specialValue.arg(type))) {
            keys.replace(keys.indexOf(specialValue.arg(type)), specialValue.arg(""));
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList respSweepTypeToList(const QString type = "")
    {
        QStringList keys;
        QString sizeKey = "NUM.SIZE %1"; // to string fucntion repaced all space to dot
        for (int key = 0; key < metaRESP_SWEEP_TYPE.keyCount(); key++) {
            keys.push_back(respSweepTypeToString(key) + " " + type);
        }
        if (keys.contains(sizeKey.arg(type))) {
            keys.removeLast();
        }
        return keys;
    }

    //TEMP

    Q_INVOKABLE inline QStringList tempT1TypeToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaTEMP_T1_LABEL.keyCount(); key++) {
            keys.push_back(tempT1TypeToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList tempT2TypeToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaTEMP_T2_LABEL.keyCount(); key++) {
            keys.push_back(tempT2TypeToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList tempUnitTypeToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaTEMP_UNIT_TYPE.keyCount(); key++) {
            keys.push_back(tempUnitTypeToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QStringList tempDisplayModeToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaTEMP_DISPLAYMODE.keyCount(); key++) {
            keys.push_back(tempDisplayModeToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE QString ibpPressureText(double pressureMmHg, int unit) const
    {
        return QString::number(
            IbpPressure::fromMmHg(pressureMmHg, unit),
            'f',
            IbpPressure::decimals(unit));
    }

    Q_INVOKABLE QString ibpPressureUnitText(int unit) const
    {
        switch (unit) {
        case EnumIBP::IBP_UNIT_KPa:
            return QStringLiteral("kPa");

        case EnumIBP::IBP_UNIT_cmH2O:
            return QStringLiteral("cmH2O");

        default:
            return QStringLiteral("mmHg");
        }
    }
    // DATA CONVERTER

    Q_INVOKABLE inline QVariant unitPressureConvert(int baseUnit, int unit, QVariant value)
    {
        switch (baseUnit) {
        case EnumIBP::IBP_UNIT_mmHg://EnumNIBP::NIBP_UNIT_mmHg:
            if (unit == EnumIBP::IBP_UNIT_cmH2O) {
                return qFloor(value.toInt() * 1.36);
            } else if (unit == EnumIBP::IBP_UNIT_KPa) {
                return Utilits::qFRound(value.toDouble() / 7.501);
            }
            break;

        case EnumIBP::IBP_UNIT_cmH2O:
            if (unit == EnumIBP::IBP_UNIT_mmHg) {
                return Utilits::qFRound(value.toInt() / 1.36, 0);
            } else if (unit == EnumIBP::IBP_UNIT_KPa) {
                return Utilits::qFRound(value.toInt() / 10.197);
            }
            break;

        case EnumIBP::IBP_UNIT_KPa:
            if (unit == EnumIBP::IBP_UNIT_mmHg) {
                return Utilits::qFRound(value.toDouble() * 7.501, 0);
            } else if (unit == EnumIBP::IBP_UNIT_cmH2O) {
                return Utilits::qFRound(value.toDouble() * 10.197, 0);
            }
            break;
        }
        return value;
    }

    Q_INVOKABLE inline QVariant unitTempConvert(int unit, QVariant value)
    {
        if (unit == EnumTEMP::TEMP_UNIT_TYPE::TEMP_UNIT_F) {
            return (value.toDouble() * 9 / 5) + 32;
        }
        return value;
    }
    //GAS
    Q_INVOKABLE inline QString gasProductToString(const int enumValue)
    {
        return QString(metaGAS_PRODUCT.valueToKey(enumValue))
                .replace("GAS_", "")
                .replace("_", " ");
    }
    Q_INVOKABLE inline QVariant gasProductToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaGAS_PRODUCT.keyCount(); key++) {
            keys.push_back(gasProductToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QString gasUnitToString(const int enumValue)
    {
        return QString(metaGAS_UNIT.valueToKey(enumValue))
                .replace("GAS_UNIT_", "")
                .replace("_", " ");
    }
    Q_INVOKABLE inline QVariant gasUnitToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaGAS_UNIT.keyCount(); key++) {
            keys.push_back(gasUnitToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QString gasWaveformToString(const int enumValue)
    {
        return QString(metaGAS_WAVEFORM.valueToKey(enumValue))
                .replace("GAS_WAVEFORM_", "")
                .replace("_", " ");
    }
    Q_INVOKABLE inline QVariant gasWaveformToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaGAS_WAVEFORM.keyCount(); key++) {
            keys.push_back(gasWaveformToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QString gasScale_VToString(const int enumValue)
    {
        return QString(metaGAS_SCALE_V.valueToKey(enumValue))
                .replace("GAS_SCALE_V_", "")
                .replace("_", " ");
    }
    Q_INVOKABLE inline QVariant gasScale_VToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaGAS_SCALE_V.keyCount(); key++) {
            keys.push_back(gasScale_VToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }
    Q_INVOKABLE inline QString gasScale_mmHgToString(const int enumValue)
    {
        return QString(metaGAS_SCALE_mmHg.valueToKey(enumValue))
                .replace("GAS_SCALE_mmHg_", "")
                .replace("_", " ");
    }
    Q_INVOKABLE inline QVariant gasScale_mmHgToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaGAS_SCALE_mmHg.keyCount(); key++) {
            keys.push_back(gasScale_mmHgToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }
    Q_INVOKABLE inline QString gasScale_KPaToString(const int enumValue)
    {
        return QString(metaGAS_SCALE_KPa.valueToKey(enumValue))
                .replace("GAS_SCALE_KPa_", "")
                .replace("_", " ");
    }
    Q_INVOKABLE inline QVariant gasScale_KPaToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaGAS_SCALE_KPa.keyCount(); key++) {
            keys.push_back(gasScale_KPaToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QString gasSweepToString(const int enumValue)
    {
        return QString(metaGAS_SWEEP.valueToKey(enumValue))
                .replace("GAS_SWEEP_", "")
                .replace("_", " ")
                .replace(" ", ".");
    }
    Q_INVOKABLE inline QVariant gasSweepToList()
    {
        QStringList keys;
        QString sizeKey = "NUM.SIZE";
        for (int key = 0; key < metaGAS_SWEEP.keyCount(); key++) {
            keys.push_back(gasSweepToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QString gasCo2UnitToString(const int enumValue)
    {
        if (enumValue == EnumGAS::GAS_CO2_UNIT_V)
            return QStringLiteral("%V");

        return QString(metaGAS_CO2_UNIT.valueToKey(enumValue))
                .replace("GAS_CO2_UNIT_", "")
                .replace("_", " ");
    }
    Q_INVOKABLE inline QVariant gasCo2UnitToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaGAS_CO2_UNIT.keyCount(); key++) {
            keys.push_back(gasCo2UnitToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QString gasSensorModeToString(const int enumValue)
    {
        return QString(metaGAS_SENSOR_MODE.valueToKey(enumValue))
                .replace("GAS_SENSOR_MODE_", "")
                .replace("_", " ");
    }
    Q_INVOKABLE inline QVariant gasSensorModeToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaGAS_SENSOR_MODE.keyCount(); key++) {
            keys.push_back(gasSensorModeToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

    Q_INVOKABLE inline QString gasAgentToString(const int enumValue)
    {
        return QString(metaGAS_AGENT_ID.valueToKey(enumValue))
                .replace("GAS_AGENT_ID_", "")
                .replace("_", " ");
    }
    Q_INVOKABLE inline QVariant gasAgentToList()
    {
        QStringList keys;
        QString sizeKey = "NUM SIZE";
        for (int key = 0; key < metaGAS_AGENT_ID.keyCount(); key++) {
            keys.push_back(gasAgentToString(key));
        }
        if (keys.contains(sizeKey)) {
            keys.removeLast();
        }
        return keys;
    }

};

#endif // QCONVERTER_H
