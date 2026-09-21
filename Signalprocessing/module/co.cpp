#include "co.h"

Co::Co(QObject *parent) : QObject(parent)
{

}
void Co::getCOData(RepCo value)
{
   // qDebug()<<"getCODataChanged()";
    Q_EMIT sendOutCOData(value);
}
