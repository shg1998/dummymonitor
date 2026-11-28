#ifndef DSDEVICE_H
#define DSDEVICE_H


#include <QtCore/QObject>
#include <QQmlPropertyMap>
#include <QDateTime>


#include "extra/propertyhelper.h"
#include "rep_ipcGlobal_merged.h"
#include "../startuptiming.h"
#include "../startupobjects.h"

class DSDevice: public QObject
{
    Q_OBJECT
    QML_PROPERTY_MAP
   // Q_PROPERTY(RepTimerSetting timerSetting READ timerSetting WRITE settimerSetting NOTIFY timerSettingChanged FINAL)
    REP_PROPERTY(RepDeviceSetting,deviceSetting,DeviceSetting,AUTO_EMIT)
    REP_PROPERTY(RepTimerSetting,timepieceSetting,TimepieceSetting,MANUAL_EMIT)
    REP_PROPERTY(RepVolume,volumeSetting,VolumeSetting,MANUAL_EMIT)
  //  AUTO_PROPERTY(RepNotifier, soundNotifier, SoundNotifier)

    AUTO_PROPERTY(bool,isMenuOpen,IsMenuOpen)
    QML_EMIT(RepTimerSetting,timepieceSetting)
    QML_EMIT(RepVolume,volumeSetting)

    public:
        explicit DSDevice(QObject *parent = nullptr);

    Q_INVOKABLE void startSignal();
    Q_INVOKABLE void stopSignal();
    Q_INVOKABLE void resetSignal();
    Q_INVOKABLE void freeze();
    Q_INVOKABLE void playeSound(int target);
    Q_INVOKABLE void setVolume(int target, int vol);
    Q_INVOKABLE void shutdown();
    Q_INVOKABLE void reboot();
    Q_INVOKABLE void getVersion();
    Q_INVOKABLE void requestPowerDialog();
    // startup timing mark from QML: dsDevice.startupMark("what") -> journal line "TIMING what: ..."
    Q_INVOKABLE void startupMark(const QString &what) { logStartupMark(what); }
    // object census of the finished UI (startupobjects.h): how many QML objects of which types, per part of the UI.
    // Only when BEDUI_CENSUS or BEDUI_SAMPLE is set (main.qml checks censusEnabled()).
    Q_INVOKABLE bool censusEnabled() const { return startupobjects::enabled(); }
    Q_INVOKABLE void startupCensus(const QString &label, const QVariantList &roots) { startupobjects::census(label, roots); }
    Q_INVOKABLE void startupCensusEach(const QString &label, const QVariantList &roots) { startupobjects::censusEach(label, roots); }
    Q_INVOKABLE void startupImages(const QString &label, const QVariantList &roots) { startupobjects::images(label, roots); }
    // main.qml reveals the finished UI: tells BedUIS (separate process) to end its startup splash
    Q_INVOKABLE void uiRevealed() { writeUiVisibleMarker(); }
    // main.qml: touch works, the startup is over for the user - the raised CPU priority of main() goes back to normal
    Q_INVOKABLE void startupBoostEnd() { setStartupNice(0); }


    QQmlPropertyMap qDeviceProperty;


Q_SIGNALS:
    // Send to Server
    void initialized(bool Initialized);
    void sendLayoutChanged(RepLayout value);
    // void sendOutDeviceData (RepDeviceSetting value);
    void soundNotifierChanged(RepNotifier);
    //qml
    void initialize();
    void statusServiceChanged(QVariantMap serviceMap);
    void statusVersionChanged(QVariantMap versionMap);
    void statusBatteryChanged(int value,bool ac);
    void statusLowBatteryChanged(bool low);
    // >0: seconds left to the automatic low battery shutdown, 0: canceled, -2: shutting down now
    void statusShutdownCountdownChanged(int seconds);

    void openPowerDialog();
    // sent once, when the QML side is ready (main.qml calls qmlLoaded() after the dock is built): the replica
    // connection is started from it, see main.cpp
    void qmlReady();

public Q_SLOTS:
    void handleStateChanged(QRemoteObjectReplica::State state);
    // Receive from Server to  //ui
    void getStatusService (RepStatusService value);
    void getDeviceSetting (RepDeviceSetting value);
    void getPrphData (RepPrph value);
    void qmlLoaded();
    void repLoaded();




private Q_SLOTS:
    QString generateVersion();
    void tryInitialize();

private:
    RepLayout _Layout;
    bool m_qmlReady = false;
    bool m_repReady = false;

    QTimer m_layoutChangedTimer;



};

#endif // DSDEVICE_H
