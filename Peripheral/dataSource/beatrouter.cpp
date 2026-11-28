#include "beatrouter.h"

#include <QDebug>

namespace
{

const char *sourceName(int source)
{
    switch (source)
    {
    case EnumECG::ECG_SOURCE_AUTO:
        return "AUTO";

    case EnumECG::ECG_SOURCE_ECG:
        return "ECG";

    case EnumECG::ECG_SOURCE_SPO2:
        return "SPO2";

    case EnumECG::ECG_SOURCE_IBP1:
        return "IBP1";

    case EnumECG::ECG_SOURCE_IBP2:
        return "IBP2";

    case EnumECG::ECG_SOURCE_IBP3:
        return "IBP3";

    case EnumECG::ECG_SOURCE_IBP4:
        return "IBP4";

    default:
        return "UNKNOWN";
    }
}

}

BeatRouter::BeatRouter(QObject *parent)
    : QObject(parent)
{
}

void BeatRouter::getEcgSetting(RepEcgSetting value)
{
    /*
     * تنظیمات اولیه‌ای که CU هنگام راه‌اندازی می‌فرستد ممکن است
     * timestamp صفر داشته باشد. بنابراین اینجا timestamp را رد نمی‌کنیم.
     */
    m_hrSource = value.source();

//    qInfo() << "[BEAT_ROUTER][HR_SOURCE]"
//            << sourceName(m_hrSource);
}

void BeatRouter::getEcgParamResult(RepEcgParamResult value)
{
    m_ecgValid =
            value.heartRate() != ECG_INVALID_NUMBER;
}

void BeatRouter::getSpO2ParamResult(RepSpO2ParamResult value)
{
    /*
     * طبق تعریف پروژه، مقدار صفر برای SpO2 نامعتبر است.
     */
    m_spo2Valid =
            value.spo2() != SPO2_INVALID_NUMBER;
}

void BeatRouter::getIbp1ParamResult(RepIbpParamResult value)
{
    const int pulseRate = value.rtoR();

    m_ibp1Valid =
            pulseRate != IBP_INVALID_NUMBER &&
            pulseRate != IBP_BLANK_NUMBER;
}

void BeatRouter::getIbp2ParamResult(RepIbpParamResult value)
{
    const int pulseRate = value.rtoR();

    m_ibp2Valid =
            pulseRate != IBP_INVALID_NUMBER &&
            pulseRate != IBP_BLANK_NUMBER;
}

bool BeatRouter::isSelectedSource(int source) const
{
    /*
     * در حالت دستی، رفتار قبلی بدون تغییر باقی می‌ماند.
     */
    if (m_hrSource != EnumECG::ECG_SOURCE_AUTO)
        return source == m_hrSource;

    /*
     * اولویت انتخاب در حالت AUTO:
     *
     * ECG -> SpO2 -> IBP1 -> IBP2
     */
    if (m_ecgValid)
        return source == EnumECG::ECG_SOURCE_ECG;

    if (m_spo2Valid)
        return source == EnumECG::ECG_SOURCE_SPO2;

    if (m_ibp1Valid)
        return source == EnumECG::ECG_SOURCE_IBP1;

    if (m_ibp2Valid)
        return source == EnumECG::ECG_SOURCE_IBP2;

    /*
     * هیچ منبع معتبری وجود ندارد؛ هیچ ضربانی پخش نشود.
     */
    return false;
}

void BeatRouter::getHeartBeat(RepHeartBeat value)
{
    /*
     * مقدار اولیه‌ی PROP نباید به‌عنوان ضربان پخش شود.
     */
    if (value.counter() <= 0)
        return;

    if (!isSelectedSource(value.source()))
        return;

//    qInfo() << "[BEAT_ROUTER][ACCEPT]"
//            << "source=" << sourceName(value.source())
//            << "timestamp=" << value.timestamp()
//            << "counter=" << value.counter();

    Q_EMIT sendOutHeartBeat(value);
}

void BeatRouter::resetValidity()
{
    m_ecgValid = false;
    m_spo2Valid = false;
    m_ibp1Valid = false;
    m_ibp2Valid = false;
}
