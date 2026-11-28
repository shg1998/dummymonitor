#include "resp.h"

Resp::Resp(QObject *parent)
{

}

void Resp::getRespResult(RepRespResult value)
{
    if (value.respData().isEmpty())
        return;

    // waveform : the rate / apnea values already stored in _RESP are sent with it
    _RESP.Signal = value.respData();
    getSMN_Resp(_RESP);
    _RESP.Signal.clear();
}

void Resp::getRespParamResult(RepRespParamResult value)
{
    _RESP.respRate = value.respRate ();
    _RESP.apnea = value.apnea ();
    _RESP.Signal.clear();
    getSMN_Resp(_RESP);
}

void Resp::getRespSettingData(RepRespSetting value)
{
    _RESP.gain = value.gain();
    _RESP.lead = value.lead();
    _RESP.sweep = value.sweep();
    _RESP.Signal.clear();
    getSMN_Resp(_RESP);
}
