#include "ipcalarm.h"

IpcAlarm::IpcAlarm(QObject *parent) : IpcAlarmSimpleSource(parent)
{

}
//destructor
IpcAlarm::~IpcAlarm()
{

}

void IpcAlarm::sendDeviceSetting(RepDeviceSetting value)
{
    Q_EMIT sendDeviceSettingCu(value);
}

void IpcAlarm::sendAlarmData(RepAlarmResult value)
{
    Q_EMIT sendAlarmDataCu(value);
}

void IpcAlarm::sendAlarmSignalsData(RepNotifier value)
{
    Q_EMIT sendAlarmSignalsDataCu (value);
}
