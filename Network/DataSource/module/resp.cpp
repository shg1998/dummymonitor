#include "resp.h"

Resp::Resp(QObject *parent)
{

}

void Resp::getRespResult(RepRespResult value)
{


}

void Resp::getRespParamResult(RepRespParamResult value)
{
    _RESP.respRate = value.respRate ();
    _RESP.apnea = value.apnea ();
    getSMN_Resp(_RESP);
}

void Resp::getRespSettingData(RepRespSetting value)
{

}
