#ifndef GASSIMULATOR_H
#define GASSIMULATOR_H

#include "rep_ipcGlobal_merged.h"
#include <QObject>

class GasSimulator : public QObject
{
    Q_OBJECT
public:
    explicit GasSimulator(QObject *parent = nullptr);
    void start();
    void Gas();

Q_SIGNALS:
    void SimulatorGasData(RepGas value);
    void SimulatorGasParamData(RepGasParamResult value);

private:

    QVector<float> gasSig;
    RepGas myGasData;

    int demoCounterGas;

};

#endif // GASSIMULATOR_H
