#include "bfa.h"

Bfa::Bfa(QObject *parent) : QObject(parent)
{

}
void Bfa::getBFAData(RepBfa value)
{
  //  qDebug()<<"getBFADataChanged()";
    Q_EMIT sendOutBFAData(value);
}
