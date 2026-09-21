#include "temp.h"

Temp::Temp()
{

}

void Temp::getTempResult(RepTempResult value)
{
    _TEMP.t1 = value.t1();
    _TEMP.t2 = value.t2();
    getSMN_TEMP(_TEMP);

}

void Temp::getTempSettingData(RepTempSetting value)
{

}
