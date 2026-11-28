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

    connect(&m_stTimer, &QTimer::timeout, this, &DSEcg::emitStData);

    m_stCurrentLead=0;
    m_stIsoShift = -80;
    m_stJShift   = 50;
    m_stStShift  = 110;
    m_resultIsoShift = m_stIsoShift;
    m_resultJShift   = m_stJShift;
    m_resultStShift  = m_stStShift;

    // show template of new lead without waiting for next timer tick
    connect(this, &DSEcg::stCurrentLeadChanged, this, &DSEcg::requestStData);

    // ST lead must stay valid for wire type (e.g. V of 5 wire does not exist in 3 wire)
    connect(this, &DSEcg::ecgSettingChanged, this, &DSEcg::syncStCurrentLead);

    // relearn (Relearn button / wire type change) resets algorithm in every cycle while it is active:
    // clear it after it reached the algorithm, even if learningEcg did not change (already learning)
    m_relearnTimer.setSingleShot(true);
    m_relearnTimer.setInterval(1500);
    connect(this, &DSEcg::ecgSettingChanged, this, [this]() {
        if (m_ecgSetting.relearn() == ECG_RELEARN_ACTIVE && !m_relearnTimer.isActive())
            m_relearnTimer.start();
    });
    connect(&m_relearnTimer, &QTimer::timeout, this, [this]() {
        if (m_ecgSetting.relearn() != ECG_RELEARN_ACTIVE)
            return;
        m_ecgSetting.setRelearn(ECG_RELEARN_DEACTIVE);
        emit_ecgSetting();
    });
}

void DSEcg::syncStCurrentLead()
{
    // wire type changed: templates of old wire are not valid (algorithm relearns),
    // show default lead with flat template until new template is received
    if (m_ecgSetting.wire() != m_stWire) {
        m_stWire = m_ecgSetting.wire();
        for (QVector<int> &beat : m_lastStBeatTemplate)
            beat.fill(0);
        if (m_stCurrentLead != m_ecgSetting.lead())
            setStCurrentLead(m_ecgSetting.lead());     // requests ST data
        else
            requestStData();
        return;
    }

    int leadCount = ECG_LEAD_NUM_SIZE;
    switch (m_ecgSetting.wire()) {
    case ECG_WIRE_3:
        // 3 wire analyzes just the selected lead (st_lead combo is disabled)
        setStCurrentLead(m_ecgSetting.lead());
        return;
    case ECG_WIRE_5:
        leadCount = ECG_LEAD_5WIRE_NUM_SIZE;
        break;
    default:
        break;
    }

    if (m_stCurrentLead < 0 || m_stCurrentLead >= leadCount)
        setStCurrentLead(m_ecgSetting.lead());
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



    // keep last valid template of each lead (algorithm may clear template transiently),
    // flat template is shown only when algorithm is learning (relearn/reset), ST analysis is off or lead is off
    const QVector<QVector<int>> &beats = value.stBeatTemplate();
    const bool stCleared = value.learningEcg() || !m_ecgSetting.stAnalyze();
    m_lastStBeatTemplate.resize(beats.size());
    for (int lead = 0; lead < beats.size(); ++lead) {
        if (stCleared || value.leadOff().value(lead) || !isStTemplateFlat(beats.at(lead)))
            m_lastStBeatTemplate[lead] = beats.at(lead);
    }

    // applied ISO/J/ST points come from algorithm:
    // manual: show immediately (user adjust), auto adjust: show with new template shape (every 5 sec)
    m_resultIsoShift = value.isoShift();
    m_resultJShift   = value.jShift();
    m_resultStShift  = value.stShift();
    if (!m_ecgSetting.stAdjust())
        applyStShifts();

    const bool leadOff = value.leadOff().value(m_stCurrentLead);
    const bool stFlat = isStTemplateFlat(m_lastStBeatTemplate.value(m_stCurrentLead));

    if (leadOff && !m_canRelearn) {
        // ارسال مداوم (در هر بار فراخوانی getEcgResultParam)
        if (m_stTimer.isActive())
            m_stTimer.stop();

        emitStData();
    } else if (stFlat != m_stTemplateFlat) {
        // template cleared by algorithm (relearn/reset) or first template after it: send immediately
        emitStData();
        m_stTimer.start();
    } else {
        // ارسال هر 5 ثانیه
        if (!m_stTimer.isActive())
            m_stTimer.start();
    }

    m_stTemplateFlat = stFlat;
}

void DSEcg::requestStData()
{
    m_stTemplateFlat = isStTemplateFlat(m_lastStBeatTemplate.value(m_stCurrentLead));
    emitStData();
}

void DSEcg::emitStData()
{
    applyStShifts();
    emit stDataUpdated(m_lastStBeatTemplate.value(m_stCurrentLead));
}

void DSEcg::applyStShifts()
{
    setStIsoShift(m_resultIsoShift);
    setStJShift(m_resultJShift);
    setStStShift(m_resultStShift);
}

bool DSEcg::isStTemplateFlat(const QVector<int> &beat)
{
    for (int sample : beat) {
        if (sample != 0)
            return false;
    }
    return true;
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
void DSEcg::getHeartBeat(RepHeartBeat value)
{
    Q_EMIT heartBeatChanged(value);
}
