#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include <QCursor>

#include "MetaTypeRegistrar.h"
#include "extra/qconst.h"
#include "qqmlcontext.h"
#include "remoteclients.h"
#include "rep_ipcclient_replica.h"

#include "backend/models/DatasSource/Module/Signal/dssignal.h"

template<class T>
void initConnections(DSSignal &dsSignal,
                     QSharedPointer<T> &ptr)
{

    QObject::connect(ptr.data(), &T::InitializedChanged, [ptr,

                     &dsSignal

                     ](bool initialized) {
        if (initialized) {
            //  qDebug() << "Replica is initialized and ready to use!";

            dsSignal.setInitialized (true);
            dsSignal.startSignal ();
            // send to server

            // RECEIVE
            QObject::connect(ptr.data(), &T::EcgResultChanged, &dsSignal, &DSSignal::getEcgSignalResult ,Qt::QueuedConnection);
            QObject::connect(ptr.data(), &T::SpO2ResultChanged,&dsSignal, &DSSignal::getSpo2SignalResult,Qt::QueuedConnection);
            QObject::connect(ptr.data(), &T::RespResultChanged,&dsSignal, &DSSignal::getRespSignalResult,Qt::QueuedConnection);
            QObject::connect(ptr.data(), &T::Ibp1ResultChanged,&dsSignal, &DSSignal::getIbp1SignalResult,Qt::QueuedConnection);
            QObject::connect(ptr.data(), &T::Ibp2ResultChanged,&dsSignal, &DSSignal::getIbp2SignalResult,Qt::QueuedConnection);
            QObject::connect(ptr.data(), &T::Ibp3ResultChanged,&dsSignal, &DSSignal::getIbp3SignalResult,Qt::QueuedConnection);
            QObject::connect(ptr.data(), &T::Ibp4ResultChanged,&dsSignal, &DSSignal::getIbp4SignalResult,Qt::QueuedConnection);
            QObject::connect(ptr.data(), &T::GasDataChanged,   &dsSignal, &DSSignal::getGasSignalResult ,Qt::QueuedConnection);

            QObject::connect(ptr.data(), &T::EcgSettingChanged,  &dsSignal, &DSSignal::getEcgSignalSetting ,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::Spo2SettingChanged, &dsSignal, &DSSignal::getSpo2SignalSetting ,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::RespSettingChanged, &dsSignal, &DSSignal::getRespSignalSetting ,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::Ibp1SettingChanged, &dsSignal, &DSSignal::getIbp1SignalSetting ,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::Ibp2SettingChanged, &dsSignal, &DSSignal::getIbp2SignalSetting ,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::Ibp3SettingChanged, &dsSignal, &DSSignal::getIbp3SignalSetting ,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::Ibp4SettingChanged, &dsSignal, &DSSignal::getIbp4SignalSetting ,Qt::DirectConnection);
            QObject::connect(ptr.data(), &T::GasSettingChanged,  &dsSignal, &DSSignal::getGasSignalSetting ,Qt::DirectConnection);

            QObject::connect(ptr.data(), &T::LayoutChanged,  &dsSignal, &DSSignal::getLayout ,Qt::DirectConnection);


        }else {
            qDebug() << "Replica is not fully initialized yet!";
        }
    });
}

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

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    SharedLib::registerMetaTypes();

    // اولین بار موس رو global مخفی کن
    app.setOverrideCursor(Qt::BlankCursor);

    QQmlApplicationEngine engine;



    DSSignal dsSignal;

    QConverter converter;
    QConst constValue;
    QQmlPropertyMap qDeviceProperty;

    qmlRegisterType<Enumerations>("Bedside.Io.Extra", 1, 15, "Enumerations");

    // Expose DataHandler instance to QML -> observe
    engine.rootContext()->setContextProperty("dsSignal", &dsSignal);
    //UTILS
    engine.rootContext()->setContextProperty("QConverter", &converter);
    engine.rootContext()->setContextProperty("QConst", &constValue);
    engine.rootContext()->setContextProperty("QDeviceProperty", &qDeviceProperty);
    QObject::connect(&qDeviceProperty,
                     &QQmlPropertyMap::valueChanged,
                     &dsSignal,
                     &DSSignal::propertyChanged);

    // ********************** SERVER META CONFIG *******************

    RemoteClients<IpcUiSReplica> RemoteClient;
    // RemoteClient.initInSecure("192.168.4.174", 65212);
    RemoteClient.initSecure("127.0.0.1", 65212);

    initConnections(dsSignal,RemoteClient.getNodePtr());


    const QUrl url(QStringLiteral("qrc:/main.qml"));

    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app,
                     [&app, url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);

        if (QQuickWindow *window = qobject_cast<QQuickWindow *>(obj)) {
            hideCursorGlobally(app, window);
        }
    }, Qt::QueuedConnection);

    engine.load(url);

    return app.exec();
}
