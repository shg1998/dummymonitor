#ifndef NETWORKMANAGER_H
#define NETWORKMANAGER_H

#include <QObject>
#include <QVariantList>
#include <QVariantMap>
#include <QProcess>

class NetworkManager : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QVariantList interfaces READ interfaces NOTIFY interfacesChanged)
    Q_PROPERTY(QVariantList firewallRules READ firewallRules NOTIFY firewallRulesChanged)
    Q_PROPERTY(bool isUpdatingFirewall READ isUpdatingFirewall NOTIFY isUpdatingFirewallChanged)

public:
    explicit NetworkManager(QObject *parent = nullptr);

    QVariantList interfaces() const { return m_interfaces; }
    QVariantList firewallRules() const { return m_firewallRules; }
    bool isUpdatingFirewall() const { return m_isUpdatingFirewall; }

    Q_INVOKABLE void refreshInterfaces();
    Q_INVOKABLE void refreshFirewallRules();
    Q_INVOKABLE void setFirewallRule(int port, bool inbound, bool outbound);
    Q_INVOKABLE void setInterfaceConfig(const QString &interfaceName,
                                        bool dhcp,
                                        const QString &ip,
                                        const QString &netmask,
                                        const QString &gateway);

signals:
    void interfacesChanged();
    void firewallRulesChanged();
    void isUpdatingFirewallChanged();
    void operationFinished(bool success, QString message);

private slots:
    void fetchInterfaces();
    void parseInterfaces(const QByteArray &jsonData);
    void applyNetplan(const QString &interfaceName,
                      bool dhcp,
                      const QString &ip,
                      const QString &netmask,
                      const QString &gateway);

private:
    QVariantList m_interfaces;
    QVariantList m_firewallRules;
    bool m_isUpdatingFirewall = false;

    // helpers
    int convertNetmaskToPrefix(const QString &netmask) const;
    QString prefixToNetmask(int prefix) const;
    QString getServiceName(int port) const;
    QVariantList parseUFWStatus(const QString &output);
    void applyFirewallRule(int port, bool inbound, bool outbound);
    void enableUFWIfNeeded();
};

#endif // NETWORKMANAGER_H
