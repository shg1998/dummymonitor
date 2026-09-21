#ifndef IPCDB_H
#define IPCDB_H

#include "rep_ipcDB_source.h"
#include "types.h"


class IpcDB: public IpcDBSimpleSource
{
    Q_OBJECT
public:
    IpcDB(QObject *parent = nullptr);
    ~IpcDB();

    /* Data received from DB */
    void sendDBCom           (RepDBCom value) override;
    void sendDeviceSetting   (RepDeviceSetting value);
    void sendPatientSetting  (RepPatientSetting value) override;
    void sendPatientList     (RepPatientList value) override;





Q_SIGNALS:
    /* send from DB. Data received from DB to CU*/
    void sendDBComCu           (RepDBCom value);
    void sendDeviceSettingCu   (RepDeviceSetting value);
    void sendPatientSettingCu  (RepPatientSetting value);
    void sendPatientListCu     (RepPatientList value);




};

#endif // IPCDB_H
