#ifndef DSDEVICE_H
#define DSDEVICE_H


#include <QtCore/QObject>
#include <QQmlPropertyMap>
#include <QDateTime>


#include "extra/propertyhelper.h"
#include "rep_ipcGlobal_merged.h"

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

    void openPowerDialog();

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
