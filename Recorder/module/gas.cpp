#include "gas.h"

Gas::Gas(QObject *parent)
    : QObject{parent}
{
    _hist.resize(MAX_HIST);
}


void Gas::getGasResult(RepGasResult value)
{
    const QVector<Gas_DATA_TYPE> raw = value.Data();
    QVector<Gas_DATA_TYPE> samples(raw.size());
    for (int i = 0; i < raw.size(); ++i)
        samples[i] = static_cast<Gas_DATA_TYPE>(raw[i]);

    pushHistory(samples);

    emit newGasWaveData(samples);
}


void Gas::getGasParamData(RepGasParamResult value){
    _lastGasParamResult = value;
}

RepGasParamResult Gas::lastGasParamResult() const { return _lastGasParamResult; }

void Gas::pushHistory(const QVector<Gas_DATA_TYPE> &samples)
{
    for (auto s : samples) {
        _hist[_histWriteIdx] = s;
        _histWriteIdx = (_histWriteIdx + 1) % MAX_HIST;
    }
    _histCount = qMin(_histCount + samples.size(), MAX_HIST);
}

QVector<Gas_DATA_TYPE> Gas::getRecentHistory(int maxSamples) const
{
    int n = qMin(maxSamples, _histCount);
    QVector<Gas_DATA_TYPE> result(n);
    int start = (_histWriteIdx - n + MAX_HIST) % MAX_HIST;
    for (int i = 0; i < n; ++i)
        result[i] = _hist[(start + i) % MAX_HIST];
    return result;
}

QVector<Gas_DATA_TYPE> Gas::getRecentHistoryGas(int maxSamples) const
{
    return getRecentHistory(maxSamples);
}
