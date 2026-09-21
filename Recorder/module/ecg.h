#ifndef ECG_H
#define ECG_H

#include "rep_ipcGlobal_merged.h"
#include <QObject>
#include <enumeration/eecg.h>

using namespace EnumECG;

class Ecg : public QObject
{
    Q_OBJECT
public:
    explicit Ecg(QObject *parent = nullptr);

    RepEcgResult      lastEcgResult() const;
    RepEcgParamResult lastEcgParamResult() const;
    RepEcgSetting     lastEcgSetting() const;
    QVector<QVector<ECG_DATA_TYPE>> getRecentHistory(int maxSamples) const;

public Q_SLOTS:
    void getEcgResult(RepEcgResult value);
    void getEcgResultParam(RepEcgParamResult value);
    void getECGSettingData(RepEcgSetting value);

signals:
    void newEcgData(RepEcgResult v);

private:
    void pushToHistory(const QVector<QVector<ECG_DATA_TYPE>> &leads);
    RepEcgParamResult _lastEcgParamResult;
    RepEcgSetting     _lastEcgSetting;
    static constexpr int MAX_HISTORY_SAMPLES = 15 * 400;
    QVector<ECG_DATA_TYPE> _histBuf[12]; // 12 Leads
    int _histWriteIdx = 0;
    int _histCount    = 0;
};

#endif
