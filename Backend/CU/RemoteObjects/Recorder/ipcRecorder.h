#ifndef IPCRECORDER_H
#define IPCRECORDER_H

//#include "rep_ipc"
#include "rep_ipcRecorder_source.h"
#include "types.h"

class IpcRecorder : public IpcRecorderSimpleSource
{
    Q_OBJECT
public:
    IpcRecorder(QObject *parent = nullptr);
    ~IpcRecorder() override;

    /* Data received from SignalProcessing */
    void sendDeviceSetting    (RepDeviceSetting value) override;
    void sendRecorderSetting    (RepRecorderSetting value) override;
    void sendNIBPListSetting    (RepNIBPListSetting value) override;

Q_SIGNALS:
    /* send, data received from SignalProcessing to CU*/
    void sendDeviceSettingCu    (RepDeviceSetting value);
    void sendRecorderSettingCu    (RepRecorderSetting value);
    void sendNIBPListSettingCu    (RepNIBPListSetting value);
};
#endif // IPCRECORDER_H
