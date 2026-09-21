#include "cu.h"
#include <QDebug>
#include <stdarg.h>


void Cu::getAlarmDeviceData(RepDeviceSetting value)
{
    srcIpcAnalogBoard.setDeviceSetting(value);
    srcIpcSigProc.setDeviceSetting(value);
    srcIpcDB.setDeviceSetting(value);
    srcIpcNetwork.setDeviceSetting(value);
    srcIpcUi.setDeviceSetting(value);
    srcIpcDB.setDeviceSetting(value);
}

void Cu::getAlarmData(RepAlarmResult value)
{
    srcIpcUi.setAlarm(value);
    srcIpcNetwork.setAlarm(value);
    srcIpcDB.setAlarmResult(value);
}
void Cu::getAlarmSignalData(RepNotifier value)
{
    srcIpcPrph.setAlarmNotifier (value);
}






