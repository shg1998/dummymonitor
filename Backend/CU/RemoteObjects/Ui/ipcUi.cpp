#include "ipcUi.h"
// constructor
IpcUi::IpcUi(QObject *parent) : IpcUiSimpleSource(parent)
{

}

//destructor
IpcUi::~IpcUi()
{

}

void IpcUi::initialized(bool Initialized)
{
    Q_EMIT initializedCU (Initialized);
}

void IpcUi::sendDBCom(RepDBCom value)
{
    Q_EMIT sendDBComCu(value);
}

void IpcUi::sendNotifier(RepNotifier value)
{
    Q_EMIT sendNotifierCu(value);
}


void IpcUi::sendDeviceSetting(RepDeviceSetting value)
{
    Q_EMIT sendDeviceSettingCu(value);
}

void IpcUi::sendNetworkSetting(RepNetworkSetting value)
{
    Q_EMIT sendNetworkSettingCu(value);
}

void IpcUi::sendPatientSetting(RepPatientSetting value)
{
    Q_EMIT sendPatientSettingCu(value);
}

void IpcUi::sendNibpSetting(RepNibpSetting value)
{
    Q_EMIT sendNibpSettingCu(value);
}

void IpcUi::sendIbp1Setting(RepIbpSetting value)
{
    Q_EMIT sendIbp1SettingCu(value);
}

void IpcUi::sendIbp2Setting(RepIbpSetting value)
{
    Q_EMIT sendIbp2SettingCu(value);
}

void IpcUi::sendIbp3Setting(RepIbpSetting value)
{
    Q_EMIT sendIbp3SettingCu(value);
}

void IpcUi::sendIbp4Setting(RepIbpSetting value)
{
    Q_EMIT sendIbp4SettingCu(value);
}

void IpcUi::sendEcgSetting(RepEcgSetting value)
{
    Q_EMIT sendEcgSettingCu(value);
}

void IpcUi::sendSpo2Setting(RepSpo2Setting value)
{
    Q_EMIT sendSpo2SettingCu(value);
}

void IpcUi::sendRespSetting(RepRespSetting value)
{
    Q_EMIT sendRespSettingCu(value);
}

void IpcUi::sendTempSetting(RepTempSetting value)
{
    Q_EMIT sendTempSettingCu(value);
}

void IpcUi::sendGasSetting(RepGasSetting value)
{
    Q_EMIT sendGasSettingCu(value);
}

void IpcUi::sendBfaSetting(RepBfaSetting value)
{
Q_EMIT sendBfaSettingCu (value);
}

void IpcUi::sendAlarmEcgSetting(RepAlarmEcgSetting value)
{
    Q_EMIT sendAlarmEcgSettingCu(value);
}

void IpcUi::sendAlarmNibpSetting(RepAlarmNibpSetting value)
{
    Q_EMIT sendAlarmNibpSettingCu (value);
}

void IpcUi::sendAlarmSpo2Setting(RepAlarmSpo2Setting value)
{
    Q_EMIT sendAlarmSpo2SettingCu (value);
}

void IpcUi::sendAlarmIBP1Setting(RepAlarmIbpSetting value)
{
    Q_EMIT sendAlarmIBP1SettingCu (value);
}

void IpcUi::sendAlarmIBP2Setting(RepAlarmIbpSetting value)
{
    Q_EMIT sendAlarmIBP2SettingCu (value);
}

void IpcUi::sendAlarmIBP3Setting(RepAlarmIbpSetting value)
{
    Q_EMIT sendAlarmIBP3SettingCu (value);
}

void IpcUi::sendAlarmIBP4Setting(RepAlarmIbpSetting value)
{
    Q_EMIT sendAlarmIBP4SettingCu (value);
}
void IpcUi::sendAlarmTempSetting(RepAlarmTempSetting value)
{
    Q_EMIT sendAlarmTempSettingCu (value);
}

void IpcUi::sendAlarmRespSetting(RepAlarmRespSetting value)
{
    Q_EMIT sendAlarmRespSettingCu (value);
}

void IpcUi::sendAlarmGasSetting(RepAlarmGasSetting value)
{
    Q_EMIT sendAlarmGasSettingCu (value);
}

void IpcUi::sendAlarmBfaSetting(RepAlarmBfaSetting value)
{
    Q_EMIT sendAlarmBfaSettingCu (value);
}

void IpcUi::sendAlarmSetting(RepAlarmSetting value)
{
    Q_EMIT sendAlarmSettingCu(value);
}

void IpcUi::sendRecorderSetting(RepRecorderSetting value)
{
    Q_EMIT sendRecorderSettingCu (value);
}

void IpcUi::sendNIBPListSetting(RepNIBPListSetting value)
{
    Q_EMIT sendNIBPListSettingCu (value);
}

void IpcUi::sendLayout(RepLayout value)
{
    Q_EMIT sendLayoutCu (value);
}

void IpcUi::sendVolume(RepVolume value)
{
    Q_EMIT sendVolumeCu(value);
}

void IpcUi::sendBrightness(RepBrightness value)
{
    Q_EMIT sendBrightnessCu(value);
}

void IpcUi::sendFirewall(RepFirewallSetting value)
{
    Q_EMIT sendFirewallCu(value);
}

void IpcUi::sendWifi(RepWifiSetting value)
{
Q_EMIT sendWifiCu(value);
}


