#include <QCoreApplication>
#include "DataSource/module/alarm.h"
#include "DataSource/module/alarmlimits.h"
#include "DataSource/module/temp.h"
#include "MetaTypeRegistrar.h"
#include "rep_ipcclient_replica.h"
#include "remoteclients.h"

#include "DataSource/module/nibp.h"
#include "DataSource/module/ecg.h"
#include "DataSource/module/resp.h"
#include "DataSource/module/ert.h"
#include "DataSource/module/ibp.h"
#include "DataSource/module/co.h"
#include "DataSource/module/spo2.h"
#include "DataSource/module/gas.h"
#include "DataSource/module/bfa.h"
#include "DataSource/network/network.h"
//#include "DataSource/network/udp.h"
#include "DataSource/network/tcp.h"
#include "DataSource/dsdevice.h"
template <class T>
void initConnections(DSDevice &dsDevice,Network &network,TCP &tcp,Nibp &nibp,Ecg &ecg,Resp &resp,Temp &temp,Ert &ert,Ibp &ibp,Co &co,Spo2 &spo2,Gas &gas,Bfa &bfa,Alarm &alarm,AlarmLimits &limits, QSharedPointer<T> &ptr)
{
    QObject::connect(ptr.data(), &T::InitializedChanged, [ptr, &dsDevice,&network,&tcp,&nibp, &ecg, &resp,&temp, &ibp, &ert,&co, &spo2, &gas, &bfa,&alarm,&limits](bool initialized) {
        if (initialized) {
            qDebug() << "Replica is initialized and ready to use!";
            QTimer::singleShot(100, &network, [&network](){
                network.sendNetworkResult();
            });

            QTimer::singleShot(0, [&dsDevice]() {
                static bool executed = false;
                if (executed) return;
                executed = true;

                QString version = QString("Version %1.%2.%3 (Build %4)")
                        .arg(APP_MAJOR)
                        .arg(APP_MINOR)
                        .arg(APP_BUILD)
                        .arg(BUILD_TIME);

                qDebug() << "📢 "<<version;

                RepDeviceSetting mydata;
                QMap<QString, QString> myinfo;
                myinfo.insert("Version", version);
                mydata.setInfoNetwork(myinfo);

                Q_EMIT dsDevice.sendDeviceData(mydata);
            });
            // The connections are made only once. The replica can be initialized again (backend restart) and a
            // second set of connections would deliver every sample twice.
            static bool wired = false;
            if (!wired) {
                wired = true;
                //*** send to server
                QObject::connect(&dsDevice,  &DSDevice::sendDeviceData,ptr.data(), &T::sendDeviceSetting);
                QObject::connect(&network,  &Network::sendOutNetworkData,ptr.data(), &T::sendNetworkData);

                //*** internal lib connection
                QObject::connect(&tcp,  &TCP::onDisconnectSocket,&network, &Network::onDisconnectSocket);
                QObject::connect(&tcp,  &TCP::centralConnectionChanged,&network, &Network::setCentralConnected);
                // the Central does not list this bedside any more : the TCP link is dead
                QObject::connect(&network, &Network::centralLinkStale, &tcp, &TCP::dropConnections);
                // the address of this bedside was changed : only the links that were made before are dead
                QObject::connect(&network, &Network::dropLinksBefore, &tcp, &TCP::dropConnectionsBefore);
                //*** receive from server
                QObject::connect(ptr.data(), &IpcDTSMNReplica::DeviceSettingChanged,  &dsDevice, &DSDevice::getDeviceSetting);//Demo
                QObject::connect(ptr.data(), &IpcDTSMNReplica::DeviceSettingChanged,  &tcp, [&tcp](RepDeviceSetting value) {
                    tcp.setStandby(value.standby());
                });
                QObject::connect(ptr.data(), &IpcDTSMNReplica::NetworkSettingChanged, &network,  &Network ::getNetworkSetting);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::FirewallSettingChanged, &network,  &Network ::getFirewallSetting);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::WifiSettingChanged, &network,      &Network ::getWifiSetting);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::PatientSettingChanged, &network,  &Network::getPatientSetting);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::NetworkSettingChanged, &tcp,      &TCP ::getNetworkSetting);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::PatientSettingChanged, &tcp,      &TCP::getPatientSetting);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::EcgResultChanged,      &ecg,      &Ecg ::getEcgResult);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::EcgParamResultChanged, &ecg,      &Ecg ::getEcgResultParam);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::EcgSettingChanged,     &ecg,      &Ecg ::getECGSettingData);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::SpO2ResultChanged,     &spo2,     &Spo2::getSpo2Result);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::SpO2ParamResultChanged,&spo2,     &Spo2::getSpo2ResultParam);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::Spo2SettingChanged,    &spo2,     &Spo2::getSpo2SettingData);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::NibpResultChanged,     &nibp,     &Nibp::getNibpResult);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::NibpSettingChanged,    &nibp,     &Nibp::getNibpSettingData);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::RespResultChanged,     &resp,     &Resp::getRespResult);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::RespParamResultChanged,&resp,     &Resp::getRespParamResult);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::RespSettingChanged,    &resp,     &Resp::getRespSettingData);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::TempResultChanged,     &temp,     &Temp::getTempResult);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::TempSettingChanged,    &temp,     &Temp::getTempSettingData);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::Ibp1ResultChanged,     &ibp,      &Ibp ::getIBP1Result);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::Ibp2ResultChanged,     &ibp,      &Ibp ::getIBP2Result);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::Ibp3ResultChanged,     &ibp,      &Ibp ::getIBP3Result);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::Ibp4ResultChanged,     &ibp,      &Ibp ::getIBP4Result);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::Ibp1SettingChanged,    &ibp,      &Ibp ::getIBP1SettingData);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::Ibp2SettingChanged,    &ibp,      &Ibp ::getIBP2SettingData);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::Ibp3SettingChanged,    &ibp,      &Ibp ::getIBP3SettingData);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::Ibp4SettingChanged,    &ibp,      &Ibp ::getIBP4SettingData);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::Ibp1SignalChanged,     &ibp,      &Ibp ::getIBP1Signal);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::Ibp2SignalChanged,     &ibp,      &Ibp ::getIBP2Signal);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::AlarmChanged,          &alarm,    &Alarm ::getAlarmResult);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::NibpRtcpResultChanged, &nibp,     &Nibp::getNibpRtcpResult);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::GasResultChanged,      &gas,      &Gas::getGasResult);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::GasParamResultChanged, &gas,      &Gas::getGasParamResult);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::GasSettingChanged,     &gas,      &Gas::getGasSettingData);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::AlarmEcgSettingChanged,  &limits, &AlarmLimits::getAlarmEcgSetting);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::AlarmNibpSettingChanged, &limits, &AlarmLimits::getAlarmNibpSetting);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::AlarmSpo2SettingChanged, &limits, &AlarmLimits::getAlarmSpo2Setting);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::AlarmIbp1SettingChanged, &limits, &AlarmLimits::getAlarmIbp1Setting);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::AlarmIbp2SettingChanged, &limits, &AlarmLimits::getAlarmIbp2Setting);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::AlarmTempSettingChanged, &limits, &AlarmLimits::getAlarmTempSetting);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::AlarmRespSettingChanged, &limits, &AlarmLimits::getAlarmRespSetting);
                QObject::connect(ptr.data(), &IpcDTSMNReplica::AlarmGasSettingChanged,  &limits, &AlarmLimits::getAlarmGasSetting);

                // a command of the Central (NIBP start / stop) is executed by the UI
                QObject::connect(&tcp, &TCP::remoteCommand, ptr.data(), [ptr](int target, int command) {
                    RepRemoteCommand remote;
                    remote.setTimestamp(QDateTime::currentMSecsSinceEpoch());
                    remote.setTarget(target);
                    remote.setCommand(command);
                    ptr.data()->sendRemoteCommand(remote);
                });
            }

            // values that were already present when the replica was initialized produce no change signal
            const RepPatientSetting patient = ptr.data()->PatientSetting();
            if (patient.timestamp() > 0) {
                network.getPatientSetting(patient);
                tcp.getPatientSetting(patient);
            }
            ecg.getECGSettingData(ptr.data()->EcgSetting());
            spo2.getSpo2SettingData(ptr.data()->Spo2Setting());
            resp.getRespSettingData(ptr.data()->RespSetting());
            ibp.getIBP1SettingData(ptr.data()->Ibp1Setting());
            ibp.getIBP2SettingData(ptr.data()->Ibp2Setting());
            gas.getGasSettingData(ptr.data()->GasSetting());
            limits.getAlarmEcgSetting(ptr.data()->AlarmEcgSetting());
            limits.getAlarmNibpSetting(ptr.data()->AlarmNibpSetting());
            limits.getAlarmSpo2Setting(ptr.data()->AlarmSpo2Setting());
            limits.getAlarmIbp1Setting(ptr.data()->AlarmIbp1Setting());
            limits.getAlarmIbp2Setting(ptr.data()->AlarmIbp2Setting());
            limits.getAlarmTempSetting(ptr.data()->AlarmTempSetting());
            limits.getAlarmRespSetting(ptr.data()->AlarmRespSetting());
            limits.getAlarmGasSetting(ptr.data()->AlarmGasSetting());
            // the Central connection is always on : it is started at boot whatever the saved flag is
            RepNetworkSetting networkSetting = ptr.data()->NetworkSetting();
            networkSetting.setIsCentral(true);
            network.restoreFromSettings(networkSetting);
            tcp.getNetworkSetting(networkSetting);

        } else {
            qDebug() << "Replica is not fully initialized yet!";
        }
    });
}

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    SharedLib::registerMetaTypes();



    Network network;
    // UDP udp;
    TCP tcp;

    DSDevice dsDevice;
    Nibp nibp;
    Ecg ecg;
    Resp resp;
    Temp temp;
    Ert ert;
    Ibp ibp;
    Co co;
    Spo2 spo2;
    Gas gas;
    Bfa bfa;
    Alarm alarm;
    AlarmLimits limits;

    RemoteClients<IpcDTSMNReplica> RemoteClient;
    //RemoteClient.initInSecure("127.0.0.1", 65212);
    RemoteClient.initSecure("127.0.0.1", 65212);
    initConnections(dsDevice,network,tcp,nibp,ecg,resp,temp,ert,ibp,co,spo2,gas,bfa,alarm,limits, RemoteClient.getNodePtr());


    return a.exec();
}
