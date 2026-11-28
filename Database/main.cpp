#include <QCoreApplication>
#include "MetaTypeRegistrar.h"
#include "disclosurereader.h"
#include "parameterlist.h"
#include "patientlist.h"
#include "rawecgexporter.h"
#include "rawecgrecorder.h"
#include "rep_ipcclient_replica.h"
#include "remoteclients.h"
//#include "MetaTypeRegistrar.h"

#include "db.h"
#include "tabulartrends.h"
#include "graphicaltrends.h"
#include "trendeventsignal.h"



template <class T>
void initConnections(DB &db,TabularTrends &tabularTrends,GraphicalTrends &graphicalTrends,PatientList &patientList,TrendEventSignal &trendEventSignal,DisclosureReader &disclosureReader,Parameterlist &parameterlist, RawEcgExporter &rawEcgExporter, RawEcgRecorder &rawEcgRecorder, QSharedPointer<T> &ptr)
{


    QObject::connect(ptr.data(), &T::InitializedChanged, [ptr,&db,&tabularTrends,&graphicalTrends,&patientList , &trendEventSignal,&disclosureReader, &parameterlist, &rawEcgExporter, &rawEcgRecorder](bool initialized) {
        if (initialized) {

            QTimer::singleShot(0, [&db]() {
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

                Q_EMIT db.sendOutDeviceData(mydata);
            });

            //*** send to server. send to CU
            QObject::connect(&tabularTrends, &TabularTrends::sendOutDBComData,ptr.data(), &T::sendDBCom);
            QObject::connect(&graphicalTrends, &GraphicalTrends::sendOutDBComData,ptr.data(), &T::sendDBCom);
            QObject::connect(&db, &DB::sendOutPatientSetting,ptr.data(), &T::sendPatientSetting);
            QObject::connect(&patientList, &PatientList::sendPatientList,ptr.data(), &T::sendPatientList);
            QObject::connect(&trendEventSignal, &TrendEventSignal::sendOutDBComData,ptr.data(), &T::sendDBCom);
            QObject::connect(&disclosureReader, &DisclosureReader::sendOutDBComData,ptr.data(), &T::sendDBCom);
            QObject::connect(&parameterlist, &Parameterlist::sendOutDBComData,ptr.data(), &T::sendDBCom);
            QObject::connect(&rawEcgExporter, &RawEcgExporter::sendOutDBComData,ptr.data(), &T::sendDBCom);
            QObject::connect(&rawEcgRecorder, &RawEcgRecorder::sendOutDBComData,ptr.data(), &T::sendDBCom);




            // receive from server. from PROBs in *.rep file
            QObject::connect(ptr.data(), &T::PatientSettingChanged,   &db, &DB::getPatientSettingData ,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::NibpResultChanged,       &db, &DB::getNibpResultData     );
            QObject::connect(ptr.data(), &T::RespResultChanged,       &db, &DB::getRespResultData     );
            QObject::connect(ptr.data(), &T::RespParamResultChanged,  &db, &DB::getRespParamResultData);
            QObject::connect(ptr.data(), &T::TempResultChanged,       &db, &DB::getTempResultData     );
            QObject::connect(ptr.data(), &T::EcgResultChanged,        &db, &DB::getEcgResultData      );
            QObject::connect(ptr.data(), &T::SpO2ResultChanged,       &db, &DB::getSpO2ResultData     );
            QObject::connect(ptr.data(), &T::SpO2ParamResultChanged,  &db, &DB::getSpO2ParamResultData);
            QObject::connect(ptr.data(), &T::EcgParamResultChanged,   &db, &DB::getEcgParamResultData );
            QObject::connect(ptr.data(), &T::RawEcgRawChosenChanged,  &db, &DB::getEcgRawChosenData   );
            QObject::connect(ptr.data(), &T::Ibp1ResultChanged,       &db, &DB::getIbp1ResultData     );
            QObject::connect(ptr.data(), &T::AlarmResultChanged,      &db, &DB::getAlarmResultData    );
            QObject::connect(ptr.data(), &T::DeviceSettingChanged,    &db, &DB::getDeviceSettingData  );
            QObject::connect(ptr.data(), &T::GasResultChanged,        &db, &DB::getGasResultData      );
            QObject::connect(ptr.data(), &T::GasParamResultChanged,   &db, &DB::getGasParamResultData );

            QObject::connect(ptr.data(), &T::DBComChanged,            &tabularTrends, &TabularTrends::getDbComData ,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::PatientSettingChanged,   &tabularTrends, &TabularTrends::getPatientSettingData,Qt::DirectConnection);

            QObject::connect(ptr.data(), &T::DBComChanged,            &graphicalTrends, &GraphicalTrends::getDbComData ,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::PatientSettingChanged,   &graphicalTrends, &GraphicalTrends::getPatientSettingData,Qt::DirectConnection);

            QObject::connect(ptr.data(), &T::DBComChanged,            &patientList, &PatientList::getDbComData ,Qt::DirectConnection);

            QObject::connect(ptr.data(), &T::DBComChanged,            &trendEventSignal, &TrendEventSignal::getDbComData ,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::PatientSettingChanged,   &trendEventSignal, &TrendEventSignal::getPatientSettingData,Qt::DirectConnection);

            QObject::connect(ptr.data(), &T::DBComChanged,            &disclosureReader, &DisclosureReader::getDbComData ,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::PatientSettingChanged,   &disclosureReader, &DisclosureReader::getPatientSettingData,Qt::DirectConnection);

            QObject::connect(ptr.data(), &T::DBComChanged,            &rawEcgExporter, &RawEcgExporter::getDbComData ,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::DBComChanged,            &rawEcgRecorder, &RawEcgRecorder::getDbComData ,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::RawEcgRawChosenChanged,  &rawEcgRecorder, &RawEcgRecorder::getEcgRawChosenData);

            QObject::connect(ptr.data(), &T::NibpResultChanged,       &parameterlist, &Parameterlist::getNibpResultData,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::PatientSettingChanged,   &parameterlist, &Parameterlist::getPatientSettingData,Qt::DirectConnection);



        } else {
            qDebug() << "Replica is not fully initialized yet!";
        }
    });
}

int main(int argc, char * argv[])
{

    QCoreApplication app(argc, argv);
    SharedLib::registerMetaTypes();

    QCoreApplication::addLibraryPath("/usr/lib/arm-linux-gnueabihf/qt5/plugins");

    //  SharedLib::registerMetaTypes();

    DB Db;
    TabularTrends tabularTrends;
    GraphicalTrends graphicalTrends;
    PatientList patientList;
    TrendEventSignal trendEventSignal;
    DisclosureReader disclosureReader;
    Parameterlist parameterlist;
    RawEcgExporter rawEcgExporter;
    RawEcgRecorder rawEcgRecorder;

    RemoteClients<IpcDBReplica> RemoteClient;
    RemoteClient.initSecure("127.0.0.1", 65212);
    initConnections(Db,
                    tabularTrends,
                    graphicalTrends,
                    patientList,
                    trendEventSignal,
                    disclosureReader,
                    parameterlist,
                    rawEcgExporter,
                    rawEcgRecorder,
                    RemoteClient.getNodePtr());

    return app.exec();
}


