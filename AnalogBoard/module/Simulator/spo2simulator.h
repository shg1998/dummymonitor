#ifndef SPO2SIMULATOR_H
#define SPO2SIMULATOR_H

#include <QObject>
#include <QTimer>
#include <QVector>
#include "types.h"
#include "rep_ipcGlobal_merged.h"
#include "demoloader.h"

class SPO2Simulator : public QObject
{
    Q_OBJECT
public:
    explicit SPO2Simulator(QObject *parent = nullptr);
    ~SPO2Simulator();

    void loadDemoParamFile(const QString &filePath);
    void loadDemoWaveFile(const QString &filePath);

    void startDemoPlayback();
    void stopDemoPlayback();

Q_SIGNALS:
    void SimulatorSpo2ParamData(RepRainbow data);
    void SimulatorSpo2WaveData(RepSpO2Result data);
private slots:
    void onParamTimerTick();
    void onWaveTimerTick();
private:
    QVector<RepRainbow> m_paramData;
    int m_paramIndex = 0;
    QTimer *m_paramTimer;

    QVector<RepSpO2Result> m_waveData;
    int m_waveIndex = 0;
    QTimer *m_waveTimer;

//    bool m_demoLoaded = false;
};

#endif // SPO2SIMULATOR_H
