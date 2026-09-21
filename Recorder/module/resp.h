#ifndef RESP_H
#define RESP_H

#include "rep_ipcGlobal_merged.h"
#include <QObject>
#include <QVector>

class Resp : public QObject
{
    Q_OBJECT
public:
    explicit Resp(QObject *parent = nullptr);
    RepRespResult lastRespResult() const;

    // تاریخچه برای پیش‌ضبط
    QVector<ECG_DATA_TYPE> getRecentHistoryResp(int maxSamples) const;

public slots:
    void getResp(RepRespResult value);
    void getRespSetting(RepRespSetting value);

signals:
    void newRespWaveData(QVector<ECG_DATA_TYPE> data);

private:
    RepRespResult _lastRespParamResult;

    static constexpr int MAX_HIST = 1500;
    QVector<ECG_DATA_TYPE> _hist;
    int _histWriteIdx = 0;
    int _histCount = 0;

    void pushHistory(const QVector<ECG_DATA_TYPE> &samples);
};

#endif // RESP_H
