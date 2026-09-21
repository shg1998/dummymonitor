#ifndef IPCPRPH_H
#define IPCPRPH_H

#include "rep_ipcprph_source.h"

class IpcPrph: public IpcPrphSimpleSource
{
    Q_OBJECT
    public:
        IpcPrph(QObject *parent = nullptr);
        ~IpcPrph();

        /* Data received from BedAlarm */
        void sendDeviceSetting    (RepDeviceSetting value) override;
        void sendPrph             (RepPrph value) override;

    Q_SIGNALS:
        /* send, data received from BedAlarm to CU*/
        void sendDeviceSettingCu  (RepDeviceSetting value);
        void sendPrphCu           (RepPrph value);
};

#endif // IPCPRPH_H
