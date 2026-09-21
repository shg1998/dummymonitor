#ifndef TEMPSIMULATOR_H
#define TEMPSIMULATOR_H

#include <QObject>
#include <QTimer>
#include <QVector>
#include "types.h"
#include "rep_ipcGlobal_merged.h"
#include "demoloader.h"

class TempSimulator : public QObject
{
    Q_OBJECT
public:
    explicit TempSimulator(QObject *parent = nullptr);
    ~TempSimulator();

    void loadDemoFile(const QString &filePath);
    void startDemoPlayback();
    void stopDemoPlayback();

Q_SIGNALS:
    void SimulatorTempData(RepTempResult value);

private slots:
    void onTimerTick();

private:
    QTimer *m_timer;
    QVector<RepTempResult> m_demoData;
    int m_index = 0;
    bool m_loaded = false;
};

#endif // TEMPSIMULATOR_H
