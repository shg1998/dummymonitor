#include <QApplication>
#include <QDebug>
#include <QFontDatabase>
#include <QIcon>
#include <QLatin1String>
#include <QQmlApplicationEngine>
#include <QQmlPropertyMap>
#include <QQuickStyle>
#include <QQuickView>
#include <QScreen>
#include <QTouchDevice>
#include <QWindow>

#include <backend/models/settingmanager.h>

#include "MetaTypeRegistrar.h"
#include "backend/models/GlobalKeyFilter.h"
#include "backend/models/mytranslator.h"
#include "extra/groupproperty.h"
#include "extra/qconst.h"
#include "extra/qconverter.h"
#include "extra/qenumeration.h"
#include "extra/qfontloader.h"


//#include "backend/models/DatasSource/Module/Signal/dssignal.h"
#include "backend/models/DatasSource/Module/dsalarm.h"
#include "backend/models/DatasSource/Module/dsco.h"
#include "backend/models/DatasSource/Module/dsecg.h"
#include "backend/models/DatasSource/Module/dsibp.h"
#include "backend/models/DatasSource/Module/dsnibp.h"
#include "backend/models/DatasSource/Module/dsresp.h"
#include "backend/models/DatasSource/Module/dsspo2.h"
#include "backend/models/DatasSource/Module/dstemp.h"
#include "backend/models/DatasSource/Module/dsbfa.h"
#include "backend/models/DatasSource/Module/dsgas.h"
#include "backend/models/DatasSource/dsdb.h"
#include "backend/models/DatasSource/dsdevice.h"
#include "backend/models/DatasSource/dsnetwork.h"
#include "backend/models/DatasSource/dspatient.h"
#include "backend/models/DatasSource/dsrecorder.h"
#include "backend/models/elapsedtimer.h"
#include "backend/models/qsystemdatetime.h"
#include "backend/models/components/stalarmrange"

#include "qqmlcontext.h"
#include "remoteclients.h"
#include "rep_ipcclient_replica.h"

template<class T>
void initConnections(DSDevice &dsDevice,
                     DSDB &dsDB,
                     DSRecorder &dsRecorder,
                     DSNetwork &dsNetwork,
                     DSPatient &dsPatient,
                     DSAlarm &dsAlarm,
                     //    DSSignal &dsSignal,

                     DSNibp &dsNibp,
                     DSEcg &dsEcg,
                     DSResp &dsResp,
                     DSIbp &dsIbp,
                     DSCo &dsCo,
                     DSSpo2 &dsSpo2,
                     DSTemp &dsTemp,
                     DSGas &dsGas,
                     DSBfa &dsBfa,

                     QSharedPointer<T> &ptr)
{

    //config init
    QObject::connect(ptr.data(), &IpcUiReplica::stateChanged, &dsDevice, &DSDevice::handleStateChanged);
    QObject::connect(&dsDevice, &DSDevice::initialized, ptr.data(), &IpcUiReplica::initialized);

    RECEIVE_CONNECTION(dsDevice, DSDevice, StatusServiceChanged , getStatusService);

    QObject::connect(ptr.data(), &T::InitializedChanged, [ptr,
                     &dsDevice,
                     &dsDB,
                     &dsNetwork,
                     &dsPatient,
                     &dsAlarm,
                     //    &dsSignal,
                     &dsNibp,
                     &dsEcg,
                     &dsResp,
                     &dsIbp,
                     &dsCo,
                     &dsSpo2,
                     &dsTemp,
                     &dsGas,
                     &dsBfa

                     , &dsRecorder](bool initialized) {
        if (initialized) {
            qDebug() << "Replica is initialized and ready to use!";
            dsDevice.repLoaded();//rep init

            // send to server
            QObject::connect(&dsDevice, &DSDevice::deviceSettingChanged, ptr.data(), &IpcUiReplica::sendDeviceSetting,Qt::DirectConnection);
            QObject::connect(&dsDevice, &DSDevice::soundNotifierChanged, ptr.data(), &IpcUiReplica::sendNotifier,Qt::DirectConnection);
            QObject::connect(&dsDevice, &DSDevice::sendLayoutChanged, ptr.data(), &IpcUiReplica::sendLayout,Qt::DirectConnection);
            QObject::connect(&dsDevice, &DSDevice::volumeSettingChanged, ptr.data(), &IpcUiReplica::sendVolume,Qt::DirectConnection);
            QObject::connect(&dsDB,     &DSDB::dbComChanged,             ptr.data(), &IpcUiReplica::sendDBCom,Qt::DirectConnection);
            QObject::connect(&dsNetwork,&DSNetwork::networkSettingChanged,ptr.data(),&IpcUiReplica::sendNetworkSetting,Qt::DirectConnection);
            QObject::connect(&dsNetwork,&DSNetwork::firewallSettingChanged,ptr.data(),&IpcUiReplica::sendFirewall ,Qt::DirectConnection);
            QObject::connect(&dsNetwork,&DSNetwork::wifiSettingChanged,ptr.data(),&IpcUiReplica::sendWifi,Qt::DirectConnection);
            QObject::connect(&dsPatient,&DSPatient::patientSettingChanged,ptr.data(),&IpcUiReplica::sendPatientSetting,Qt::DirectConnection);
            QObject::connect(&dsNibp, &DSNibp::nibpSettingChanged,ptr.data(),&IpcUiReplica::sendNibpSetting,Qt::DirectConnection);
            QObject::connect(&dsIbp, &DSIbp::ibp1SettingChanged, ptr.data(), &IpcUiReplica::sendIbp1Setting,Qt::DirectConnection);
            QObject::connect(&dsIbp, &DSIbp::ibp2SettingChanged, ptr.data(), &IpcUiReplica::sendIbp2Setting,Qt::DirectConnection);
            QObject::connect(&dsIbp, &DSIbp::ibp3SettingChanged, ptr.data(), &IpcUiReplica::sendIbp3Setting,Qt::DirectConnection);
            QObject::connect(&dsIbp, &DSIbp::ibp4SettingChanged, ptr.data(), &IpcUiReplica::sendIbp4Setting,Qt::DirectConnection);
            QObject::connect(&dsEcg, &DSEcg::ecgSettingChanged, ptr.data(), &IpcUiReplica::sendEcgSetting,Qt::DirectConnection);
            QObject::connect(&dsSpo2,&DSSpo2::spo2SettingChanged, ptr.data(),&IpcUiReplica::sendSpo2Setting,Qt::DirectConnection);
            QObject::connect(&dsResp, &DSResp::respSettingChanged,ptr.data(),&IpcUiReplica::sendRespSetting,Qt::DirectConnection);
            QObject::connect(&dsTemp,&DSTemp::tempSettingChanged,ptr.data(), &IpcUiReplica::sendTempSetting,Qt::DirectConnection);
            SEND_CONNECTION(dsGas,DSGas,gasSettingChanged,sendGasSetting);
           // SEND_CONNECTION(dsBfa,DSBfa,bfaSettingChanged,sendB);
            QObject::connect(&dsRecorder,&DSRecorder::recorderSettingChanged,ptr.data(),&IpcUiReplica::sendRecorderSetting,Qt::DirectConnection);
            QObject::connect(&dsRecorder,&DSRecorder::nibpListSettingChanged,ptr.data(),&IpcUiReplica::sendNIBPListSetting,Qt::DirectConnection);
            //alarm
            QObject::connect(&dsAlarm,&DSAlarm::alarmEcgSettingChanged,ptr.data(),&IpcUiReplica::sendAlarmEcgSetting,Qt::DirectConnection);
            QObject::connect(&dsAlarm,&DSAlarm::alarmNibpSettingChanged,ptr.data(),&IpcUiReplica::sendAlarmNibpSetting,Qt::DirectConnection);
            QObject::connect(&dsAlarm,&DSAlarm::alarmSpo2SettingChanged, ptr.data(), &IpcUiReplica::sendAlarmSpo2Setting,Qt::DirectConnection);
            QObject::connect(&dsAlarm,&DSAlarm::alarmTempSettingChanged, ptr.data(),&IpcUiReplica::sendAlarmTempSetting,Qt::DirectConnection);
            QObject::connect(&dsAlarm,&DSAlarm::alarmRespSettingChanged,ptr.data(),&IpcUiReplica::sendAlarmRespSetting,Qt::DirectConnection);
            QObject::connect(&dsAlarm,&DSAlarm::alarmIbp1SettingChanged,ptr.data(),&IpcUiReplica::sendAlarmIBP1Setting,Qt::DirectConnection);
            QObject::connect(&dsAlarm,&DSAlarm::alarmIbp2SettingChanged,ptr.data(), &IpcUiReplica::sendAlarmIBP2Setting,Qt::DirectConnection);
            QObject::connect(&dsAlarm,&DSAlarm::alarmIbp3SettingChanged,ptr.data(),&IpcUiReplica::sendAlarmIBP3Setting,Qt::DirectConnection);
            QObject::connect(&dsAlarm,&DSAlarm::alarmIbp4SettingChanged,ptr.data(),&IpcUiReplica::sendAlarmIBP4Setting,Qt::DirectConnection);
            QObject::connect(&dsAlarm,&DSAlarm::alarmGasSettingChanged,ptr.data(),&IpcUiReplica::sendAlarmGasSetting,Qt::DirectConnection);
            QObject::connect(&dsAlarm,&DSAlarm::alarmBfaSettingChanged ,ptr.data(),&IpcUiReplica::sendAlarmBfaSetting,Qt::DirectConnection);
            QObject::connect(&dsAlarm,&DSAlarm::alarmSettingChanged,ptr.data(),&IpcUiReplica::sendAlarmSetting,Qt::DirectConnection);




            RECEIVE_CONNECTION(dsDevice, DSDevice, DeviceSettingChanged , getDeviceSetting);
            RECEIVE_CONNECTION(dsDevice, DSDevice, PrphDataChanged, getPrphData);
            // RECEIVE_CONNECTION(dsDB, DSDB, DBComChanged, getDBCom);
            QObject::connect(ptr.data(), &T::DBComChanged,   &dsDB,         &DSDB  ::getDBCom,Qt::DirectConnection);
            RECEIVE_CONNECTION(dsRecorder, DSRecorder, RecorderSettingChanged,getRecSetting);
            RECEIVE_CONNECTION(dsRecorder, DSRecorder, NIBPListSettingChanged,getNibpLSetting);
            RECEIVE_CONNECTION(dsPatient, DSPatient, PatientSettingChanged, getPatientSetting);
            RECEIVE_CONNECTION(dsPatient, DSPatient, PatientListChanged, getPatientList);
            RECEIVE_CONNECTION(dsSpo2, DSSpo2, SpO2ResultChanged, getSpo2Result);
            RECEIVE_CONNECTION(dsSpo2, DSSpo2, SpO2ParamResultChanged, getSpo2ResultParam);
            RECEIVE_CONNECTION(dsSpo2, DSSpo2, Spo2SettingChanged, getSpo2Setting);
            RECEIVE_CONNECTION(dsResp, DSResp, RespParamResultChanged, getRespResult);
            RECEIVE_CONNECTION(dsResp, DSResp, RespSettingChanged, getRespSetting);
            RECEIVE_CONNECTION(dsTemp, DSTemp, TempResultChanged, getTempResult);
            RECEIVE_CONNECTION(dsTemp, DSTemp, TempSettingChanged, getTempSetting);
            RECEIVE_CONNECTION(dsNetwork, DSNetwork, NetworkResultChanged, getNetworkResult);
            RECEIVE_CONNECTION(dsAlarm, DSAlarm, AlarmChanged, getAlarmResult);
            RECEIVE_CONNECTION(dsNibp, DSNibp, NibpResultChanged, getNibpResult);
            RECEIVE_CONNECTION(dsNibp, DSNibp, NibpRtcpResultChanged, getNibpRtcpResult);
            RECEIVE_CONNECTION(dsNibp, DSNibp, NibpSettingChanged, getNibpSetting);
            RECEIVE_CONNECTION(dsEcg, DSEcg, EcgSettingChanged, getEcgSetting);
            RECEIVE_CONNECTION(dsEcg, DSEcg, EcgResultChanged, getEcgResult);
            RECEIVE_CONNECTION(dsEcg, DSEcg, EcgParamResultChanged, getEcgResultParam);
            QObject::connect(ptr.data(), &T::EcgFlagChanged, &dsEcg, &DSEcg::getECGFlagData);
            RECEIVE_CONNECTION(dsAlarm, DSAlarm, AlarmEcgSettingChanged,getEcgAlarmSetting );
            RECEIVE_CONNECTION(dsIbp, DSIbp, Ibp1ResultChanged, getIbp1Result);
            RECEIVE_CONNECTION(dsIbp, DSIbp, Ibp1SettingChanged, getIbp1Setting);
            RECEIVE_CONNECTION(dsIbp, DSIbp, Ibp2ResultChanged, getIbp2Result);
            RECEIVE_CONNECTION(dsIbp, DSIbp, Ibp2SettingChanged, getIbp2Setting);
            RECEIVE_CONNECTION(dsIbp, DSIbp, Ibp3ResultChanged, getIbp3Result);
            RECEIVE_CONNECTION(dsIbp, DSIbp, Ibp3SettingChanged, getIbp3Setting);
            RECEIVE_CONNECTION(dsIbp, DSIbp, Ibp4ResultChanged, getIbp4Result);
            RECEIVE_CONNECTION(dsIbp, DSIbp, Ibp4SettingChanged, getIbp4Setting);
            RECEIVE_CONNECTION(dsGas, DSGas, GasParamDataChanged, inDataGasParam);
            RECEIVE_CONNECTION(dsBfa, DSBfa, BfaDataChanged, inDataBFA);
            RECEIVE_CONNECTION(dsCo, DSCo, CoChanged, inDataCO);
        } else {
            qDebug() << "Replica is not fully initialized yet!";
        }
    });

}
void silentMessageHandler(QtMsgType, const QMessageLogContext &, const QString &) {}
void hideCursorGlobally(QApplication &app, QQuickWindow *window)
{
    app.setOverrideCursor(Qt::BlankCursor);
    if (window) {
        window->setCursor(Qt::BlankCursor);

        // وقتی فوکوس می‌گیره دوباره مخفی کن
        QObject::connect(window, &QWindow::activeChanged, window, [window]{
            window->setCursor(Qt::BlankCursor);
        });

        // وقتی نشون داده شد دوباره مخفی کن
        QObject::connect(window, &QWindow::visibleChanged, window, [window]{
            window->setCursor(Qt::BlankCursor);
        });
    }
}
//static QJSValue example_qjsvalue_singletontype_provider(QQmlEngine *engine, QJSEngine *scriptEngine);
int main(int argc, char *argv[])
{
    //    qputenv("QSG_RENDER_LOOP", "basic");//basic
    //    qputenv("QT_QPA_PLATFORM", "eglfs");
    //    qputenv("QT_QPA_EGLFS_INTEGRATION", "eglfs_kms");
    //    qputenv("QT_QPA_EGLFS_SWAPINTERVAL", "1");
    //    qputenv("QT_QPA_EGLFS_FORCEVSYNC", "1");
    //    qputenv("QT_QPA_EGLFS_ALWAYS_SET_MODE", "1");
    //    qputenv("QSG_ATLAS_WIDTH", "512");//1024
    //    qputenv("QSG_ATLAS_HEIGHT", "512");//1024
    //    qputenv("QSG_MSAA_SAMPLE_COUNT", "2");//4

    qputenv("QT_IM_MODULE", QByteArray("qtvirtualkeyboard"));
    qputenv("QT_VIRTUALKEYBOARD_STYLE", "royal");
    qputenv("QT_VIRTUALKEYBOARD_LAYOUT_PATH", "qrc:/Virtualkeyboard/Layouts");
    qputenv("QT_LOGGING_RULES", "qt.qml.debug=true");
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QCoreApplication::setAttribute(Qt::AA_SynthesizeMouseForUnhandledTouchEvents);
    QCoreApplication::setAttribute(Qt::AA_SynthesizeTouchForUnhandledMouseEvents);
#endif


    QApplication app(argc, argv);
    SharedLib::registerMetaTypes();
    app.setOverrideCursor(Qt::BlankCursor);

    GlobalKeyFilter *keyFilter = new GlobalKeyFilter(&app);
    app.installEventFilter(keyFilter);

    QQmlApplicationEngine engine;
    QIcon::setThemeName("iconpack");
    QQuickStyle::setStyle(QStringLiteral("qrc:/qml/style/template"));





    qmlRegisterType<QFontLoader>("Bedside.Io.Qml", 1, 15, "QFontLoader");
    qmlRegisterType<ElapsedTimer>("Bedside.Io.Qml", 1, 15, "ElapsedTimer");
    qmlRegisterType<Enumerations>("Bedside.Io.Extra", 1, 15, "Enumerations");
    qmlRegisterType<GroupProperty>("Bedside.Io.Extra", 1, 15, "GroupProperty");

    qmlRegisterSingletonInstance<SettingsManager>("QSetting", 1, 0, "SettingsManager", SettingsManager::instance());
    qmlRegisterSingletonInstance<QSystemDateTime>("QDateTime", 1, 0, "SystemDateTime", QSystemDateTime::instance());

#ifdef QT_DEBUG
    //  engine.rootContext()->setContextProperty("isReleaseBuild", false);
#else
    // engine.rootContext()->setContextProperty("isReleaseBuild", true);
    // freopen("/dev/null", "w", stderr);// سکوت همه ارورها از جمله QML
#endif



    //DATA SOURCES
    QQuickView viewer;
    DSDevice dsDevice;
    DSNetwork dsNetwork;
    DSPatient dsPatient;
    DSDB dsDB;
    DSAlarm dsAlarm;
    DSRecorder dsRecorder;

    DSNibp dsNibp;
    DSEcg dsEcg;
    DSResp dsResp;
    DSIbp dsIbp;
    DSCo dsCo;
    DSSpo2 dsSpo2;
    //  DSSignal dsSignal;
    DSTemp dsTemp;
    DSGas dsGas;
    DSBfa dsBfa;

    QConverter converter;
    QConst constValue;

    STAlarmManager stAlarmManager;

    MyTranslator mTrans(&app);




    // Expose DataHandler instance to QML -> observe
    engine.rootContext()->setContextProperty("dsDevice", &dsDevice);
    engine.rootContext()->setContextProperty("dsNetwork", &dsNetwork);
    engine.rootContext()->setContextProperty("dsPatient", &dsPatient);
    engine.rootContext()->setContextProperty("dsRecorder", &dsRecorder);
    engine.rootContext()->setContextProperty("dsDB", &dsDB);
    engine.rootContext()->setContextProperty("dsAlarm", &dsAlarm);
    engine.rootContext()->setContextProperty("StAlarmManager", &stAlarmManager);
    engine.rootContext()->setContextProperty("dsNibp", &dsNibp);
    //   engine.rootContext()->setContextProperty("dsSignal", &dsSignal);
    engine.rootContext()->setContextProperty("dsEcg", &dsEcg);
    engine.rootContext()->setContextProperty("dsResp", &dsResp);
    engine.rootContext()->setContextProperty("dsIbp", &dsIbp);
    engine.rootContext()->setContextProperty("dsCo", &dsCo);
    engine.rootContext()->setContextProperty("dsSpo2", &dsSpo2);
    engine.rootContext()->setContextProperty("dsTemp", &dsTemp);
    engine.rootContext()->setContextProperty("dsGas", &dsGas);
    engine.rootContext()->setContextProperty("dsBfa", &dsBfa);
    engine.rootContext()->setContextProperty("globalKeyFilter", keyFilter);




    //UTILS
    engine.rootContext()->setContextProperty("QConverter", &converter);
    engine.rootContext()->setContextProperty("QConst", &constValue);
    engine.rootContext()->setContextProperty("QDeviceProperty", &dsDevice.qDeviceProperty);
    engine.rootContext()->setContextProperty("mytrans", &mTrans);


    //UI DYNAMIC PROPERTY
    QObject::connect(&dsDevice.qDeviceProperty,
                     &QQmlPropertyMap::valueChanged,
                     &dsDevice,
                     &DSDevice::propertyChanged);

    QObject::connect(&dsDevice.qDeviceProperty,
                     &QQmlPropertyMap::valueChanged,
                     &dsNibp,
                     &DSNibp::propertyChanged);

    QObject::connect(&dsDevice.qDeviceProperty,
                     &QQmlPropertyMap::valueChanged,
                     &dsEcg,
                     &DSEcg::propertyChanged);

    QObject::connect(&dsDevice.qDeviceProperty,
                     &QQmlPropertyMap::valueChanged,
                     &dsResp,
                     &DSResp::propertyChanged);
    QObject::connect(&dsDevice.qDeviceProperty,
                     &QQmlPropertyMap::valueChanged,
                     &dsIbp,
                     &DSIbp::propertyChanged);

    QObject::connect(&dsDevice.qDeviceProperty,
                     &QQmlPropertyMap::valueChanged,
                     &dsCo,
                     &DSCo::propertyChanged);

    //    QObject::connect(&dsDevice.qDeviceProperty,
    //                     &QQmlPropertyMap::valueChanged,
    //                     &dsSignal,
    //                     &DSSignal::propertyChanged);

    QObject::connect(&dsDevice.qDeviceProperty,
                     &QQmlPropertyMap::valueChanged,
                     &dsSpo2,
                     &DSSpo2::propertyChanged);

    QObject::connect(&dsDevice.qDeviceProperty,
                     &QQmlPropertyMap::valueChanged,
                     &dsGas,
                     &DSGas::propertyChanged);

    QObject::connect(&dsDevice.qDeviceProperty,
                     &QQmlPropertyMap::valueChanged,
                     &dsBfa,
                     &DSBfa::propertyChanged);



    QTranslator translator;
    translator.load("persian.qm",app.applicationDirPath ());

    // ********************** SERVER META CONFIG *******************

    RemoteClients<IpcUiReplica> RemoteClient;
    // RemoteClient.initInSecure("192.168.4.174", 65212);
    RemoteClient.initSecure("127.0.0.1", 65212);
    initConnections(dsDevice,
                    dsDB,
                    dsRecorder,
                    dsNetwork,
                    dsPatient,
                    dsAlarm,
                    //       dsSignal,
                    dsNibp,
                    dsEcg,
                    dsResp,
                    dsIbp,
                    dsCo,
                    dsSpo2,
                    dsTemp,
                    dsGas,
                    dsBfa,
                    RemoteClient.getNodePtr());

    // *****************************************
      QThread::currentThread()->setPriority(QThread::HighestPriority);
    const QUrl url(QStringLiteral("qrc:/main.qml"));

    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app,
                     [&app, url, &dsDevice](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
        qDebug() << "QML loaded!";
        dsDevice.qmlLoaded();//QML init

        if (QQuickWindow *window = qobject_cast<QQuickWindow *>(obj)) {
            hideCursorGlobally(app, window);
        }
    }, Qt::QueuedConnection);
    engine.load(url);
    return app.exec();
}
