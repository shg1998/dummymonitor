#include "dsgas.h"

DSGas::DSGas( QObject *parent) :
    QObject(parent)
{

}

void DSGas::inDataGasParam(RepGasParamResult value)
{
   // qDebug()<<"gas";
    emit gasResultChanged(value);
}

