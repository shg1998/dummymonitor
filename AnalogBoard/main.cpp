
#include <QString>

#include <QSslSocket>

#include "SharedClock.h"
#include "module/nmt.h"
#include "rep_ipcclient_replica.h"
#include "remoteclients.h"

#include "module/smm.h"
#include "module/nibp.h"
#include "module/gas.h"
#include "module/bfa.h"
#include "module/o3.h"
#include "MetaTypeRegistrar.h"

template <class T>
void initConnections(SMM &Smm, NIBP &Nibp, GAS &Gas, BFA &Bfa, QSharedPointer<T> &ptr)
{



    QObject::connect(ptr.data(), &T::InitializedChanged, [ptr, &Smm, &Nibp, &Gas, &Bfa](bool initialized) {
        if (initialized) {
            qDebug() << "Replica is initialized and ready to use!";

            QTimer::singleShot(0, [&Smm]() {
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
                mydata.setInfoAnalogBoards(myinfo);

                Q_EMIT Smm.sendDeviceData(mydata);
            });

            //*** send to server
            QObject::connect(&Smm,  &SMM::sendDeviceData,      ptr.data(), &T::sendDeviceSetting);
            QObject::connect(&Nibp, &NIBP::sendOutNIBPData,    ptr.data(), &T::sendNibpData);
            QObject::connect(&Nibp, &NIBP::sendOutNIBPRtcpData,ptr.data(), &T::sendNibpRtcpData);
            QObject::connect(&Nibp, &NIBP::sendOutNIBPSetting, ptr.data(), &T::sendNibpSetting);
            QObject::connect(&Smm,  &SMM::sendEcgFlag,         ptr.data(), &T::sendEcgFlag);
            QObject::connect(&Smm,  &SMM::sendOutRawECG,       ptr.data(), &T::sendEcgRowData);
            QObject::connect(&Smm,  &SMM::sendOutRawECGIIData, ptr.data(), &T::sendEcgRowIIData);
            QObject::connect(&Smm,  &SMM::sendOutEcgData,      ptr.data(), &T::sendEcgData,Qt::QueuedConnection);
            QObject::connect(&Smm,  &SMM::sendOutRESPData,     ptr.data(), &T::sendRespData,Qt::QueuedConnection);
            QObject::connect(&Smm,  &SMM::sendOutRESPParamData,ptr.data(), &T::sendRespParamData);
            QObject::connect(&Smm,  &SMM::sendOutRespFlag,     ptr.data(), &T::sendRespFlag);
            QObject::connect(&Smm,  &SMM::sendOutTempData,     ptr.data(), &T::sendTempData);
            QObject::connect(&Smm,  &SMM::sendOutIBP1Data,     ptr.data(), &T::sendIbp1Data,Qt::QueuedConnection);
            QObject::connect(&Smm,  &SMM::sendOutIBP2Data,     ptr.data(), &T::sendIbp2Data,Qt::QueuedConnection);
            QObject::connect(&Smm,  &SMM::sendOutIBP3Data,     ptr.data(), &T::sendIbp3Data,Qt::QueuedConnection);
            QObject::connect(&Smm,  &SMM::sendOutIBP4Data,     ptr.data(), &T::sendIbp4Data,Qt::QueuedConnection);
            QObject::connect(&Smm,  &SMM::sendOutCOData,       ptr.data(), &T::sendCoData);
            QObject::connect(&Smm,  &SMM::sendOutRAINBOWData,  ptr.data(), &T::sendRainbowData);
            QObject::connect(&Smm,  &SMM::sendOutSpo2SignalData,ptr.data(), &T::sendSpO2SignalData,Qt::QueuedConnection);
            QObject::connect(&Smm,  &SMM::sendOutSpo2ParamData,ptr.data(), &T::sendSpO2ParamData);
            QObject::connect(&Gas,  &GAS::sendOutGASData,      ptr.data(), &T::sendGasData,Qt::QueuedConnection);
            QObject::connect(&Gas,  &GAS::sendOutGASParamData, ptr.data(), &T::sendGasParamData);
            QObject::connect(&Bfa,  &BFA::sendOutBFAData,      ptr.data(), &T::sendBfaData);


            //*** receive from server
            QObject::connect(ptr.data(), &T::DeviceSettingChanged,  &Nibp, &NIBP::DeviceStatus,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::PatientSettingChanged, &Nibp, &NIBP::PatientSetting,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::NibpSettingChanged,    &Nibp, &NIBP::NibpSetting,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::DeviceSettingChanged,  &Smm,  &SMM:: DeviceStatus,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::PatientSettingChanged, &Smm,  &SMM:: PatientSetting,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::EcgSettingChanged,     &Smm,  &SMM:: ECGSetting,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::Spo2SettingChanged,    &Smm,  &SMM:: SPO2Setting,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::RespSettingChanged,    &Smm,  &SMM:: RESPSetting,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::DeviceSettingChanged,  &Gas,  &GAS:: DeviceStatus,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::DeviceSettingChanged,  &Bfa,  &BFA:: DeviceStatus,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::GasSettingChanged,     &Gas,  &GAS:: getGasSettingData,Qt::DirectConnection);


            // Apply patient category before ECG configuration.
            Nibp.PatientSetting(ptr->PatientSetting());
            Smm.PatientSetting(ptr->PatientSetting());

            Nibp.NibpSetting(ptr->NibpSetting());
            Smm.ECGSetting(ptr->EcgSetting());
            Smm.SPO2Setting(ptr->Spo2Setting());
            Smm.RESPSetting(ptr->RespSetting());

        } else {
            qDebug() << "Replica is not fully initialized yet!";
        }
    });

}

int main(int argc, char *argv[])
{
    // freopen("/dev/null", "w", stderr);

    QCoreApplication a(argc, argv);

    SharedLib::registerMetaTypes();

    SharedClockNowMs();

    SMM Smm;
    Smm.Run();

    NIBP Nibp;
    Nibp.Run();

    GAS Gas;
    Gas.Run();

    BFA Bfa;
    Bfa.Run();

    O3 o3;
    // o3.Run();

//    NMT nmt;
//    nmt.Run();

    RemoteClients<IpcAnalogBoardsReplica> RemoteClient;
    //RemoteClient.initInSecure("127.0.0.1", 65212);
    RemoteClient.initSecure("127.0.0.1", 65212);
    initConnections(Smm, Nibp, Gas, Bfa , RemoteClient.getNodePtr());

    return a.exec();
}
