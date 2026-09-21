#include "spo2.h"

Spo2::Spo2(QObject *parent)
    : QObject{parent}
{
    _hist.resize(MAX_HIST);
}

void Spo2::getSpo2Result(RepSpO2Result value)
{
    const QVector<quint8> raw = value.signalData();
    QVector<SPO2_DATA_TYPE> samples(raw.size());
    for (int i = 0; i < raw.size(); ++i)
        samples[i] = static_cast<SPO2_DATA_TYPE>(raw[i]);

    pushHistory(samples);

    emit newSpO2WaveData(samples);
}

void Spo2::getSpo2ResultParam(RepSpO2ParamResult value)
{
    _lastSpO2ParamResult = value;
}

void Spo2::getSpo2SettingData(RepSpo2Setting value)
{
    Q_UNUSED(value);
}

RepSpO2ParamResult Spo2::lastSpO2ParamResult() const
{
    return _lastSpO2ParamResult;
}

void Spo2::pushHistory(const QVector<ECG_DATA_TYPE> &samples)
{
    for (auto s : samples) {
        _hist[_histWriteIdx] = s;
        _histWriteIdx = (_histWriteIdx + 1) % MAX_HIST;
    }
    _histCount = qMin(_histCount + samples.size(), MAX_HIST);
}

QVector<ECG_DATA_TYPE> Spo2::getRecentHistory(int maxSamples) const
{
    int n = qMin(maxSamples, _histCount);
    QVector<ECG_DATA_TYPE> result(n);
    int start = (_histWriteIdx - n + MAX_HIST) % MAX_HIST;
    for (int i = 0; i < n; ++i)
        result[i] = _hist[(start + i) % MAX_HIST];
    return result;
}

QVector<ECG_DATA_TYPE> Spo2::getRecentHistorySpO2(int maxSamples) const
{
    return getRecentHistory(maxSamples);
}
