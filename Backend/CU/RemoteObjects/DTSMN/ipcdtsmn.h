#ifndef IPCDTSMN_H
#define IPCDTSMN_H

#include "rep_ipcdtsmn_source.h"
#include "types.h"

class ipcDTSMN:public IpcDTSMNSimpleSource
{
    Q_OBJECT
public:
    ipcDTSMN(QObject *parent = nullptr);
    ~ipcDTSMN();

    /* Data received from SMN */
    void sendDeviceSetting     (RepDeviceSetting value) override;
    void sendNetworkData       (RepNetworkResult      value) override;
    void sendRemoteCommand     (RepRemoteCommand      value) override;

Q_SIGNALS:
    /* send, data received from SMN to CU*/
    void sendDeviceSettingCu   (RepDeviceSetting value);
    void sendNetworkDataCu     (RepNetworkResult      value);
    void sendRemoteCommandCu   (RepRemoteCommand      value);
};

#endif // IPCDTSMN_H
