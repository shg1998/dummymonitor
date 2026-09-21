#ifndef BFASIMULATOR_H
#define BFASIMULATOR_H

#include "rep_ipcGlobal_merged.h"
#include <QObject>

class BFASimulator : public QObject
{
    Q_OBJECT
public:
    explicit BFASimulator(QObject *parent = nullptr);

    void start();
    void BFA();

signals:
    void SimulatorBFAData(RepBfa value);

private:
    QVector<QVector<ECG_DATA_TYPE>> EcgSig;
    RepBfa myBfaData;

};

#endif // BFASIMULATOR_H
