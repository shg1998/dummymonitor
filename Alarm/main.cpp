#include <QCoreApplication>
#include "MetaTypeRegistrar.h"
#include "mgmt/alarmsMgmt.h"
#include "rep_ipcclient_replica.h"
#include "remoteclients.h"

#include "dsdevice.h"
#include "module/nibp.h"
#include "module/ecg.h"
#include "module/resp.h"
#include "module/temp.h"
#include "module/ibp.h"
#include "module/co.h"
#include "module/spo2.h"
#include "module/gas.h"
#include "module/bfa.h"
#include "module/st.h"
#include "mgmt/alarmsMgmt.h"
#include "module/heartratealarm.h"
#include "module/batteryalarm.h"







template <class T>
void initConnections(DSDevice &dsdevice,Nibp &nibp,Ecg &ecg, HeartRateAlarm &rateAlarm, Resp &resp,Temp &temp,Ibp &ibp,Co &co,Spo2 &spo2,Gas &gas,Bfa &bfa,AlarmsMgmt &alarmsMgmt, Arr &arr, St &st, BatteryAlarm &batteryAlarm, QSharedPointer<T> &ptr)
{
    QObject::connect(ptr.data(), &T::InitializedChanged, [ptr, &dsdevice,&nibp, &ecg, &rateAlarm, &resp, &temp,&ibp, &co, &spo2, &gas, &bfa,&alarmsMgmt,&arr,&st,&batteryAlarm](bool initialized) {
        if (initialized) {
            qDebug() << "Replica is initialized and ready to use!";
            alarmsMgmt.startThread();


            QTimer::singleShot(0, [&dsdevice]() {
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
                mydata.setInfoAlarm(myinfo);

                Q_EMIT dsdevice.sendOutDeviceData(mydata);
            });

            QObject::connect(
                &ecg,
                &Ecg::sendRateCandidates,
                &rateAlarm,
                &HeartRateAlarm::getEcgCandidates,
                Qt::UniqueConnection
            );

            QObject::connect(
                &rateAlarm,
                &HeartRateAlarm::sendRateAlarmBoard,
                &alarmsMgmt,
                &AlarmsMgmt::getAlarmBoard,
                Qt::UniqueConnection
            );

            QObject::connect(
                ptr.data(),
                &T::EcgSettingChanged,
                &rateAlarm,
                &HeartRateAlarm::getSourceSetting,
                Qt::UniqueConnection
            );

            QObject::connect(
                ptr.data(),
                &T::AlarmEcgSettingChanged,
                &rateAlarm,
                &HeartRateAlarm::getAlarmSetting,
                Qt::UniqueConnection
            );

            QObject::connect(
                ptr.data(),
                &T::RainbowDataChanged,
                &rateAlarm,
                &HeartRateAlarm::getSpo2Rate,
                Qt::UniqueConnection
            );

            QObject::connect(
                ptr.data(),
                &T::Ibp1ResultChanged,
                &rateAlarm,
                &HeartRateAlarm::getIbp1Rate,
                Qt::UniqueConnection
            );

            QObject::connect(
                ptr.data(),
                &T::Ibp2ResultChanged,
                &rateAlarm,
                &HeartRateAlarm::getIbp2Rate,
                Qt::UniqueConnection
            );

            // modules -> alarmsMgmt
            QObject::connect(&ecg,&Ecg::sendECGAlarmBoard,&alarmsMgmt, &AlarmsMgmt::getAlarmBoard);
            QObject::connect(&spo2,&Spo2::sendSPO2AlarmBoard,&alarmsMgmt, &AlarmsMgmt::getAlarmBoard);
            QObject::connect(&nibp,&Nibp::sendNIBPAlarmBoard,&alarmsMgmt, &AlarmsMgmt::getAlarmBoard);
            //QObject::connect(&resp,&Resp::sendRESPAlarmBoard,&alarmsMgmt, &AlarmsMgmt::getAlarmBoard);     // resp merged into gas...
            QObject::connect(&gas,&Gas::sendRESPAlarmBoard,&alarmsMgmt, &AlarmsMgmt::getAlarmBoard);
            QObject::connect(&temp,&Temp::sendTEMPAlarmBoard,&alarmsMgmt, &AlarmsMgmt::getAlarmBoard);
            QObject::connect(&ibp,&Ibp::sendIBPAlarmBoard,&alarmsMgmt, &AlarmsMgmt::getAlarmBoard);
            QObject::connect(&gas,&Gas::sendGasAlarmBoard,&alarmsMgmt, &AlarmsMgmt::getAlarmBoard);
            QObject::connect(&bfa,&Bfa::sendBfaAlarmBoard,&alarmsMgmt, &AlarmsMgmt::getAlarmBoard);
            QObject::connect(&batteryAlarm,&BatteryAlarm::sendBatteryAlarmBoard,&alarmsMgmt, &AlarmsMgmt::getAlarmBoard, Qt::UniqueConnection);

            // ARRHYTHMIA-ECG BINDING
            QObject::connect(&ecg, &Ecg::sendArrAlarmConditions, &arr, &Arr::getArrFlagConditions);
            QObject::connect(&arr, &Arr::sendArrAlarmConditionToECG, &ecg, &Ecg::getArrAlarmCondition);

            // ST-ECG BINDING
            QObject::connect(&ecg, &Ecg::sendStAlarmConditions, &st, &St::getStConditions);
            QObject::connect(&st,  &St::sendStAlarmConditionToECG, &ecg, &Ecg::getStAlarmCondition);

            // device -> services (demo & discharge)
            QObject::connect(&dsdevice,&DSDevice::sendDemoStatus,&alarmsMgmt, &AlarmsMgmt::getDemoStatus);
            QObject::connect(&dsdevice,&DSDevice::sendDischarge,&alarmsMgmt, &AlarmsMgmt::getDischargeStatus);
            QObject::connect(&dsdevice,&DSDevice::sendStandby,&alarmsMgmt, &AlarmsMgmt::getStandbyStatus);

            //*** send to server
            QObject::connect(&dsdevice,&DSDevice::sendOutDeviceData,ptr.data(), &T::sendDeviceSetting);
            QObject::connect(&alarmsMgmt,&AlarmsMgmt::sendOutAlarmData,ptr.data(), &T::sendAlarmData);

            QObject::connect(&alarmsMgmt,&AlarmsMgmt::setAlarmSignals,ptr.data(), &T::sendAlarmSignalsData);



            //*** receive from server
            QObject::connect(ptr.data(), &T::DeviceSettingChanged,   &dsdevice,         &DSDevice::getDeviceSetting);
            QObject::connect(ptr.data(), &T::PatientSettingChanged,  &dsdevice,         &DSDevice::getPatientSetting);
            QObject::connect(ptr.data(), &T::EcgFlagChanged,         &ecg,              &Ecg  ::EcgFlag);
            QObject::connect(ptr.data(), &T::EcgParamResultChanged,  &ecg,              &Ecg  ::getEcgResultParam);
            QObject::connect(ptr.data(), &T::EcgSettingChanged,      &ecg,              &Ecg  ::getECGSettingData);
            QObject::connect(ptr.data(), &T::AlarmEcgSettingChanged, &ecg,              &Ecg  ::getECGAlarmSettingData);
            QObject::connect(ptr.data(), &T::NibpResultChanged,      &nibp,             &Nibp ::getNibpResult);
            QObject::connect(ptr.data(), &T::NibpSettingChanged,     &nibp,             &Nibp ::getNibpSetting);
            QObject::connect(ptr.data(), &T::AlarmNibpSettingChanged,&nibp,             &Nibp ::getNibpAlarmSettingData);
            QObject::connect(ptr.data(), &T::RainbowDataChanged ,    &spo2,             &Spo2 ::getRainbow);
            QObject::connect(ptr.data(), &T::Spo2SettingChanged ,    &spo2,             &Spo2 ::getSpo2Setting);
            QObject::connect(ptr.data(), &T::AlarmSpo2SettingChanged,&spo2,             &Spo2 ::getAlarmSpo2Setting);
            //    QObject::connect(ptr.data(), &T::RespFlagChanged,        &resp,             &Resp ::RespFlag);             // merged resp into gas...
            //    QObject::connect(ptr.data(), &T::RespResultChanged,      &resp,             &Resp ::getResp);
            //    QObject::connect(ptr.data(), &T::RespSettingChanged,     &resp,             &Resp ::getRespSetting);
            //    QObject::connect(ptr.data(), &T::AlarmRespSettingChanged,&resp,             &Resp ::getAlarmRespSetting);
            QObject::connect(ptr.data(), &T::RespFlagChanged,        &gas,              &Gas ::RespFlag);
            QObject::connect(ptr.data(), &T::RespParamResultChanged,      &gas,              &Gas ::getResp);
            QObject::connect(ptr.data(), &T::RespSettingChanged,     &gas,              &Gas ::getRespSetting);
            QObject::connect(ptr.data(), &T::AlarmRespSettingChanged,&gas,              &Gas ::getAlarmRespSetting);

            QObject::connect(ptr.data(), &T::TempResultChanged,      &temp,             &Temp ::getTempResultParam);
            QObject::connect(ptr.data(), &T::TempSettingChanged,     &temp,             &Temp ::getTempSettingData);
            QObject::connect(ptr.data(), &T::AlarmTempSettingChanged,&temp,             &Temp ::getTempAlarmSettingData);
            QObject::connect(ptr.data(), &T::Ibp1SettingChanged,     &ibp,              &Ibp  ::getIBP1SettingData);
            QObject::connect(ptr.data(), &T::Ibp2SettingChanged,     &ibp,              &Ibp  ::getIBP2SettingData);
            QObject::connect(ptr.data(), &T::Ibp3SettingChanged,     &ibp,              &Ibp  ::getIBP3SettingData);
            QObject::connect(ptr.data(), &T::Ibp4SettingChanged,     &ibp,              &Ibp  ::getIBP4SettingData);
            QObject::connect(ptr.data(), &T::Ibp1ResultChanged,      &ibp,              &Ibp  ::getIBP1Result);
            QObject::connect(ptr.data(), &T::Ibp2ResultChanged,      &ibp,              &Ibp  ::getIBP2Result);
            QObject::connect(ptr.data(), &T::Ibp3ResultChanged,      &ibp,              &Ibp  ::getIBP3Result);
            QObject::connect(ptr.data(), &T::Ibp4ResultChanged,      &ibp,              &Ibp  ::getIBP4Result);
            QObject::connect(ptr.data(), &T::AlarmIBP1SettingChanged,&ibp,              &Ibp  ::getIBP1AlarmSettingData);
            QObject::connect(ptr.data(), &T::AlarmIBP2SettingChanged,&ibp,              &Ibp  ::getIBP2AlarmSettingData);
            QObject::connect(ptr.data(), &T::AlarmIBP3SettingChanged,&ibp,              &Ibp  ::getIBP3AlarmSettingData);
            QObject::connect(ptr.data(), &T::AlarmIBP4SettingChanged,&ibp,              &Ibp  ::getIBP4AlarmSettingData);
            QObject::connect(ptr.data(), &T::AlarmSettingChanged,    &alarmsMgmt,       &AlarmsMgmt  ::getAlarmSettingData);
            QObject::connect(ptr.data(), &T::GasParamDataChanged,    &gas,              &Gas::getGasData);
            QObject::connect(ptr.data(), &T::GasSettingChanged,      &gas,              &Gas::getGasSettingData);
            QObject::connect(ptr.data(), &T::AlarmGasSettingChanged, &gas,              &Gas::getGasAlarmSettingData);
            QObject::connect(ptr.data(), &T::BfaDataChanged,         &bfa,              &Bfa::getBFAData);
            QObject::connect(ptr.data(), &T::BfaSettingChanged,      &bfa,              &Bfa::getBfaSettingData);
            QObject::connect(ptr.data(), &T::AlarmBfaSettingChanged, &bfa,              &Bfa::getBFAAlarmSettingData);
            QObject::connect(ptr.data(), &T::PrphDataChanged,        &batteryAlarm,     &BatteryAlarm::getPrphData, Qt::UniqueConnection);

            rateAlarm.getSourceSetting(ptr->EcgSetting());
            rateAlarm.getAlarmSetting(ptr->AlarmEcgSetting());

            ecg.getECGAlarmSettingData(ptr->AlarmEcgSetting());
            batteryAlarm.getPrphData(ptr->PrphData());
        }

        else
        {
            rateAlarm.resetRates();
            ecg.resetRateInput();
            qDebug() << "Replica is not fully initialized yet!";
        }
    });
}


int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    qRegisterMetaType<QList<moduleAlarm::output>>("QList<moduleAlarm::output>");
    qRegisterMetaType<moduleAlarm::output>("moduleAlarm::output");

    SharedLib::registerMetaTypes();



    AlarmsMgmt alarmsMgmt;
    Nibp nibp;
    Ecg ecg;
    HeartRateAlarm rateAlarm;
    Resp resp;
    Temp temp;
    Ibp ibp;
    Co co;
    Spo2 spo2;
    Gas gas;
    Bfa bfa;
    Arr arr;
    St st;
    BatteryAlarm batteryAlarm;
    DSDevice dsdevice;

    RemoteClients<IpcAlarmReplica> RemoteClient;
    RemoteClient.initSecure("127.0.0.1", 65212);
    initConnections(dsdevice,nibp,ecg,rateAlarm,resp,temp,ibp,co,spo2,gas,bfa,alarmsMgmt, arr, st, batteryAlarm, RemoteClient.getNodePtr());




    return app.exec();

}
