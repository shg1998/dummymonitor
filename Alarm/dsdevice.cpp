#include "dsdevice.h"
#include "qdebug.h"

DSDevice::DSDevice(QObject *parent) : QObject(parent)
{

}
void DSDevice::getDeviceSetting(RepDeviceSetting value)
{
    Q_EMIT sendDemoStatus(value.demo ());
    Q_EMIT sendStandby(value.standby ());
}

void DSDevice::getPatientSetting(RepPatientSetting value)
{
    if(value.id() <= 0)
    {
        Q_EMIT sendDischarge (true);
    }
    else
        Q_EMIT sendDischarge (false);
}

