#include "dsecg.h"
#include <QScreen>
#include <enumeration/eecg.h>
#include <enumeration/eui.h>

using namespace EnumECG;
using namespace EnumUI;
using namespace std::chrono;

DSEcg::DSEcg(QObject *parent)
    : QObject(parent)

{

    m_stTimer.setInterval(5000);

    connect(&m_stTimer, &QTimer::timeout, this, [this]() {
        emit stDataUpdated(m_lastStBeatTemplate.value(m_stCurrentLead));
    });

    m_stCurrentLead=0;
}
void DSEcg::getEcgSetting(RepEcgSetting value)
{
    m_ecgSetting = value;
    emit_ecgSetting();
}

void DSEcg::getEcgResult(RepEcgResult value)
{
    emit ecgResultChanged(value);
}

void DSEcg::getEcgResultParam(RepEcgParamResult value)
{
    m_EcgParamResult = value;

    int currentSetting = ecgSetting().lead();
    const bool canlearn = value.leadOff().value(currentSetting);
    setCanRelearn(canlearn);
    Q_EMIT ecgParamResultChanged(value);



    const QMap<int, float> &maps = value.stValue();
    QVariantList _stValue;

    for (auto it = maps.constBegin(); it != maps.constEnd(); ++it) {
        int key = it.key();
        float mapValue = it.value();
        _stValue.insert(key, QVariant::fromValue(mapValue));
    }

    setStValue(_stValue);


    const QMap<int, int> &mapsarr = value.arrPerMinValue();
    QMap<QString, QVariant> arrPerMinValue;
    for (auto it = mapsarr.constBegin(); it != mapsarr.constEnd(); ++it) {
        int key = it.key();
        QString _key = QMetaEnum::fromType<ECG_ARR_PER_MIN_VALUE>().valueToKey(key);
        arrPerMinValue.insert(_key, QVariant::fromValue(it.value()));
    }
    setArrPerMinValue(arrPerMinValue);



    m_lastStBeatTemplate = value.stBeatTemplate();

    const bool leadOff = value.leadOff().value(m_stCurrentLead);

    if (leadOff && !m_canRelearn) {
        // ارسال مداوم (در هر بار فراخوانی getEcgResultParam)
        if (m_stTimer.isActive())
            m_stTimer.stop();

        emit stDataUpdated(m_lastStBeatTemplate.value(m_stCurrentLead));
    } else {
        // ارسال هر 5 ثانیه
        if (!m_stTimer.isActive())
            m_stTimer.start();
    }
}

void DSEcg::getECGFlagData(RepEcgFlag value)
{
    // qDebug()<<"RepEcgFlag"<<value.isWire10 ();

    _isWire10 = value.isWire10 ();
}

bool DSEcg::canRelearn() const
{
    return m_canRelearn;
}

void DSEcg::setCanRelearn(bool newCanRelearn)
{
    if (m_canRelearn == newCanRelearn)
        return;
    m_canRelearn = newCanRelearn;
    emit canRelearnChanged(m_canRelearn);
}

QMap<QString, QVariant> DSEcg::arrPerMinValue() const
{
    return m_arrPerMinValue;
}

void DSEcg::setArrPerMinValue(const QMap<QString, QVariant> &newArrPerMinValue)
{
    if (m_arrPerMinValue == newArrPerMinValue)
        return;
    m_arrPerMinValue = newArrPerMinValue;
    emit ArrPerMinValueChanged();
}

QVariantList DSEcg::stValue() const
{
    return m_stValue;
}

void DSEcg::setStValue(const QVariantList &newStValue)
{
    m_stValue = newStValue;
    emit stValueChanged();
}

bool DSEcg::isWire10()
{
    return _isWire10;
}

void DSEcg::updateParam()
{
    Q_EMIT ecgParamResultChanged(m_EcgParamResult);
}
