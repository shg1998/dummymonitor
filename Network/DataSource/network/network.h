#ifndef NETWORK_H
#define NETWORK_H

#include <QObject>
#include <QNetworkInterface>
#include <QNetworkConfiguration>
#include <QNetworkConfigurationManager>
#include <QNetworkAccessManager>

#include <QProcess>
#include <atomic>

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
    // settings that were already present when the connection to the backend was made (boot):
    // starts the Central connection again when it was switched on before the shutdown
    void restoreFromSettings(RepNetworkSetting value);

Q_SIGNALS:
    void sendOutNetworkData(RepNetworkResult value);
    // close the TCP links that were accepted before this time (ms since epoch)
    void dropLinksBefore(qint64 ms);



public slots:
    void patient(int bed);
    void centralStart();
    void sendNetworkResult();
    void sendInterfacesOnly();
    void onDisconnectSocket();
    void setCentralConnected(bool connected);
    // the bed number / address changed : close the link of the old bed and identify with the new one
    void reidentify();
    void netplanFinished();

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
    void enableFirewallIfNeeded();
    void deleteFirewallRules(const QString &port);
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
    bool hasLocalAddress(const QString &ip) const;
    bool _netplanBusy = false;              // an address change is being applied
    QString _netplanKey;                    // what is being applied
    bool _netplanPending = false;           // a different request came in meanwhile
    RepNetworkSetting _pendingSetting;
    std::atomic<qint64> _addressAppliedMs{0};   // when netplan finished (the new address is active from then on)
    bool _centralEnabled = false;   // the Central connection is switched on (kept while the interface is reconfigured)
    bool _portsOpened = false;      // firewall ports of the Central are open
    int _openedUdpPort = 0;         // the ports that are open now (the TCP port follows the bed number)
    int _openedTcpPort = 0;
    void syncFirewallPorts();       // opens the current ports, closes the old ones
    void closeCentralPorts();
};

#endif // NETWORK_H
