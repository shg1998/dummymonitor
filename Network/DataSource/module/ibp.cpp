#include "ibp.h"

Ibp::Ibp(QObject *parent)
{

}

void Ibp::getIBP1Result(RepIbpParamResult value)
{

    _IBP1.sys = value.sys ();
    _IBP1.map = value.mean ();
    _IBP1.dia = value.dia ();

    getSMN_IBP(_IBP1,1);

}

void Ibp::getIBP2Result(RepIbpParamResult value)
{
    _IBP2.sys = value.sys ();
    _IBP2.map = value.mean ();
    _IBP2.dia = value.dia ();
    getSMN_IBP(_IBP2,2);

}

void Ibp::getIBP3Result(RepIbpParamResult value)
{
    _IBP3.sys = value.sys ();
    _IBP3.map = value.mean ();
    _IBP3.dia = value.dia ();
    getSMN_IBP(_IBP3,3);
}

void Ibp::getIBP4Result(RepIbpParamResult value)
{
    _IBP4.sys = value.sys ();
    _IBP4.map = value.mean ();
    _IBP4.dia = value.dia ();
    getSMN_IBP(_IBP4,4);

}

void Ibp::getIBP1SettingData(RepIbpSetting value)
{

}

void Ibp::getIBP2SettingData(RepIbpSetting value)
{

}

void Ibp::getIBP3SettingData(RepIbpSetting value)
{

}

void Ibp::getIBP4SettingData(RepIbpSetting value)
{

}
