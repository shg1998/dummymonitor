#include "ert.h"

Ert::Ert(QObject *parent) : QObject(parent)
{

}
void Ert::getERTData(RepErtParameter value)
{
  //  qDebug()<<"getERTDataChanged()";
//    RepHRParameter myHR;
//    myHR.setHeartRate(value.heartRate());
//    Q_EMIT sendOutHeartRateData(myHR);

    RepRrParameter myRR;
    myRR.setRespRate(value.respRate());
    Q_EMIT sendOutRespRateData(myRR);

    RepTemp myTemp;
    myTemp.setT1(value.t1());
    myTemp.setT2(value.t2());
    Q_EMIT sendOutTempData(myTemp);
}
