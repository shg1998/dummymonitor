#include "bfasimulator.h"

BFASimulator::BFASimulator(QObject *parent)
    : QObject{parent}
{

}

void BFASimulator::start()
{
    BFA();
}

void BFASimulator::BFA()
{

    myBfaData.setCsi (95);
    myBfaData.setSqi (100);
    myBfaData.setEmg (50);
    myBfaData.setBs (0);
    Q_EMIT SimulatorBFAData (myBfaData);
}
