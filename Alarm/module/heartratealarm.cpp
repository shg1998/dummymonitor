#include "heartratealarm.h"

#include <QDateTime>

#include "enumeration/ealarm.h"
#include "enumeration/eecg.h"
#include "types.h"

using namespace EnumALARM;

static_assert(
    int(EnumECG::ECG_SOURCE_AUTO) == HeartRateSelection::Auto &&
    int(EnumECG::ECG_SOURCE_ECG) == HeartRateSelection::Ecg &&
    int(EnumECG::ECG_SOURCE_SPO2) == HeartRateSelection::Spo2 &&
    int(EnumECG::ECG_SOURCE_IBP1) == HeartRateSelection::Ibp1 &&
    int(EnumECG::ECG_SOURCE_IBP2) == HeartRateSelection::Ibp2,
    "Source mapping"
);

static_assert(
    ECG_INVALID_NUMBER == -1 &&
    SPO2_INVALID_NUMBER == 0 &&
    IBP_INVALID_NUMBER == 9998 &&
    IBP_BLANK_NUMBER == 9999,
    "Sentinel mapping"
);

void HeartRateAlarm::getSourceSetting(RepEcgSetting value)
{
    source = value.source();
    sourceReady = true;

    evaluate();
}

void HeartRateAlarm::getAlarmSetting(RepAlarmEcgSetting value)
{
    enabled = value.enable().value(
        ALARM_ECG_ITEM_SETTING_HR_PR
    );

    level = value.level().value(
        ALARM_ECG_ITEM_SETTING_HR_PR
    );

    lowLimit = value.bradyRate();
    highLimit = value.tachyRate();

    settingsReady = true;

    evaluate();
}

void HeartRateAlarm::getSpo2Rate(RepRainbow value)
{
    spo2Rate = value.pr();

    evaluate();
}

void HeartRateAlarm::getIbp1Rate(RepIbpParamResult value)
{
    ibp1Rate = value.rtoR();

    evaluate();
}

void HeartRateAlarm::getIbp2Rate(RepIbpParamResult value)
{
    ibp2Rate = value.rtoR();

    evaluate();
}

void HeartRateAlarm::getEcgCandidates(
    int rate,
    output high,
    output low)
{
    ecgRate = rate;

    ecgHigh = high;
    ecgLow = low;

    evaluate();
}

void HeartRateAlarm::resetRates()
{
    ecgRate = -1;
    spo2Rate = 0;
    ibp1Rate = 9998;
    ibp2Rate = 9998;

    ecgHigh = output{};
    ecgLow = output{};

    sourceReady = false;
    settingsReady = false;

    evaluate();
}

void HeartRateAlarm::evaluate()
{
    output high;
    output low;

    const auto selected = HeartRateSelection::select(
        source,
        ecgRate,
        spo2Rate,
        ibp1Rate,
        ibp2Rate
    );

    if (sourceReady && settingsReady && selected.valid) {
        if (selected.source == HeartRateSelection::Ecg) {
            // Preserve the existing ECG decision:
            // Extreme, Tachy/Brady, then ordinary HR alarms.
            high = ecgHigh;
            low = ecgLow;
        }
        else if (enabled) {
            // PR sources never use ECG or ARR candidates.
            output o;

            o.alarmEndTime =
                QDateTime::currentDateTime().toString(
                    "dd.MM.yyyy hh:mm:ss"
                );

            o.alarmLevel = level;
            o.alarmParameterValue = selected.value;
            o.alarmParameterLimHigh = highLimit;
            o.alarmParameterLimLow = lowLimit;

            if (selected.value > highLimit) {
                o.physioAlarmSituation = ALARM_SITUATION_HIGH;
                o.alarmMsg = "PR HIGH";

                high = o;
            }

            if (selected.value < lowLimit) {
                o.physioAlarmSituation = ALARM_SITUATION_LOW;
                o.alarmMsg = "PR LOW";

                low = o;
            }
        }
    }

    Q_EMIT sendRateAlarmBoard(
        ECG_PHYS_HR_HIGH,
        high
    );

    Q_EMIT sendRateAlarmBoard(
        ECG_PHYS_HR_LOW,
        low
    );
}
