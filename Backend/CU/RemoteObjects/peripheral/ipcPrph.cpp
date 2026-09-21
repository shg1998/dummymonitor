#include "ipcPrph.h"

IpcPrph::IpcPrph(QObject *parent) : IpcPrphSimpleSource(parent)
{

}

IpcPrph::~IpcPrph()
{

}

void IpcPrph::sendDeviceSetting(RepDeviceSetting value)
{
    Q_EMIT sendDeviceSettingCu(value);
}

void IpcPrph::sendPrph(RepPrph value)
{
    Q_EMIT sendPrphCu(value);
}


