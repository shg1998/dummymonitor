#ifndef IBP_H
#define IBP_H

#include "rep_ipcGlobal_merged.h"
#include <QObject>
#include <QVector>

class Ibp : public QObject
{
    Q_OBJECT
public:
    explicit Ibp(QObject *parent = nullptr);

    RepIbpParamResult lastIBP1ParamResult() const;
    RepIbpParamResult lastIBP2ParamResult() const;

    // تاریخچه‌ها برای پیش‌ضبط
    QVector<ECG_DATA_TYPE> getRecentHistoryIBP1(int maxSamples) const;
    QVector<ECG_DATA_TYPE> getRecentHistoryIBP2(int maxSamples) const;

public slots:
    void getIBP1Result(RepIbpSignalResult value);
    void getIBP2Result(RepIbpSignalResult value);
    void getIBP1ParamResult(RepIbpParamResult value);
    void getIBP2ParamResult(RepIbpParamResult value);
    void getIBP1SettingData(RepIbpSetting value);
    void getIBP2SettingData(RepIbpSetting value);

signals:
    void newIBP1WaveData(QVector<ECG_DATA_TYPE> data);
    void newIBP2WaveData(QVector<ECG_DATA_TYPE> data);

private:

    RepIbpParamResult _lastIBP1ParamResult;
    RepIbpParamResult _lastIBP2ParamResult;

    static constexpr int MAX_HIST = 3000;
    QVector<ECG_DATA_TYPE> _hist1, _hist2;
    int _histWriteIdx1 = 0, _histWriteIdx2 = 0;
    int _histCount1 = 0, _histCount2 = 0;

    void pushHistory(QVector<ECG_DATA_TYPE> &hist, int &writeIdx, int &count,
                     const QVector<ECG_DATA_TYPE> &samples);
    QVector<ECG_DATA_TYPE> getRecentHistory(const QVector<ECG_DATA_TYPE> &hist,
                                            int writeIdx, int count, int maxSamples) const;
};

#endif
