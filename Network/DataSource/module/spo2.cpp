#include "spo2.h"

Spo2::Spo2(QObject *parent)
{

}

void Spo2::getSpo2Result(RepSpO2Result value)
{
    _SPO2.Signal.append (value.signalData ());

    if(_SPO2.Signal.size () >= 100){
        getSMN_SPO2(_SPO2);
        _SPO2.Signal.clear ();
    }


}

void Spo2::getSpo2ResultParam(RepSpO2ParamResult value)
{
    _SPO2.spo2 = value.spo2();
    _SPO2.pi = value.pi();
    _SPO2.pr= value.pr();
    _SPO2.pvi= value.pvi();
}

void Spo2::getSpo2SettingData(RepSpo2Setting value)
{
    _SPO2.sweep = value.plethSweep();

    // the setting reaches the packet without the samples that are still being collected
    CentralObject_SPO2 setting = _SPO2;
    setting.Signal.clear();
    getSMN_SPO2(setting);
}
