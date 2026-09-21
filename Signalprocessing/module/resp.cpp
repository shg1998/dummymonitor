#include "resp.h"

Resp::Resp(QObject *parent) : QObject(parent)
{

}
void Resp::getRespData(RepRespResult value)
{
  //  qDebug()<<"getRespDataChanged()";
    Q_EMIT sendOutRespData(value);
}
