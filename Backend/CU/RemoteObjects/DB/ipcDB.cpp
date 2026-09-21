#include "ipcDB.h"

IpcDB::IpcDB(QObject *parent) : IpcDBSimpleSource(parent)
{

}
//destructor
IpcDB::~IpcDB()
{

}

void IpcDB::sendDBCom(RepDBCom value)
{

    Q_EMIT sendDBComCu(value);
}
void IpcDB::sendDeviceSetting   (RepDeviceSetting value)
{
    Q_EMIT sendDeviceSettingCu(value);
}
void IpcDB::sendPatientSetting  (RepPatientSetting value)
{
    Q_EMIT sendPatientSettingCu(value);
}

void IpcDB::sendPatientList(RepPatientList value)
{
    Q_EMIT sendPatientListCu(value);
}

