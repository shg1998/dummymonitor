#include "network.h"
#include <QtConcurrentRun>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QThread>
#include <QDebug>
#include <QHostAddress>
#include <QRegularExpression>

NetworkManager::NetworkManager(QObject *parent) : QObject(parent)
{
    refreshInterfaces();
    refreshFirewallRules();
    enableUFWIfNeeded();
}

void NetworkManager::enableUFWIfNeeded()
{
    QProcess checkProcess;
    checkProcess.start("sudo", QStringList() << "ufw" << "status");
    checkProcess.waitForFinished();
    QString output = checkProcess.readAllStandardOutput();

    if (output.contains("Status: inactive")) {
        qDebug() << "🛡️ UFW is inactive. Enabling...";
        QProcess enableProcess;
        enableProcess.start("sudo", QStringList() << "ufw" << "--force" << "enable");
        enableProcess.waitForFinished(5000);
        if (enableProcess.exitCode() == 0) {
            qDebug() << "✅ UFW enabled successfully.";
        } else {
            qWarning() << "❌ Failed to enable UFW:" << enableProcess.readAllStandardError();
        }
    } else {
        qDebug() << "🛡️ UFW already active.";
    }
}

// ------------------------------------------------------------------
// Interface methods (existing)
// ------------------------------------------------------------------
void NetworkManager::refreshInterfaces()
{
    qDebug() << "🔄 refreshInterfaces called";
    fetchInterfaces();
}

void NetworkManager::fetchInterfaces()
{
    QProcess *process = new QProcess(this);
    connect(process, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, [this, process](int exitCode, QProcess::ExitStatus exitStatus) {
        Q_UNUSED(exitStatus);
        if (exitCode == 0) {
            QByteArray data = process->readAllStandardOutput();
            parseInterfaces(data);
        } else {
            qWarning() << "❌ ip -j a failed:" << process->readAllStandardError();
        }
        process->deleteLater();
    });
    process->start("ip", QStringList() << "-j" << "a");
}

void NetworkManager::parseInterfaces(const QByteArray &jsonData)
{
    QJsonDocument doc = QJsonDocument::fromJson(jsonData);
    if (!doc.isArray()) {
        qWarning() << "Invalid JSON from ip command";
        return;
    }

    QVariantList newInterfaces;
    QJsonArray array = doc.array();
    qDebug() << "📡 Total interfaces from ip:" << array.size();

    for (const QJsonValue &val : array) {
        QJsonObject obj = val.toObject();
        QString name = obj["ifname"].toString();
        QString linkType = obj["link_type"].toString();

        if (linkType == "loopback") continue;

        QVariantMap iface;
        iface["name"] = name;
        iface["mac"] = obj["address"].toString();
        iface["type"] = name.startsWith("wl") ? "WIFI" : "WIRE";
        iface["connected"] = (obj["operstate"].toString().toUpper() == "UP");
        iface["ipMethod"] = "static";

        // IPv4
        QJsonArray addrInfo = obj["addr_info"].toArray();
        bool ipFound = false;
        for (const QJsonValue &addrVal : addrInfo) {
            QJsonObject addrObj = addrVal.toObject();
            if (addrObj["family"].toString() == "inet") {
                int prefix = addrObj["prefixlen"].toInt();
                iface["ip"] = addrObj["local"].toString();
                iface["netmask"] = prefixToNetmask(prefix);
                iface["prefixlen"] = prefix;
                iface["gateway"] = "";
                ipFound = true;
                qDebug() << "   ✅ Interface" << name << "has IP:" << iface["ip"].toString();
                break;
            }
        }
        if (!ipFound) {
            iface["ip"] = "Not configured";
            iface["netmask"] = "";
            iface["prefixlen"] = 0;
            iface["gateway"] = "";
            qDebug() << "   ⚠️ Interface" << name << "has no IPv4";
        }

        newInterfaces.append(iface);
    }

    m_interfaces = newInterfaces;
    qDebug() << "📋 Final interfaces count:" << m_interfaces.size();
    emit interfacesChanged();
}

void NetworkManager::setInterfaceConfig(const QString &interfaceName,
                                        bool dhcp,
                                        const QString &ip,
                                        const QString &netmask,
                                        const QString &gateway)
{
    QtConcurrent::run([=]() {
        applyNetplan(interfaceName, dhcp, ip, netmask, gateway);
        QThread::sleep(3);
        QMetaObject::invokeMethod(this, "refreshInterfaces", Qt::QueuedConnection);
    });
}

void NetworkManager::applyNetplan(const QString &interfaceName,
                                  bool dhcp,
                                  const QString &ip,
                                  const QString &netmask,
                                  const QString &gateway)
{
    const QString netplanFile = "/etc/netplan/01-netcfg.yaml";
    const QString yqBin = "sudo /usr/bin/yq";
    bool isWireless = interfaceName.startsWith("wl");
    QString section = isWireless ? "wifis" : "ethernets";

    QStringList commands;
    if (isWireless) {
        commands << QString("%1 -i 'del(.network.ethernets.%2)' %3")
                    .arg(yqBin, interfaceName, netplanFile);
    }

    if (dhcp) {
        commands << QString("%1 -i '.network.%2.%3.dhcp4 = true' %4")
                    .arg(yqBin, section, interfaceName, netplanFile);
        commands << QString("%1 -i 'del(.network.%2.%3.addresses)' %4")
                    .arg(yqBin, section, interfaceName, netplanFile);
        commands << QString("%1 -i 'del(.network.%2.%3.routes)' %4")
                    .arg(yqBin, section, interfaceName, netplanFile);
    } else {
        QString effectiveSubnet = netmask;
        if (effectiveSubnet.isEmpty()) effectiveSubnet = "255.255.255.0";
        int prefix = convertNetmaskToPrefix(effectiveSubnet);
        QString ipCIDR = QString("%1/%2").arg(ip).arg(prefix);

        commands << QString("%1 -i '.network.%2.%3.dhcp4 = false' %4")
                    .arg(yqBin, section, interfaceName, netplanFile);
        commands << QString("%1 -i '.network.%2.%3.addresses = [\"%5\"]' %4")
                    .arg(yqBin, section, interfaceName, netplanFile, ipCIDR);

        if (!gateway.isEmpty()) {
            commands << QString("%1 -i 'del(.network.%2.%3.routes)' %4")
                        .arg(yqBin, section, interfaceName, netplanFile);
            commands << QString("%1 -i '.network.%2.%3.routes[0].to = \"0.0.0.0/0\"' %4")
                        .arg(yqBin, section, interfaceName, netplanFile);
            commands << QString("%1 -i '.network.%2.%3.routes[0].via = \"%5\"' %4")
                        .arg(yqBin, section, interfaceName, netplanFile, gateway);
        }

        commands << QString("%1 -i '.network.%2.%3.nameservers.addresses = [\"8.8.8.8\", \"4.2.2.4\"]' %4")
                    .arg(yqBin, section, interfaceName, netplanFile);
    }

    bool success = true;
    for (const QString &cmd : commands) {
        QProcess process;
        process.start("/bin/bash", QStringList() << "-c" << cmd);
        process.waitForFinished();
        if (process.exitCode() != 0) {
            qWarning() << "Netplan config error:" << process.readAllStandardError();
            success = false;
            break;
        }
    }

    if (success) {
        QProcess apply;
        apply.start("sudo", QStringList() << "netplan" << "apply");
        apply.waitForFinished(10000);
        success = (apply.exitCode() == 0);
    }

    emit operationFinished(success, success ? "Settings applied" : "Failed to apply");
}

int NetworkManager::convertNetmaskToPrefix(const QString &netmask) const
{
    QHostAddress addr(netmask);
    if (addr.protocol() != QAbstractSocket::IPv4Protocol) return 24;
    quint32 val = addr.toIPv4Address();
    int prefix = 0;
    for (int i = 31; i >= 0; i--) {
        if ((val >> i) & 1) prefix++;
        else break;
    }
    return prefix;
}

QString NetworkManager::prefixToNetmask(int prefix) const
{
    if (prefix == 0) return "0.0.0.0";
    quint32 mask = 0xFFFFFFFF << (32 - prefix);
    return QHostAddress(mask).toString();
}

// ------------------------------------------------------------------
// Firewall methods (new)
// ------------------------------------------------------------------
void NetworkManager::refreshFirewallRules()
{
    enableUFWIfNeeded();
    qDebug() << "🛡️ refreshFirewallRules called";
    QtConcurrent::run([this]() {
        QProcess process;
        process.start("sudo", QStringList() << "ufw" << "status");
        process.waitForFinished();
        QString output = process.readAllStandardOutput();
        QVariantList rules = parseUFWStatus(output);
        QMetaObject::invokeMethod(this, [this, rules]() {
            m_firewallRules = rules;
            emit firewallRulesChanged();
        }, Qt::QueuedConnection);
    });
}

QVariantList NetworkManager::parseUFWStatus(const QString &output)
{
    QVariantList rulesList;
    QMap<QString, QVariantMap> portMap;

    // فقط پورت‌های پیش‌فرض (۴ مورد) نمایش داده شوند
    QList<int> defaultPorts = {22, 80, 443, 3306};
    for (int p : defaultPorts) {
        QVariantMap rule;
        rule["port"] = QString::number(p);
        rule["service"] = getServiceName(p);
        rule["inbound"] = false;
        rule["outbound"] = false;
        portMap[QString::number(p)] = rule;
    }

    QStringList lines = output.split("\n");
    for (const QString &line : lines) {
        // خطوط بی‌اهمیت را نادیده بگیر
        if (line.startsWith("To") || line.startsWith("--") || line.trimmed().isEmpty())
            continue;

        // خط "Status: active" یا موارد مشابه را نادیده بگیر
        if (line.startsWith("Status:"))
            continue;

        QStringList parts = line.split(QRegExp("\\s+"), Qt::SkipEmptyParts);
        if (parts.size() < 2) continue;

        QString portPart = parts[0];
        QString action = parts[1];

        // فقط اگر portPart عدد باشد پردازش کن
        bool ok;
        int portNum = portPart.split("/")[0].toInt(&ok);
        if (!ok)
            continue; // عدد نیست → نادیده بگیر

        QString port = QString::number(portNum);

        if (parts.contains("(v6)")) continue;

        bool isOutboundRule = line.contains("OUT");
        bool isAllow = (action.toUpper() == "ALLOW");

        // اگر پورت در نقشه پیش‌فرض وجود دارد، به‌روزرسانی کن
        if (portMap.contains(port)) {
            QVariantMap currentRule = portMap[port];
            if (isOutboundRule) {
                currentRule["outbound"] = isAllow;
            } else {
                currentRule["inbound"] = isAllow;
            }
            portMap[port] = currentRule;
        }
        // اگر پورت دیگری است، نادیده بگیر (چون فقط ۴ پورت می‌خواهیم)
    }

    for (auto key : portMap.keys()) {
        rulesList.append(portMap[key]);
    }
    return rulesList;
}

QString NetworkManager::getServiceName(int port) const
{
    switch(port) {
    case 20: return "FTP Data";
    case 21: return "FTP Control";
    case 22: return "SSH";
    case 23: return "Telnet";
    case 25: return "SMTP";
    case 53: return "DNS";
    case 80: return "HTTP";
    case 110: return "POP3";
    case 143: return "IMAP";
    case 443: return "HTTPS";
    case 3306: return "MySQL";
    case 5432: return "PostgreSQL";
    default: return "Unknown";
    }
}

void NetworkManager::setFirewallRule(int port, bool inbound, bool outbound)
{
    enableUFWIfNeeded ();
    qDebug() << "🔥 setFirewallRule called: port=" << port << " inbound=" << inbound << " outbound=" << outbound;

    if (m_isUpdatingFirewall) return;
    m_isUpdatingFirewall = true;
    emit isUpdatingFirewallChanged();

    QtConcurrent::run([this, port, inbound, outbound]() {
        applyFirewallRule(port, inbound, outbound);
        QMetaObject::invokeMethod(this, "refreshFirewallRules", Qt::QueuedConnection);
        QMetaObject::invokeMethod(this, [this]() {
            m_isUpdatingFirewall = false;
            emit isUpdatingFirewallChanged();
        }, Qt::QueuedConnection);
    });
}

void NetworkManager::applyFirewallRule(int port, bool inbound, bool outbound)
{
    enableUFWIfNeeded();
    QString portStr = QString::number(port) + "/tcp";
    QStringList commands;

    // حذف قوانین قبلی (همه جهات)
    commands << QString("sudo ufw delete allow in %1").arg(portStr);
    commands << QString("sudo ufw delete deny in %1").arg(portStr);
    commands << QString("sudo ufw delete allow out %1").arg(portStr);
    commands << QString("sudo ufw delete deny out %1").arg(portStr);

    // اضافه کردن قوانین جدید
    if (inbound) {
        commands << QString("sudo ufw allow in %1").arg(portStr);
    } else {
        commands << QString("sudo ufw deny in %1").arg(portStr);
    }
    if (outbound) {
        commands << QString("sudo ufw allow out %1").arg(portStr);
    } else {
        commands << QString("sudo ufw deny out %1").arg(portStr);
    }

    for (const QString &cmd : commands) {
        QProcess process;
        process.start("/bin/bash", QStringList() << "-c" << cmd);
        process.waitForFinished(3000);
        if (process.exitCode() != 0) {
            qWarning() << "UFW command failed:" << cmd << process.readAllStandardError();
        } else {
            qDebug() << "✅ UFW command succeeded:" << cmd;
        }
    }

    qDebug() << "✅ Firewall rules updated for port" << port;
}
