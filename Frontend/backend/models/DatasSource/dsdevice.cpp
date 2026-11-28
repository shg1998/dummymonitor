#include "dsdevice.h"
#include "backend/models/settingmanager.h"

#ifdef Q_OS_LINUX
#include <sys/sysinfo.h>
#endif


DSDevice::DSDevice(QObject *parent)
{

    m_layoutChangedTimer.setSingleShot(true);

    connect(&m_layoutChangedTimer, &QTimer::timeout,
            this, [this]{
        emit sendLayoutChanged(_Layout);
    });


    connect(&qDeviceProperty, &QQmlPropertyMap::valueChanged,
            this, [this](const QString &key, const QVariant &value) {

        SettingsManager* sm = SettingsManager::instance();

        auto setAndSave = [&](auto setter, const QString &smKey, const QString &group) {
            setter();
            if (_Layout.currentPage() == 0)//****
                sm->setValue(smKey, value, group);
        };

        bool changed = true;

        if      (key == "chartWidth")     setAndSave([&]{ _Layout.setChartWidth   (value.toInt()); }, "chartWidth",     "Layout");
        else if (key == "cellWidth")      setAndSave([&]{ _Layout.setCellWidth    (value.toInt()); }, "cellWidth",      "Layout");
        else if (key == "chartHeight")    setAndSave([&]{ _Layout.setChartHeight  (value.toInt()); }, "chartHeight",    "Layout");
        else if (key == "currentPage")    setAndSave([&]{ _Layout.setCurrentPage  (value.toInt()); }, "currentPage",    "Layout");
        else if (key == "countSignal")    setAndSave([&]{ _Layout.setCountSignal  (value.toInt()); }, "countSignal",    "Layout");
        else if (key == "boxHeightEcg")   setAndSave([&]{ _Layout.setBoxHeightEcg(value.toInt());  }, "boxHeightEcg",   "Layout");
        else if (key == "boxHeightSpo2")  setAndSave([&]{ _Layout.setBoxHeightSpo2(value.toInt()); }, "boxHeightSpo2",  "Layout");
        else if (key == "boxHeightResp")  setAndSave([&]{ _Layout.setBoxHeightResp(value.toInt()); }, "boxHeightResp",  "Layout");
        else if (key == "boxHeightGas")   setAndSave([&]{ _Layout.setBoxHeightGas (value.toInt()); }, "boxHeightGas",   "Layout");
        else if (key == "boxHeightIBP1")  setAndSave([&]{ _Layout.setBoxHeightIBP1(value.toInt()); }, "boxHeightIBP1",  "Layout");
        else if (key == "boxHeightIBP2")  setAndSave([&]{ _Layout.setBoxHeightIBP2(value.toInt()); }, "boxHeightIBP2",  "Layout");
        else changed = false;

        if (changed) {
            m_layoutChangedTimer.start(100);
        }
    });


}

void DSDevice::startSignal()
{
    _Layout.setSignalStart (_Layout.signalStart ()+1);
    emit sendLayoutChanged(_Layout);

}

void DSDevice::stopSignal()
{
    _Layout.setSignalStop (_Layout.signalStop ()+1);
    emit sendLayoutChanged(_Layout);
}

void DSDevice::resetSignal()
{
    _Layout.setSignalReset(_Layout.signalReset ()+1);
    emit sendLayoutChanged(_Layout);
}

void DSDevice::freeze()
{
    _Layout.setSignalFreeze(!_Layout.signalFreeze());
    emit sendLayoutChanged(_Layout);
}

void DSDevice::playeSound(int target)
{
    RepNotifier notifier;
    notifier.setTimestamp (QDateTime::currentMSecsSinceEpoch());
    notifier.setTarget (target);
    emit soundNotifierChanged(notifier);
}

void DSDevice::setVolume(int target, int vol)
{
    // rep device setting ->periph
}

void DSDevice::shutdown()
{
#ifdef Q_OS_LINUX
    QProcess::startDetached("sudo", QStringList() << "shutdown" << "-h" << "now");
#endif

}

void DSDevice::reboot()
{

#ifdef Q_OS_LINUX
    QProcess::startDetached("systemctl", QStringList() << "reboot");
#endif
}

void DSDevice::getVersion()
{
    emit generateVersion();
}

void DSDevice::requestPowerDialog()
{
    emit openPowerDialog();
}

void DSDevice::handleStateChanged(QRemoteObjectReplica::State state)
{
    switch (state) {
    case QRemoteObjectReplica::Valid:
        qDebug() << "Connection is valid!";
        emit initialized(true);//REP
        break;
    case QRemoteObjectReplica::Suspect:
        qDebug() << "Connection is suspect!";
        emit initialized(false);
        break;
    case QRemoteObjectReplica::Uninitialized:
        qDebug() << "Connection is uninitialized!";
        emit initialized(false);
        break;
    case QRemoteObjectReplica::SignatureMismatch:
        qDebug() << "Signature mismatch!";
        emit initialized(false);
        break;
    case QRemoteObjectReplica::Default:
    default:
        qDebug() << "Default state.";
        emit initialized(false);
        break;
    }
}

void DSDevice::getStatusService(RepStatusService value)
{
    //  qDebug() << "📢 Updated Client " << value.serviceIDs ();
    QVariantMap variantMap;
    for (auto it = value.serviceIDs ().cbegin(); it != value.serviceIDs ().cend(); ++it) {
        QString key = it.key();
        QString value = it.value();

        if (!key.isEmpty() && !value.isEmpty()) { // بررسی مقدار قبل از افزودن
            variantMap.insert(key, value);
        } else {
            qWarning() << "Invalid key or value in QMap!";
        }
    }
#ifdef Q_OS_LINUX
    struct sysinfo info;
    if (sysinfo(&info) == 0) {
        QDateTime bootTime = QDateTime::currentDateTime().addSecs(-info.uptime);
        QString osUptime = bootTime.toString("ddd MMM dd HH:mm:ss yyyy");
        variantMap.insert("OS", osUptime);
    } else {
        qWarning() << "Failed to get system uptime!";
    }
#endif


    emit statusServiceChanged(variantMap);
}
void DSDevice::getDeviceSetting(RepDeviceSetting value)
{
    QVariantMap variantMap;

    auto mergeMap = [&variantMap](const QString& category, const QMap<QString, QString>& source) {
        if (!source.isEmpty()) {
            variantMap.insert(category, source.begin().value());
        }
    };

    mergeMap("UI", value.infoUI());
    mergeMap("Alarm", value.infoAlarm());
    mergeMap("AnalogBoards", value.infoAnalogBoards());
    mergeMap("DB", value.infoDB());
    mergeMap("Network", value.infoNetwork());
    mergeMap("SignalProc", value.infoSignalProc());
    mergeMap("Recorder", value.infoRec ());

    QString osVersion = QSysInfo::kernelVersion();
    QMap<QString, QString> osMap;
    osMap.insert("Version", osVersion);
    mergeMap("OS", osMap);

    qDebug() << "📢 Updated Version " << variantMap;

    emit statusVersionChanged(variantMap);
}

void DSDevice::getPrphData(RepPrph value)
{

    //    qDebug() <<  "batteryValue: "<<value.batteryValue ();
    //    qDebug() <<  "acplug: "<<value.acplug ();
    //    qDebug() <<  "brightnessValue: "<<value.brightnessValue ();
    //    qDebug() <<  "cpuTemp: "<<value.cpuTemp ();
    //    qDebug() <<  "cpuTime: "<<value.cpuTime ();

    if(value.batteryValue () != -1)
        emit statusBatteryChanged(value.batteryValue (),value.acplug ());

    if(value.lowBattery () != -1)       // -1: this message carries no battery information
        emit statusLowBatteryChanged(value.lowBattery () == 1);

    if(value.shutDown () != -1)         // -1: this message carries no shutdown information
        emit statusShutdownCountdownChanged(value.shutDown ());
}

void DSDevice::qmlLoaded()
{
    // Called once by main.qml when the dock is built (the dock creates every setting singleton, and `initialize`
    // makes them send their settings to the backend). The dock is built again when the language changes, so a second
    // call must not send `initialize` a second time.
    if (m_qmlReady)
        return;
    logStartupMark(QStringLiteral("qmlLoaded(): QML side ready"));
    m_qmlReady = true;
    emit qmlReady();
    QMetaObject::invokeMethod(this, [this]() {
        tryInitialize();
    }, Qt::QueuedConnection);
}

void DSDevice::repLoaded()
{
    m_repReady = true;
    QMetaObject::invokeMethod(this, [this]() {
        tryInitialize();
    }, Qt::QueuedConnection);
}


QString DSDevice:: generateVersion() {
    QString version =  QString("Version %1.%2.%3 (Build %4)")
            .arg(APP_MAJOR)
            .arg(APP_MINOR)
            .arg(APP_BUILD)
            .arg(BUILD_TIME);

    qDebug() << "📢 "<<version;
    RepDeviceSetting mydata = m_deviceSetting;  // keep current demo/standby, Backend takes them from every UI device setting
    QMap<QString, QString> myinfo;
    myinfo.insert("Version", version);
    mydata.setInfoUI(myinfo);

    Q_EMIT deviceSettingChanged (mydata);
    return version;

}

void DSDevice::tryInitialize()
{
    if (m_qmlReady && m_repReady) {
        qDebug() << "✅ Both QML & Replica ready, sending initialize!";
        QMetaObject::invokeMethod(this, [this]() {
            emit initialize(); // QML init
        }, Qt::QueuedConnection);

        emit generateVersion();


    }
}



