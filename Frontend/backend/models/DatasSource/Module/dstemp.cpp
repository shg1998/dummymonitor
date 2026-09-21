#include "dstemp.h"

DSTemp::DSTemp(QObject *parent) :
    QObject(parent)

{

}



void DSTemp::getTempResult(RepTempResult value)
{
    Q_EMIT tempResultChanged(value);
}




void DSTemp::getTempSetting(RepTempSetting value)
{

    m_tempSetting = value;
    emit_tempSetting ();
}


