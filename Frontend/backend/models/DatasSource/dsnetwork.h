#ifndef DSNETWORK_H
#define DSNETWORK_H

#include <QtCore/QObject>
#include <QQmlPropertyMap>
#include "extra/propertyhelper.h"
#include "rep_ipcGlobal_merged.h"
#include <QQmlPropertyMap>
#include <QNetworkInterface>
#include <QDateTime>

class DSNetwork: public QObject
{
    Q_OBJECT
    QML_PROPERTY_MAP
    REP_PROPERTY(RepNetworkSetting,networkSetting,NetworkSetting,MANUAL_EMIT)
    REP_PROPERTY(RepFirewallSetting,firewallSetting,FirewallSetting,MANUAL_EMIT)
    REP_PROPERTY(RepWifiSetting,wifiSetting,WifiSetting,MANUAL_EMIT)
    Q_PROPERTY(QStringList eths READ eths WRITE setEths NOTIFY ethsChanged )
    Q_PROPERTY(QStringList wlans READ wlans WRITE setWlans NOTIFY wlansChanged )
    AUTO_PROPERTY(bool,isWifi,isWifi)
    QML_EMIT(RepNetworkSetting,networkSetting)
    QML_EMIT(RepFirewallSetting,firewallSetting)
    QML_EMIT(RepWifiSetting,wifiSetting)



public:
    explicit DSNetwork(QObject *parent = nullptr);

    QStringList eths() const;
    void setEths(const QStringList &newEths);

    QStringList wlans() const;
    void setWlans(const QStringList &newWlans);



public Q_SLOTS:
    // Receive from Server to  //ui
    void getNetworkResult (RepNetworkResult value);
    Q_INVOKABLE  QMap<QString, QVariant> getInterface(QString interfaceName);
    Q_INVOKABLE void sendNetworkRequest();
    Q_INVOKABLE   QMultiMap<QString,QMap<QString, QVariant >> filter(QString interfaceName);



Q_SIGNALS:
    // Send to Server
    void networkResultChanged (RepNetworkResult value);
    void ethsChanged();
    void wlansChanged();



private:
    QMultiMap<QString,QMap<QString, QVariant >> m_ethInterfaces;
    QMultiMap<QString,QMap<QString, QVariant >> m_wlanInterfaces;
    QMap<int, QStringList >  m_interfaces;

    QStringList m_eths;
    QStringList m_wlans;
    int isfirstTime=false;


};

#endif // DSNETWORK_H
