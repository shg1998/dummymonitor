#include "ipcdtsmn.h"

ipcDTSMN::ipcDTSMN(QObject *parent): IpcDTSMNSimpleSource (parent)
{

}
ipcDTSMN::~ipcDTSMN()
{

}

void ipcDTSMN::sendDeviceSetting(RepDeviceSetting value)
{
    Q_EMIT sendDeviceSettingCu (value);
}

void ipcDTSMN::sendNetworkData(RepNetworkResult value)
{
    Q_EMIT sendNetworkDataCu(value);
}

void ipcDTSMN::sendRemoteCommand(RepRemoteCommand value)
{
    Q_EMIT sendRemoteCommandCu(value);
}
