#ifndef SPO2_H
#define SPO2_H

#include "rep_ipcGlobal_merged.h"
#include <QObject>
#include <QVector>

class Spo2 : public QObject
{
    Q_OBJECT
public:
    explicit Spo2(QObject *parent = nullptr);
    RepSpO2ParamResult lastSpO2ParamResult() const;

    QVector<ECG_DATA_TYPE> getRecentHistorySpO2(int maxSamples) const;

public Q_SLOTS:
    void getSpo2Result(RepSpO2Result value);
    void getSpo2ResultParam(RepSpO2ParamResult value);
    void getSpo2SettingData(RepSpo2Setting value);

signals:
    void newSpO2WaveData(QVector<ECG_DATA_TYPE> data);

private:
    RepSpO2ParamResult _lastSpO2ParamResult;

    static constexpr int MAX_HIST = 1500;
    QVector<ECG_DATA_TYPE> _hist;
    int _histWriteIdx = 0;
    int _histCount = 0;

    void pushHistory(const QVector<ECG_DATA_TYPE> &samples);
    QVector<ECG_DATA_TYPE> getRecentHistory(int maxSamples) const;
};

#endif // SPO2_H
