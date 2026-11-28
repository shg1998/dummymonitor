#include "ecg.h"

Ecg::Ecg(QObject *parent)
{

    _ECG.Signal.resize (12);

}

void Ecg::getEcgResult(RepEcgResult value)
{
    // qDebug() <<"RepEcgResult";
    const QVector<QVector<ECG_DATA_TYPE>> &signal = value.ecgSignal();
    if (signal.isEmpty())
        return;

    // some builds only deliver the first 7 leads, so never index beyond what was received
    const int count = qMin(int(signal.size()), int(ECG_LEAD_NUM_SIZE));
    bool hasData = false;
    for (int i = 0; i < count; i++) {
        if (!signal.at(i).isEmpty()) {
            _ECG.Signal[i].append(signal.at(i));
            hasData = true;
        }
    }

    if (hasData)
        getSMN_ECG(_ECG);

    for (qint16 i=0;i<ECG_LEAD_NUM_SIZE ;i++) {
        _ECG.Signal[i].clear();
    }
}
void Ecg::getEcgResultParam(RepEcgParamResult value)
{
    // qDebug() <<"RepEcgParamResult"<<thread()->currentThreadId();
    value.heartRate()>0?_ECG.heartRate = value.heartRate():_ECG.heartRate=0;

    // PVC per minute (255 = invalid)
    const int pvcPerMin = value.arrPerMinValue().value(ECG_ARR_PER_MIN_VALUE_PVC, -1);
    _ECG.pvc = (pvcPerMin >= 0 && pvcPerMin < 254) ? pvcPerMin : 255;

    // ST of every lead in 1/100 mV, in the order of the signal buffers (ECG_LEAD_TYPE). 9999 = invalid
    QVector<int> st(ECG_LEAD_NUM_SIZE, 9999);
    const QMap<int, float> stMap = value.stValue();
    for (int i = 0; i < ECG_LEAD_NUM_SIZE; ++i) {
        const float v = stMap.value(i, 9999.0f);
        if (v < 100.0f && v > -100.0f)
            st[i] = qBound(-300, qRound(v * 100.0f), 300);
    }
    _ECG.stValue = st;

}

void Ecg::getECGSettingData(RepEcgSetting value)
{
    // qDebug() <<"RepEcgSetting";

    _ECG.gain = value.gain ();
    switch (value.lead ()) {
    case ECG_LEAD_I:
        _ECG.lead = SMN_ECGLEAD_I;
        break;
    case ECG_LEAD_II:
        _ECG.lead = SMN_ECGLEAD_II;
        break;
    case ECG_LEAD_III:
        _ECG.lead = SMN_ECGLEAD_III;
        break;
    case ECG_LEAD_aVR:
        _ECG.lead = SMN_ECGLEAD_AVR;
        break;
    case ECG_LEAD_aVL:
        _ECG.lead = SMN_ECGLEAD_AVL;
        break;
    case ECG_LEAD_aVF:
        _ECG.lead = SMN_ECGLEAD_AVF;
        break;
    case ECG_LEAD_V1:
        _ECG.lead = SMN_ECGLEAD_V1;
        break;
    case ECG_LEAD_V2:
        _ECG.lead = SMN_ECGLEAD_V2;
        break;
    case ECG_LEAD_V3:
        _ECG.lead = SMN_ECGLEAD_V3;
        break;
    case ECG_LEAD_V4:
        _ECG.lead = SMN_ECGLEAD_V4;
        break;
    case ECG_LEAD_V5:
        _ECG.lead = SMN_ECGLEAD_V5;
        break;
    case ECG_LEAD_V6:
        _ECG.lead = SMN_ECGLEAD_V6;
        break;
    }
    _ECG.filter = value.filter ();
    _ECG.wire = value.wire ();
    _ECG.sweep = value.sweep ();

}

