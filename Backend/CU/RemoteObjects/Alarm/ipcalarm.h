#ifndef IPCALARM_H
#define IPCALARM_H

#include "rep_ipcalarm_source.h"


class IpcAlarm: public IpcAlarmSimpleSource
{
    Q_OBJECT
public:
    IpcAlarm(QObject *parent = nullptr);
    ~IpcAlarm();

    /* Data received from BedAlarm */
    void sendDeviceSetting    (RepDeviceSetting value) override;
    void sendAlarmData        (RepAlarmResult      value) override;
    void sendAlarmSignalsData (RepNotifier      value) override;

Q_SIGNALS:
    /* send, data received from BedAlarm to CU*/
    void sendDeviceSettingCu  (RepDeviceSetting value);
    void sendAlarmDataCu      (RepAlarmResult      value);
    void sendAlarmSignalsDataCu (RepNotifier      value);


};

#endif // IPCALARM_H
