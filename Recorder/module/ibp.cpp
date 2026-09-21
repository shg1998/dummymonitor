#include "ibp.h"

Ibp::Ibp(QObject *parent) : QObject(parent) {
    _hist1.resize(MAX_HIST);
    _hist2.resize(MAX_HIST);
}

void Ibp::getIBP1Result(RepIbpSignalResult value)
{
    const QVector<quint8> raw = value.ibpData ();
    QVector<ECG_DATA_TYPE> samples(raw.size());
    for (int i = 0; i < raw.size(); ++i)
        samples[i] = static_cast<ECG_DATA_TYPE>(raw[i]);

    pushHistory(_hist1, _histWriteIdx1, _histCount1, samples);
    emit newIBP1WaveData(samples);
}

void Ibp::getIBP2Result(RepIbpSignalResult value)
{
    const QVector<quint8> raw = value.ibpData ();
    QVector<ECG_DATA_TYPE> samples(raw.size());
    for (int i = 0; i < raw.size(); ++i)
        samples[i] = static_cast<ECG_DATA_TYPE>(raw[i]);

    pushHistory(_hist2, _histWriteIdx2, _histCount2, samples);
    emit newIBP2WaveData(samples);
}

void Ibp::getIBP1ParamResult(RepIbpParamResult value)
{
    _lastIBP1ParamResult = value;
}

void Ibp::getIBP2ParamResult(RepIbpParamResult value)
{
    _lastIBP2ParamResult = value;
}

void Ibp::getIBP1SettingData(RepIbpSetting value) { Q_UNUSED(value); }
void Ibp::getIBP2SettingData(RepIbpSetting value) { Q_UNUSED(value); }

RepIbpParamResult Ibp::lastIBP1ParamResult() const { return _lastIBP1ParamResult; }
RepIbpParamResult Ibp::lastIBP2ParamResult() const { return _lastIBP2ParamResult; }

void Ibp::pushHistory(QVector<ECG_DATA_TYPE> &hist, int &writeIdx, int &count,
                      const QVector<ECG_DATA_TYPE> &samples)
{
    for (auto s : samples) {
        hist[writeIdx] = s;
        writeIdx = (writeIdx + 1) % MAX_HIST;
    }
    count = qMin(count + samples.size(), MAX_HIST);
}

QVector<ECG_DATA_TYPE> Ibp::getRecentHistory(const QVector<ECG_DATA_TYPE> &hist,
                                             int writeIdx, int count, int maxSamples) const
{
    int n = qMin(maxSamples, count);
    QVector<ECG_DATA_TYPE> result(n);
    int start = (writeIdx - n + MAX_HIST) % MAX_HIST;
    for (int i = 0; i < n; ++i)
        result[i] = hist[(start + i) % MAX_HIST];
    return result;
}

QVector<ECG_DATA_TYPE> Ibp::getRecentHistoryIBP1(int maxSamples) const
{
    return getRecentHistory(_hist1, _histWriteIdx1, _histCount1, maxSamples);
}

QVector<ECG_DATA_TYPE> Ibp::getRecentHistoryIBP2(int maxSamples) const
{
    return getRecentHistory(_hist2, _histWriteIdx2, _histCount2, maxSamples);
}
