#ifndef NETWORK_H
#define NETWORK_H

#include <QObject>
#include <QNetworkInterface>
#include <QNetworkConfiguration>
#include <QNetworkConfigurationManager>
#include <QNetworkAccessManager>

#include <QProcess>

#include <QRegularExpression>
#include <QRegularExpressionMatch>
#include <QRegularExpressionMatchIterator>

#include "DataSource/network/udp.h"
#include "rep_ipcGlobal_merged.h"
#include "enumeration/enetwork.h"

using namespace EnumNETWORK;


class Network: public UDP
{
    Q_OBJECT
public:
    explicit Network(QObject *parent = nullptr);
    void getNetworkSetting(RepNetworkSetting value);
    void getFirewallSetting(RepFirewallSetting value);
    void getWifiSetting(RepWifiSetting value);
    void getPatientSetting(RepPatientSetting value);

Q_SIGNALS:
    void sendOutNetworkData(RepNetworkResult value);



public slots:
    void patient(int bed);
    void centralStart();
    void sendNetworkResult();
    void sendInterfacesOnly();
    void onDisconnectSocket();

private slots:
    QList<QMap<QString, QVariant>> getCurrentNetworkInterface();
    QList<QMap<QString, QVariant>> getActiveWireless();
    QString Command(QString value);
    QList<QMap<QString, QVariant>> RegEx(QStringList iwlist,QString iw);
    void setIP(QString ip);

private:
    // QList<QMap<QString, QVariant >> NetworkInterface;
    RepNetworkResult NetworkResult;
    QVariantList getSystemFirewallRules();
    QString getServiceName(int port);
    CentralAdress _CentralAdress;
    void addWifiToNetplan(const QString &ssid, const QString &password, bool isHidden);
    void updateWifiList();
    UDP udp;
    void openPort(int port, Protocol proto, bool inbound = true);
    void closePort(int port, Protocol proto, bool inbound = true);
    const QString NETPLAN_FILE = "/etc/netplan/01-netcfg.yaml";
    QTimer* wifiTimer = nullptr;
    int convertNetmaskToPrefix(const QString &netmask);
    void applyNetplanWithYQ(const QString &interfaceName, const QString &ip, const QString &gateway, const QString &subnetMask, bool isDhcp);
    void setCentralAddressData(RepNetworkSetting ip);
};

#endif // NETWORK_H
