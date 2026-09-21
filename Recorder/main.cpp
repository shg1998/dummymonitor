#include <QCoreApplication>
#include "MetaTypeRegistrar.h"
#include "rep_ipcclient_replica.h"
#include "remoteclients.h"
#include "recorder.h"
#include "module/nibp.h"
#include "module/ecg.h"
#include "module/resp.h"
#include "module/resp.h"
#include "module/co.h"
#include "module/spo2.h"
#include "module/gas.h"
#include "module/bfa.h"
#include "module/temp.h"
#include "module/ibp.h"

template <class T>
void initConnections(Recorder &rec,Nibp &nibp,Ecg &ecg,Resp &resp,Temp &temp,Ibp &ibp,Co &co,Spo2 &spo2,Gas &gas,Bfa &bfa,QSharedPointer<T> &ptr)
{
    qDebug() << "REC...";
    QObject::connect(ptr.data(), &T::InitializedChanged, [ptr, &rec,&ecg, &nibp, &spo2, &resp, &temp, &ibp, &gas](bool initialized) {
        if (initialized) {
            qDebug() << "REC Replica is initialized and ready to use!";

            QTimer::singleShot(0, [&rec]() {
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
                mydata.setInfoRec(myinfo);

                Q_EMIT rec.sendOutDeviceData(mydata);
            });

            QObject::connect(&rec, &Recorder::sendOutDeviceData, ptr.data(), &T::sendDeviceSetting);
            QObject::connect(&rec, &Recorder::sendRecorderSetting, ptr.data(), &T::sendRecorderSetting);



            //*** receive from server
            QObject::connect(ptr.data(), &T::DeviceSettingChanged,   &rec,  &Recorder::getDeviceSetting);
            QObject::connect(ptr.data(), &T::PatientSettingChanged,  &rec,  &Recorder::getPatientSetting);
            QObject::connect(ptr.data(), &T::RecorderSettingChanged, &rec,  &Recorder::getRecorderSetting);
            QObject::connect(ptr.data(), &T::NIBPListSettingChanged, &rec,  &Recorder::getNIBPListSetting);
            QObject::connect(ptr.data(), &T::DBComChanged,           &rec,  &Recorder::getNIBPList);
            QObject::connect(ptr.data(), &T::EcgResultChanged,       &ecg,       &Ecg  ::getEcgResult);
            QObject::connect(ptr.data(), &T::EcgParamResultChanged,  &ecg,       &Ecg  ::getEcgResultParam);
            QObject::connect(ptr.data(), &T::EcgSettingChanged,      &ecg,       &Ecg  ::getECGSettingData);
            QObject::connect(ptr.data(), &T::NibpResultChanged,      &nibp,      &Nibp ::getNibpResult);
            QObject::connect(ptr.data(), &T::NibpSettingChanged,     &nibp,      &Nibp ::getNibpSetting);
            QObject::connect(ptr.data(), &T::SpO2ResultChanged,      &spo2,      &Spo2::getSpo2Result);
            QObject::connect(ptr.data(), &T::SpO2ParamResultChanged, &spo2,      &Spo2::getSpo2ResultParam);
            QObject::connect(ptr.data(), &T::Spo2SettingChanged,     &spo2,      &Spo2::getSpo2SettingData);
            QObject::connect(ptr.data(), &T::RespResultChanged,      &resp, &Resp ::getResp);
            QObject::connect(ptr.data(), &T::RespSettingChanged,     &resp, &Resp ::getRespSetting);
            QObject::connect(ptr.data(), &T::TempResultChanged,      &temp, &Temp ::getTempResultParam);
            QObject::connect(ptr.data(), &T::TempSettingChanged,     &temp, &Temp ::getTempSettingData);
            QObject::connect(ptr.data(), &T::Ibp1ResultChanged,      &ibp,  &Ibp ::getIBP1Result);
            QObject::connect(ptr.data(), &T::Ibp1ParamResultChanged, &ibp,  &Ibp ::getIBP1ParamResult);
            QObject::connect(ptr.data(), &T::Ibp2ResultChanged,      &ibp,  &Ibp ::getIBP2Result);
            QObject::connect(ptr.data(), &T::Ibp2ParamResultChanged, &ibp,  &Ibp ::getIBP2ParamResult);
            QObject::connect(ptr.data(), &T::GasDataChanged,         &gas, &Gas ::getGasResult);
            QObject::connect(ptr.data(), &T::GasParamDataChanged,    &gas, &Gas ::getGasParamData);
            QObject::connect(&ecg, &Ecg::newEcgData, &rec, &Recorder::onNewECG);
            QObject::connect(&ibp, &Ibp::newIBP1WaveData, &rec, &Recorder::onNewIBP1Wave);
            QObject::connect(&ibp, &Ibp::newIBP2WaveData, &rec, &Recorder::onNewIBP2Wave);
            QObject::connect(&spo2, &Spo2::newSpO2WaveData, &rec, &Recorder::onNewSpO2Wave);
            QObject::connect(&resp, &Resp::newRespWaveData, &rec, &Recorder::onNewRespWave);
            QObject::connect(&gas, &Gas::newGasWaveData, &rec, &Recorder::onNewGasWave);




        } else {
            qDebug() << "Replica is not fully initialized yet!";
        }
    });

}

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    SharedLib::registerMetaTypes();

    Ecg ecg;
    Nibp nibp;
    Resp resp;
    Temp temp;
    Ibp ibp;
    Co co;
    Spo2 spo2;
    Gas gas;
    Bfa bfa;
    Recorder rec(&ecg, &temp, &nibp, &ibp, &spo2, &resp, &gas);



    RemoteClients<IpcRecorderReplica> RemoteClient;
    //RemoteClient.initInSecure("127.0.0.1", 65212);
    RemoteClient.initSecure("127.0.0.1", 65212);
    initConnections(rec,nibp,ecg,resp,temp,ibp,co,spo2,gas,bfa,RemoteClient.getNodePtr());

    return a.exec();
}
