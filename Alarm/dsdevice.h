#ifndef DSDEVICE_H
#define DSDEVICE_H

#include <QObject>

#include "rep_ipcGlobal_merged.h"

class DSDevice: public QObject
{
    Q_OBJECT
public:
   explicit DSDevice(QObject *parent = nullptr);


public Q_SLOTS:
    // Receive from Server to  //ui
    void getDeviceSetting (RepDeviceSetting value);
    void getPatientSetting(RepPatientSetting value);

Q_SIGNALS:
    // Send to Server
    void sendOutDeviceData (RepDeviceSetting value);
    void sendDemoStatus (bool status);
    void sendDischarge(bool discharge);
    void sendStandby(bool standby);


};

#endif // DSDEVICE_H
