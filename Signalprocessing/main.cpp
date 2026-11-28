#include <QCoreApplication>
#include "MetaTypeRegistrar.h"
#include "rep_ipcclient_replica.h"
#include "remoteclients.h"

#include "module/nibp.h"
#include "module/ecg.h"
#include "module/resp.h"
#include "module/ibp.h"
#include "module/co.h"
#include "module/spo2.h"
#include "module/gas.h"
#include "module/bfa.h"

template <class T>
void initConnections(Ecg &ecg,Ibp &ibp,Co &co,Gas &gas,Bfa &bfa, QSharedPointer<T> &ptr)
{
    QObject::connect(ptr.data(), &T::InitializedChanged, [ptr,  &ecg,  &ibp, &co, &gas, &bfa](bool initialized) {
        if (initialized) {
            qDebug() << "Replica is initialized and ready to use!";

            QTimer::singleShot(0, [&ecg]() {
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
                mydata.setInfoSignalProc(myinfo);

                Q_EMIT ecg.sendOutDeviceData(mydata);
            });

            // Connect signals to send data to the server
            QObject::connect(&ecg, &Ecg::sendOutDeviceData, ptr.data(), &T::sendDeviceSetting);

            QObject::connect(&ecg, &Ecg::sendOutEcgParamData, ptr.data(), &T::sendEcgParamData);

            QObject::connect(&ibp, &Ibp::sendOutIBP1SignalData, ptr.data(), &T::sendIbp1Data,Qt::QueuedConnection);
            QObject::connect(&ibp, &Ibp::sendOutIBP2SignalData, ptr.data(), &T::sendIbp2Data,Qt::QueuedConnection);
            QObject::connect(&ibp, &Ibp::sendOutIBP3SignalData, ptr.data(), &T::sendIbp3Data,Qt::QueuedConnection);
            QObject::connect(&ibp, &Ibp::sendOutIBP4SignalData, ptr.data(), &T::sendIbp4Data,Qt::QueuedConnection);
            QObject::connect(&ibp, &Ibp::sendOutIBP1ParamData, ptr.data(), &T::sendIbp1ParamData);
            QObject::connect(&ibp, &Ibp::sendOutIBP2ParamData, ptr.data(), &T::sendIbp2ParamData);
            QObject::connect(&ibp, &Ibp::sendOutIBP3ParamData, ptr.data(), &T::sendIbp3ParamData);
            QObject::connect(&ibp, &Ibp::sendOutIBP4ParamData, ptr.data(), &T::sendIbp4ParamData);

            QObject::connect(&co,  &Co::sendOutCOData, ptr.data(), &T::sendCoData);

            QObject::connect(&gas, &Gas::sendOutGasData, ptr.data(), &T::sendGasData,Qt::QueuedConnection);
            QObject::connect(&gas, &Gas::sendOutGasParamData, ptr.data(), &T::sendGasParamData);

            QObject::connect(&bfa, &Bfa::sendOutBFAData, ptr.data(), &T::sendBfaData);

            // Connect signals to receive data from the server
            QObject::connect(ptr.data(), &T::PatientSettingChanged, &ibp, &Ibp::getPatientSettingData);
            QObject::connect(ptr.data(), &T::DeviceSettingChanged, &ibp, &Ibp::getIDeviceSettingData);
            QObject::connect(ptr.data(), &T::PatientSettingChanged, &ecg, &Ecg::getPatientSettingData);
            QObject::connect(ptr.data(), &T::DeviceSettingChanged, &ecg, &Ecg::getIDeviceSettingData);
            QObject::connect(ptr.data(), &T::RawEcgDataChanged, &ecg, &Ecg::getRawEcgData);
            QObject::connect(ptr.data(), &T::RawEcgRawChosenChanged, &ecg, &Ecg::getRawEcgChosenData);
            QObject::connect(ptr.data(), &T::EcgSettingChanged, &ecg, &Ecg::getECGSettingData);
            QObject::connect(ptr.data(), &T::EcgFlagChanged, &ecg, &Ecg::getECGFlagData);
            QObject::connect(ptr.data(), &T::AlarmEcgSettingChanged, &ecg, &Ecg::getAlarmEcgSettingData);
            QObject::connect(ptr.data(), &T::Ibp1DataChanged, &ibp, &Ibp::getIBP1Data,Qt::QueuedConnection);
            QObject::connect(ptr.data(), &T::Ibp2DataChanged, &ibp, &Ibp::getIBP2Data,Qt::QueuedConnection);
            QObject::connect(ptr.data(), &T::Ibp3DataChanged, &ibp, &Ibp::getIBP3Data,Qt::QueuedConnection);
            QObject::connect(ptr.data(), &T::Ibp4DataChanged, &ibp, &Ibp::getIBP4Data,Qt::QueuedConnection);
            QObject::connect(ptr.data(), &T::Ibp1SettingChanged, &ibp, &Ibp::getIBP1SettingData);
            QObject::connect(ptr.data(), &T::Ibp2SettingChanged, &ibp, &Ibp::getIBP2SettingData);
            QObject::connect(ptr.data(), &T::Ibp3SettingChanged, &ibp, &Ibp::getIBP3SettingData);
            QObject::connect(ptr.data(), &T::Ibp4SettingChanged, &ibp, &Ibp::getIBP4SettingData);
            QObject::connect(ptr.data(), &T::CoDataChanged, &co, &Co::getCOData);
            QObject::connect(ptr.data(), &T::GasDataChanged, &gas, &Gas::getGasData,Qt::QueuedConnection);
            QObject::connect(ptr.data(), &T::GasParamDataChanged, &gas, &Gas::getGasParamData);
            QObject::connect(ptr.data(), &T::GasSettingChanged, &gas, &Gas::getGasSettingData);
            QObject::connect(ptr.data(), &T::BfaDataChanged, &bfa, &Bfa::getBFAData);
        } else {
            qDebug() << "Replica is not fully initialized yet!";
        }
    });

}

int main(int argc, char *argv[])
{
    //  freopen("/dev/null", "w", stderr);

    QCoreApplication a(argc, argv);
    SharedLib::registerMetaTypes();




  //  Nibp nibp;
    Ecg ecg;
  //  Resp resp;
    Ibp ibp;
    Co co;
 //   Spo2 spo2;
    Gas gas;
    Bfa bfa;


    RemoteClients<IpcSigProcReplica> RemoteClient;
    //RemoteClient.initInSecure("127.0.0.1", 65212);
    RemoteClient.initSecure("127.0.0.1", 65212);
    initConnections(ecg,ibp,co,gas,bfa, RemoteClient.getNodePtr());

    return a.exec();
}

