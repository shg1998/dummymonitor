#include "dsibp.h"

DSIbp::DSIbp( QObject *parent)
    : QObject(parent)

{

}

void DSIbp::updateParam()
{

    Q_EMIT ibp1ResultChanged(m_Ibp1ParamResult);
    Q_EMIT ibp2ResultChanged(m_Ibp2ParamResult);
    Q_EMIT ibp3ResultChanged(m_Ibp3ParamResult);
    Q_EMIT ibp4ResultChanged(m_Ibp4ParamResult);
}
void DSIbp::getIbp1Result(RepIbpParamResult value)
{
    m_Ibp1ParamResult = value;
    Q_EMIT ibp1ResultChanged(value);
}

void DSIbp::getIbp2Result(RepIbpParamResult value)
{
    m_Ibp2ParamResult = value;
    Q_EMIT ibp2ResultChanged(value);
}

void DSIbp::getIbp3Result(RepIbpParamResult value)
{
    m_Ibp3ParamResult = value;
    Q_EMIT ibp3ResultChanged(value);
}

void DSIbp::getIbp4Result(RepIbpParamResult value)
{
    m_Ibp4ParamResult = value;
    Q_EMIT ibp4ResultChanged(value);
}

void DSIbp::getIbp1Setting(RepIbpSetting value)
{

    m_ibp1Setting = value;
    emit_ibp1Setting ();
}
void DSIbp::getIbp2Setting(RepIbpSetting value)
{
    m_ibp2Setting = value;
    emit_ibp2Setting ();

}
void DSIbp::getIbp3Setting(RepIbpSetting value)
{
    m_ibp3Setting = value;
    emit_ibp3Setting ();

}

void DSIbp::getIbp4Setting(RepIbpSetting value)
{
    m_ibp4Setting = value;
    emit_ibp4Setting ();

}


