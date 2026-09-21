#include "nibp.h"

Nibp::Nibp(QObject *parent)
{

}

void Nibp::getNibpResult(RepNibpResult value)
{
    _NIBP.dia = value.dia ();
    _NIBP.map = value.map ();
    _NIBP.sys = value.sys ();

    getSMN_NIBP (_NIBP);

}

void Nibp::getNibpSettingData(RepNibpSetting value)
{

}

