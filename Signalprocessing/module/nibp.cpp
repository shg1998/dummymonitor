#include "nibp.h"

Nibp::Nibp(QObject *parent) : QObject(parent)
{

}

void Nibp::getNibpData(RepNibpResult value)
{
    // qDebug()<<"getNibpDataChanged()";
     Q_EMIT sendOutNibpData(value);
}
