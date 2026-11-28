#include "nibp.h"

Nibp::Nibp(QObject *parent)
{

}

void Nibp::getNibpResult(RepNibpResult value)
{
    _NIBP.dia = value.dia ();
    _NIBP.map = value.map ();
    _NIBP.sys = value.sys ();
    _NIBP.pulse = value.pulseRate ();

    getSMN_NIBP (_NIBP);

}

void Nibp::getNibpSettingData(RepNibpSetting value)
{

}

// cuff pressure while a measurement runs : the Central waits for it after it requested a measurement
void Nibp::getNibpRtcpResult(RepNibpRtcpResult value)
{
    if (value.timestamp() <= 0)
        return;
    getSMN_NIBP_RTCP(value.pressure());
}
