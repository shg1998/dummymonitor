#ifndef RESPSIMULATOR_H
#define RESPSIMULATOR_H

#include <QObject>
#include <QTimer>
#include <QVector>
#include "types.h"
#include "rep_ipcGlobal_merged.h"
#include "demoloader.h"

class RESPSimulator : public QObject
{
    Q_OBJECT
public:
    explicit RESPSimulator(QObject *parent = nullptr);
    ~RESPSimulator();

    void loadDemoFiles(const QString &respWaveFile, const QString &respParamFile);
    void startDemoPlayback();
    void stopDemoPlayback();

Q_SIGNALS:
    void SimulatorRespData(RepRespResult value);
    void SimulatorRespParamData(RepRespParamResult value);

private slots:
    void onWaveTimerTick();
    void onParamTimerTick();

private:
    QTimer *m_waveTimer;
    QTimer *m_paramTimer;

    QVector<RepRespResult> m_waveBuf;
    QVector<RepRespParamResult> m_paramBuf;

    int m_waveIndex = 0;
    int m_paramIndex = 0;

    bool m_waveLoaded = false;
    bool m_paramLoaded = false;
};

#endif // RESPSIMULATOR_H
