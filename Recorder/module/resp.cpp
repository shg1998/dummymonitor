#include "resp.h"

Resp::Resp(QObject *parent)
    : QObject{parent}
{
    _hist.resize(MAX_HIST);
}

void Resp::getResp(RepRespResult value)
{
    _lastRespParamResult = value;

    // تبدیل RESP_DATA_TYPE به ECG_DATA_TYPE
    const QVector<RESP_DATA_TYPE> raw = value.respData();
    QVector<ECG_DATA_TYPE> samples(raw.size());
    for (int i = 0; i < raw.size(); ++i)
        samples[i] = static_cast<ECG_DATA_TYPE>(raw[i]);

    pushHistory(samples);
    emit newRespWaveData(samples);
}

void Resp::getRespSetting(RepRespSetting value)
{
    Q_UNUSED(value);
}

RepRespResult Resp::lastRespResult() const
{
    return _lastRespParamResult;
}

void Resp::pushHistory(const QVector<ECG_DATA_TYPE> &samples)
{
    for (auto s : samples) {
        _hist[_histWriteIdx] = s;
        _histWriteIdx = (_histWriteIdx + 1) % MAX_HIST;
    }
    _histCount = qMin(_histCount + samples.size(), MAX_HIST);
}

QVector<ECG_DATA_TYPE> Resp::getRecentHistoryResp(int maxSamples) const
{
    int n = qMin(maxSamples, _histCount);
    QVector<ECG_DATA_TYPE> result(n);
    int start = (_histWriteIdx - n + MAX_HIST) % MAX_HIST;
    for (int i = 0; i < n; ++i)
        result[i] = _hist[(start + i) % MAX_HIST];
    return result;
}
