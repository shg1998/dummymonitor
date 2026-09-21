#include "dsresp.h"

DSResp::DSResp(QObject *parent) :
    QObject(parent)
{

}

void DSResp::updateParam()
{
    Q_EMIT respResultChanged(m_RespParamResult);
}
void DSResp::getRespResult(RepRespParamResult value)
{
    m_RespParamResult = value;
    // qDebug()<<"UI respRate: "<<value.respRate ();
    Q_EMIT respResultChanged(value);
}

void DSResp::getRespSetting(RepRespSetting value)
{

    m_respSetting = value;
    emit_respSetting ();
}


