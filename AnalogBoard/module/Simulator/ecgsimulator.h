#ifndef ECGSIMULATOR_H
#define ECGSIMULATOR_H

#include <QObject>
#include <QTimer>
#include <QVector>
#include "types.h"
#include "rep_ipcGlobal_merged.h"
#include "demoloader.h"
#include <enumeration/eecg.h>

class ECGSimulator : public QObject
{
    Q_OBJECT
public:
    explicit ECGSimulator(QObject *parent = nullptr);
    ~ECGSimulator();

    void loadDemoFiles(const QString &ecgResultFile,
                       const QString &ecgRawChosenFile,
                       const QString &ecgRawFile,
                       const QString &ecgFlagFile);
    void startDemoPlayback();
    void stopDemoPlayback();

Q_SIGNALS:
    void SimulatorECGData(RepEcgResult value);
    void SimulatorECGChosenData(RepEcgRawChosen value);
    void SimulatorECGRowData(RepEcgRaw value);
    void SimulatorEcgFlag(RepEcgFlag value);
public slots:
    void getEcgSettings(RepEcgSetting value);



private slots:
    void onTimerTick();
    void applyLeadMask(RepEcgResult &value);

private:
    QTimer *m_timer;
    QVector<RepEcgResult> m_ecgResultBuf;
    QVector<RepEcgRawChosen> m_ecgChosenBuf;
    QVector<RepEcgRaw> m_ecgRawBuf;
    QVector<RepEcgFlag> m_ecgFlagBuf;
    int m_index = 0;
    bool m_loaded = false;

    int ecgSettingWireType;
    int ecgSettingLead;

};

#endif // ECGSIMULATOR_H
