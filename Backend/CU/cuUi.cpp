#include "Service.h"
#include "cu.h"
#include <QDebug>
#include <stdarg.h>


void Cu::getUIDeviceData(RepDeviceSetting value)
{
    srcIpcAnalogBoard.setDeviceSetting(value);
    srcIpcSigProc.setDeviceSetting(value);
    srcIpcDB.setDeviceSetting(value);
    srcIpcNetwork.setDeviceSetting(value);
    srcIpcAlarm.setDeviceSetting(value);
    srcIpcRecorder.setDeviceSetting(value);
}

void Cu::getUINetworkData(RepNetworkSetting value)
{
    srcIpcNetwork.setNetworkSetting (value);
}

void Cu::getUIPatientData(RepPatientSetting value)
{
    srcIpcAnalogBoard.setPatientSetting(value);
    srcIpcSigProc.setPatientSetting(value);
    srcIpcDB.setPatientSetting(value);
    srcIpcNetwork.setPatientSetting (value);
    srcIpcRecorder.setPatientSetting (value);
    srcIpcAlarm.setPatientSetting (value);
}
void Cu::getUINibpSetting(RepNibpSetting value)
{
    srcIpcAnalogBoard.setNibpSetting(value);
    srcIpcAlarm.setNibpSetting(value);
    srcIpcNetwork.setNibpSetting(value);
    srcIpcRecorder.setNibpSetting(value);
}
void Cu::getUIIBP1Setting(RepIbpSetting value)
{
    srcIpcSigProc.setIbp1Setting(value);
    srcIpcNetwork.setIbp1Setting(value);
    srcIpcAlarm.setIbp1Setting(value);
    srcIpcRecorder.setIbp1Setting(value);
    srcIpcUiS.setIbp1Setting(value);
}
void Cu::getUIIBP2Setting(RepIbpSetting value)
{
    srcIpcSigProc.setIbp2Setting(value);
    srcIpcNetwork.setIbp2Setting(value);
    srcIpcAlarm.setIbp2Setting(value);
    srcIpcRecorder.setIbp2Setting(value);
    srcIpcUiS.setIbp2Setting(value);
}

void Cu::getUIIBP3Setting(RepIbpSetting value)
{
    srcIpcSigProc.setIbp3Setting(value);
    srcIpcNetwork.setIbp3Setting(value);
    srcIpcAlarm.setIbp3Setting(value);
    srcIpcUiS.setIbp3Setting(value);
}

void Cu::getUIIBP4Setting(RepIbpSetting value)
{
    srcIpcSigProc.setIbp4Setting(value);
    srcIpcNetwork.setIbp4Setting(value);
    srcIpcAlarm.setIbp4Setting(value);
    srcIpcUiS.setIbp4Setting(value);
}

void Cu::getUIECGSetting(RepEcgSetting value)
{
    srcIpcPrph.setEcgSetting(value);

    srcIpcAnalogBoard.setEcgSetting(value);
    srcIpcSigProc.setEcgSetting(value);
    srcIpcAlarm.setEcgSetting(value);
    srcIpcNetwork.setEcgSetting(value);
    srcIpcRecorder.setEcgSetting(value);
    srcIpcUiS.setEcgSetting(value);
}

void Cu::getUISPO2Setting(RepSpo2Setting value)
{
    srcIpcAnalogBoard.setSpo2Setting(value);
    srcIpcNetwork.setSpo2Setting(value);
    srcIpcAlarm.setSpo2Setting(value);
    srcIpcRecorder.setSpo2Setting(value);
    srcIpcUiS.setSpo2Setting(value);

}

void Cu::getUIRESPSetting(RepRespSetting value)
{
    srcIpcAnalogBoard.setRespSetting(value);
    srcIpcNetwork.setRespSetting(value);
    srcIpcAlarm.setRespSetting(value);
    srcIpcRecorder.setRespSetting(value);
    srcIpcUiS.setRespSetting(value);
}

void Cu::getUITEMPSetting(RepTempSetting value)
{
    srcIpcNetwork.setTempSetting(value);
    srcIpcAlarm.setTempSetting(value);
    srcIpcRecorder.setTempSetting(value);
}

void Cu::getUIGASSetting(RepGasSetting value)
{

    srcIpcAnalogBoard.setGasSetting (value);
    srcIpcSigProc.setGasSetting (value);
    srcIpcAlarm.setGasSetting (value);
    srcIpcNetwork.setGasSetting (value);
    srcIpcUiS.setGasSetting (value);
}

void Cu::getUIBFASetting(RepBfaSetting value)
{
    srcIpcAlarm.setBfaSetting (value);
}

void Cu::getUIAlarmEcgSetting(RepAlarmEcgSetting value)
{
    srcIpcAlarm.setAlarmEcgSetting(value);
    srcIpcNetwork.setAlarmEcgSetting(value);
    srcIpcSigProc.setAlarmEcgSetting(value);
}

void Cu::getUIAlarmNibpSetting(RepAlarmNibpSetting value)
{
    srcIpcAlarm.setAlarmNibpSetting (value);
    srcIpcNetwork.setAlarmNibpSetting (value);
}

void Cu::getUIAlarmSpo2Setting(RepAlarmSpo2Setting value)
{
    srcIpcAlarm.setAlarmSpo2Setting (value);
    srcIpcNetwork.setAlarmSpo2Setting (value);
}

void Cu::getUIAlarmIBP1Setting(RepAlarmIbpSetting value)
{
    srcIpcAlarm.setAlarmIBP1Setting(value);
    srcIpcNetwork.setAlarmIbp1Setting(value);

}
void Cu::getUIAlarmIBP2Setting(RepAlarmIbpSetting value)
{
    srcIpcAlarm.setAlarmIBP2Setting(value);
    srcIpcNetwork.setAlarmIbp2Setting(value);

}
void Cu::getUIAlarmIBP3Setting(RepAlarmIbpSetting value)
{
    srcIpcAlarm.setAlarmIBP3Setting(value);

}
void Cu::getUIAlarmIBP4Setting(RepAlarmIbpSetting value)
{
    srcIpcAlarm.setAlarmIBP3Setting(value);
}

void Cu::getUIAlarmTempSetting(RepAlarmTempSetting value)
{
    srcIpcAlarm.setAlarmTempSetting (value);
    srcIpcNetwork.setAlarmTempSetting (value);

}

void Cu::getUIAlarmRespSetting(RepAlarmRespSetting value)
{
    srcIpcAlarm.setAlarmRespSetting (value);
    srcIpcNetwork.setAlarmRespSetting (value);
}

void Cu::getUIAlarmGasSetting(RepAlarmGasSetting value)
{
    srcIpcAlarm.setAlarmGasSetting (value);
    srcIpcNetwork.setAlarmGasSetting (value);
}

void Cu::getUIAlarmBfaSetting(RepAlarmBfaSetting value)
{
    srcIpcAlarm.setAlarmBfaSetting (value);
}
void Cu::getUIAlarmSetting(RepAlarmSetting value)
{
    srcIpcAlarm.setAlarmSetting (value);
}

void Cu::getUIRecorderSetting(RepRecorderSetting value)
{
    srcIpcRecorder.setRecorderSetting (value);
}

void Cu::getUINIBPListSetting(RepNIBPListSetting value)
{
    srcIpcRecorder.setNIBPListSetting (value);
}

void Cu::getUILayout(RepLayout value)
{
    srcIpcUiS.setLayout (value);
}

void Cu::getUIVolume(RepVolume value)
{
    srcIpcPrph.setVolume (value);
}

void Cu::getUIBrightness(RepBrightness value)
{
    srcIpcPrph.setBrightness (value);
}

void Cu::getUIFirewall(RepFirewallSetting value)
{
    srcIpcNetwork.setFirewallSetting (value);
}

void Cu::getUIWifi(RepWifiSetting value)
{
    srcIpcNetwork.setWifiSetting (value);
}
void Cu::initialized(bool Initialized)
{


    srcIpcAnalogBoard.setInitialized(Initialized);
    srcIpcSigProc.setInitialized(Initialized);
    srcIpcAlarm.setInitialized(Initialized);
    srcIpcUi.setInitialized(Initialized);
    srcIpcUiS.setInitialized(Initialized);
    srcIpcNetwork.setInitialized(Initialized);
    srcIpcPrph.setInitialized(Initialized);
    srcIpcDB.setInitialized(Initialized);
    srcIpcRecorder.setInitialized(Initialized);



//    QTimer::singleShot(3000, [](){
//        QProcess::startDetached("sudo", QStringList() << "plymouth" << "quit");

//    });

}

void Cu::getUIDBComData(RepDBCom value)
{
    srcIpcDB.setDBCom (value);
}

void Cu::getUINotifierData(RepNotifier value)
{
    srcIpcPrph.setAlarmNotifier (value);
}

