#ifndef GAS_H
#define GAS_H

#include "rep_ipcGlobal_merged.h"
#include <QObject>

class Gas : public QObject
{
    Q_OBJECT
public:
    explicit Gas(QObject *parent = nullptr);
    RepGasParamResult lastGasParamResult() const;
    QVector<Gas_DATA_TYPE> getRecentHistoryGas(int maxSamples) const;

public Q_SLOTS:
    void getGasResult(RepGasResult value);
    void getGasParamData(RepGasParamResult value);

signals:
    void newGasWaveData(QVector<Gas_DATA_TYPE> data);

private:
    RepGasParamResult _lastGasParamResult;
    static constexpr int MAX_HIST = 15 * 400;
    QVector<Gas_DATA_TYPE> _hist;
    int _histWriteIdx = 0;
    int _histCount = 0;

    void pushHistory(const QVector<Gas_DATA_TYPE> &samples);
    QVector<Gas_DATA_TYPE> getRecentHistory(int maxSamples) const;
};

#endif // GAS_H
