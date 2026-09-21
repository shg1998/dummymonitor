#ifndef DSDEVICE_H
#define DSDEVICE_H

#include <QObject>

#include "rep_ipcGlobal_merged.h"

class DSDevice : public QObject
{
    Q_OBJECT
public:
    explicit DSDevice(QObject *parent = nullptr);
    void getDeviceSetting(RepDeviceSetting value);

Q_SIGNALS:

    void sendDeviceData(RepDeviceSetting value);



};

#endif // DSDEVICE_H
