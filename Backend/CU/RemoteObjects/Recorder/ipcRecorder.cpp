#include "ipcRecorder.h"

IpcRecorder::IpcRecorder(QObject *parent): IpcRecorderSimpleSource(parent)
{

}

IpcRecorder::~IpcRecorder()
{

}

void IpcRecorder::sendDeviceSetting(RepDeviceSetting value)
{
    emit sendDeviceSettingCu (value);
}

void IpcRecorder::sendRecorderSetting(RepRecorderSetting value)
{

    emit sendRecorderSettingCu (value);
}

void IpcRecorder::sendNIBPListSetting(RepNIBPListSetting value)
{
    emit sendNIBPListSettingCu(value);
}
