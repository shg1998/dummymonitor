//apt-get install -y --no-install-recommends libgpiod2
//apt-get install -y --no-install-recommends gpiod



#include <QCoreApplication>
#include "MetaTypeRegistrar.h"
#include "led.h"
#include "rep_ipcclient_replica.h"
#include "remoteclients.h"
#include "dataSource/battery.h"
#include "dataSource/brightness.h"
#include "dataSource/sound.h"
#include "dataSource/beatrouter.h"


template <class T>
void initConnections(Sound &dssound,Battery &dsbattery,Brightness &dsbrightness,LED &dsled, BeatRouter &beatRouter,  QSharedPointer<T> &ptr)
{
    QObject::connect(ptr.data(), &T::InitializedChanged, [ptr, &dssound,&dsbattery,&dsbrightness, &dsled, &beatRouter](bool initialized) {
        if (initialized) {
            qDebug() << "Replica is initialized and ready to use!";

            QTimer::singleShot(0, [&dssound]() {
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

                // Q_EMIT dsdevice.sendOutDeviceData(mydata);
            });

            //*** send to server
            QObject::connect(&dsbattery,   &Battery::sendOutBatteryData,ptr.data(), &T::sendPrph, Qt::UniqueConnection);

            //*** receive from server
            // QObject::connect(ptr.data(), &T::DeviceSettingChanged,   &dsdevice,         &DSDevice  ::getDeviceSetting);
            // Qt::UniqueConnection matters here: InitializedChanged(true) fires again on
            // every reconnect (not just process start), and ptr/dssound/dsled live for the
            // whole process lifetime. Without it, each reconnect stacks another duplicate
            // connection, so a single AlarmNotifier update ends up delivered N times after
            // N reconnects -- for LED that means N overlapping PERIPHERAL_TEST flash
            // cascades interleaving their pin writes.
            QObject::connect(ptr.data(), &T::VolumeChanged,          &dssound,       &Sound  ::getVolume, Qt::UniqueConnection);
            QObject::connect(ptr.data(), &T::AlarmNotifierChanged,   &dssound,       &Sound  ::getAlarmNotifier, Qt::UniqueConnection);
            QObject::connect(ptr.data(), &T::AlarmNotifierChanged,   &dsled,         &LED  ::getAlarmNotifier, Qt::UniqueConnection);
            QObject::connect(ptr.data(), &T::BrightnessChanged,      &dsbrightness,  &Brightness::getBrightness, Qt::UniqueConnection);

            // for Beat sound
            QObject::connect(ptr.data(),
                             &T::EcgSettingChanged,
                             &beatRouter,
                             &BeatRouter::getEcgSetting,
                             Qt::UniqueConnection);

            QObject::connect(ptr.data(),
                             &T::EcgParamResultChanged,
                             &beatRouter,
                             &BeatRouter::getEcgParamResult,
                             Qt::UniqueConnection);

            QObject::connect(ptr.data(),
                             &T::SpO2ParamResultChanged,
                             &beatRouter,
                             &BeatRouter::getSpO2ParamResult,
                             Qt::UniqueConnection);

            QObject::connect(ptr.data(),
                             &T::Ibp1ParamResultChanged,
                             &beatRouter,
                             &BeatRouter::getIbp1ParamResult,
                             Qt::UniqueConnection);

            QObject::connect(ptr.data(),
                             &T::Ibp2ParamResultChanged,
                             &beatRouter,
                             &BeatRouter::getIbp2ParamResult,
                             Qt::UniqueConnection);

            QObject::connect(ptr.data(),
                             &T::HeartBeatChanged,
                             &beatRouter,
                             &BeatRouter::getHeartBeat,
                             Qt::UniqueConnection);

            QObject::connect(&beatRouter,
                             &BeatRouter::sendOutHeartBeat,
                             &dssound,
                             &Sound::getHeartBeat,
                             Qt::UniqueConnection);

            QObject::connect(ptr.data(),
                             &T::SpO2ParamResultChanged,
                             &dssound,
                             &Sound::getSpO2ParamResult,
                             Qt::UniqueConnection);


            // QtRemoteObjects pushes each PROP's current value to a (re)connecting
            // replica as part of validation, which happens *before* this handler runs
            // (InitializedChanged only fires once that sync is done) -- so the very
            // first *Changed emission carrying that state is always missed by the
            // connections above. That silently strands Sound/LED on stale state after
            // any reconnect, e.g. restarting only BedPrph while BedALM keeps running:
            // BedALM never resends its one-time PERIPHERAL_TEST, so the property the
            // replica has just synced is the *current* alarm state, and that first
            // update is exactly the one being dropped. Pull it explicitly instead of
            // relying on catching that signal.
            dssound.getVolume(ptr->Volume());
            dssound.getAlarmNotifier(ptr->AlarmNotifier());
            dsled.getAlarmNotifier(ptr->AlarmNotifier());
            dsbrightness.getBrightness(ptr->Brightness());
            beatRouter.getEcgSetting(ptr->EcgSetting());
            dssound.getSpO2ParamResult(ptr->SpO2ParamResult());

        } else {
            beatRouter.resetValidity();
            qDebug() << "Replica is not fully initialized yet!";
        }
    });
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    SharedLib::registerMetaTypes();


    Sound dssound;
    BeatRouter dsbeatRouter;
    Battery dsbattery;
    Brightness dsbrightness;
    LED dsled;

    RemoteClients<IpcPrphReplica> RemoteClient;
    //RemoteClient.initInSecure("192.168.6.211", 65212);
    RemoteClient.initSecure("127.0.0.1", 65212);
    //    RemoteClient.initSecure("192.168.6.211", 65212);
    initConnections(dssound,dsbattery,dsbrightness,dsled,dsbeatRouter, RemoteClient.getNodePtr());

    QTimer::singleShot(
        0,
        &dssound,
        &Sound::start
    );

    QTimer::singleShot(
        0,
        &dsled,
        &LED::start
    );

    return app.exec();
}
