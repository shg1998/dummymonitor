#include "cu.h"

void Cu::getRECSetting(RepRecorderSetting value)
{
    qDebug()<<"RepRecorderSetting";
    srcIpcUi.setRecorderSetting (value);
}

void Cu::getNIBPLSetting(RepNIBPListSetting value)
{
    qDebug()<<"RepNIBPListSetting";
    srcIpcUi.setNIBPListSetting (value);
}
