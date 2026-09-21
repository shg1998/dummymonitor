#include "ecg.h"

Ecg::Ecg(QObject *parent)
    : QObject{parent}
{
    for(int i=0; i<12; i++) {
        _histBuf[i].resize(MAX_HISTORY_SAMPLES);
    }
}

void Ecg::getEcgResult(RepEcgResult value)
{
    if(value.timestamp() > 0){

        if (!value.ecgSignal().at(ECG_LEAD_V2).isEmpty ()){
            pushToHistory(value.ecgSignal());
            emit newEcgData(value);
        }

    }

}

void Ecg::getEcgResultParam(RepEcgParamResult value)
{
    _lastEcgParamResult = value;
}

void Ecg::getECGSettingData(RepEcgSetting value)
{
    _lastEcgSetting = value;
}

void Ecg::pushToHistory(const QVector<QVector<ECG_DATA_TYPE>> &leads)
{
    if (leads.size() < 3 || leads[0].isEmpty())
        return;

    int samples = leads[0].size();
    for (int s = 0; s < samples; ++s) {
        for(int i=0; i< 12; i++){
            _histBuf[i][_histWriteIdx] = leads[i][s];
        }
        _histWriteIdx = (_histWriteIdx + 1) % MAX_HISTORY_SAMPLES;
    }
    _histCount = qMin(_histCount + samples, MAX_HISTORY_SAMPLES);
}

QVector<QVector<ECG_DATA_TYPE>> Ecg::getRecentHistory(int maxSamples) const
{
    int samplesToCopy = qMin(maxSamples, _histCount);
    QVector<QVector<ECG_DATA_TYPE>> result(12);
    for(int j = 0; j < 12; j++){
        result[j].resize(samplesToCopy);
    }

    int startIdx = (_histWriteIdx - samplesToCopy + MAX_HISTORY_SAMPLES) % MAX_HISTORY_SAMPLES;
    for (int i = 0; i < samplesToCopy; ++i) {
        int idx = (startIdx + i) % MAX_HISTORY_SAMPLES;
        for(int k=0 ; k < 12; k++){
            result[k][i] = _histBuf[k][idx];
        }
    }
    return result;
}


RepEcgParamResult Ecg::lastEcgParamResult() const { return _lastEcgParamResult; }
RepEcgSetting Ecg::lastEcgSetting() const { return _lastEcgSetting; }
