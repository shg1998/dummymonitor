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
    getSMN_IBP_SETTING(1, value.highScale(), value.lowScale(), value.label(), value.isModuleActive());
}

void Ibp::getIBP1Signal(RepIbpSignalResult value)
{
    getSMN_IBP_RAW(value.rawData(), 1);
}

void Ibp::getIBP2SettingData(RepIbpSetting value)
{
    getSMN_IBP_SETTING(2, value.highScale(), value.lowScale(), value.label(), value.isModuleActive());
}

void Ibp::getIBP2Signal(RepIbpSignalResult value)
{
    getSMN_IBP_RAW(value.rawData(), 2);
}

void Ibp::getIBP3SettingData(RepIbpSetting value)
{
    getSMN_IBP_SETTING(3, value.highScale(), value.lowScale(), value.label(), value.isModuleActive());
}

void Ibp::getIBP3Signal(RepIbpSignalResult value)
{
    getSMN_IBP_RAW(value.rawData(), 3);
}

void Ibp::getIBP4SettingData(RepIbpSetting value)
{
    getSMN_IBP_SETTING(4, value.highScale(), value.lowScale(), value.label(), value.isModuleActive());
}

void Ibp::getIBP4Signal(RepIbpSignalResult value)
{
    getSMN_IBP_RAW(value.rawData(), 4);
}
