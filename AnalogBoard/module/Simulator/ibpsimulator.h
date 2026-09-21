#ifndef IBPSIMULATOR_H
#define IBPSIMULATOR_H

#include <QObject>
#include <QTimer>
#include <QVector>
#include "types.h"
#include "rep_ipcGlobal_merged.h"
#include "demoloader.h"

class IBPSimulator : public QObject
{
    Q_OBJECT
public:
    explicit IBPSimulator(QObject *parent = nullptr);
    ~IBPSimulator();

    void loadDemoFile(const QString &filePath);
    void startDemoPlayback();
    void stopDemoPlayback();

Q_SIGNALS:
    void SimulatorIbp1Data(RepIbp value);

private slots:
    void onTimerTick();

private:
    QTimer *m_timer;
    QVector<RepIbp> m_demoData;
    int m_index = 0;
    bool m_loaded = false;
};

#endif // IBPSIMULATOR_H
