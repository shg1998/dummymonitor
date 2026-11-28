#include "network.h"
#include "Service.h"
#include "centrallog.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QProcess>
#include <QTimer>
#include <QtConcurrent>
#include <QFuture>
#include <QThread>
#include <QSet>
#include <algorithm>


Network::Network(QObject *parent)
{
    _CentralAdress.IpCentral = "";
    _CentralAdress.MyIp = "";
    _CentralAdress.MAC = "";
    _CentralAdress.BedNumber = 0;
    _CentralAdress.portUDP = 0;
    _CentralAdress.portTCP = 0;

    // the TCP layer has to drop a link that the Central does not know any more
    connect(&udp, &UDP::centralLinkStale, this, &UDP::centralLinkStale);
}

int Network::convertNetmaskToPrefix(const QString &netmask)
{
    QHostAddress netmaskAddr(netmask);
    if (netmaskAddr.protocol() != QAbstractSocket::IPv4Protocol) {
        return 24;
    }
    quint32 val = netmaskAddr.toIPv4Address();
    int prefix = 0;
    for (int i = 31; i >= 0; i--) {
        if ((val >> i) & 1) prefix++;
        else break;
    }
    return prefix;
}

void Network::applyNetplanWithYQ(const QString &interfaceName, const QString &ip, const QString &gateway, const QString &subnetMask, bool isDhcp)
{
    qDebug() << "⚙️ Configuring Netplan for:" << interfaceName;

    QString yqBin = "sudo /usr/bin/yq";
    QStringList commands;

    bool isWireless = (interfaceName == "wlan0" || interfaceName.startsWith("wl"));

    QString section = isWireless ? "wifis" : "ethernets";

    if (isWireless) {
        commands << QString("%1 -i 'del(.network.ethernets.%2)' %3")
                    .arg(yqBin, interfaceName, NETPLAN_FILE);
    }

    if (isDhcp) {
        commands << QString("%1 -i '.network.%2.%3.dhcp4 = true' %4")
                    .arg(yqBin, section, interfaceName, NETPLAN_FILE);

        commands << QString("%1 -i 'del(.network.%2.%3.addresses)' %4")
                    .arg(yqBin, section, interfaceName, NETPLAN_FILE);

        commands << QString("%1 -i 'del(.network.%2.%3.routes)' %4")
                    .arg(yqBin, section, interfaceName, NETPLAN_FILE);

        commands << QString("%1 -i 'del(.network.%2.%3.nameservers)' %4")
                    .arg(yqBin, section, interfaceName, NETPLAN_FILE);

        if (isWireless) {
            commands << QString("%1 -i '.network.%2.%3.optional = true' %4")
                        .arg(yqBin, section, interfaceName, NETPLAN_FILE);
        }
    }
    else {
        QString effectiveSubnet = subnetMask;

        if (effectiveSubnet.isEmpty()
                || effectiveSubnet == "Not configured") {
            effectiveSubnet = "255.255.255.0";
        }

        int prefix = convertNetmaskToPrefix(effectiveSubnet);

        QString ipCIDR = QString("%1/%2").arg(ip).arg(prefix);

        commands << QString("%1 -i '.network.%2.%3.dhcp4 = false' %4")
                    .arg(yqBin, section, interfaceName, NETPLAN_FILE);

        commands << QString("%1 -i '.network.%2.%3.addresses = [\"%5\"]' %4")
                    .arg(yqBin, section, interfaceName, NETPLAN_FILE, ipCIDR);

        if (!gateway.isEmpty()) {
            commands << QString("%1 -i 'del(.network.%2.%3.routes)' %4")
                        .arg(yqBin, section, interfaceName, NETPLAN_FILE);

            commands << QString("%1 -i '.network.%2.%3.routes[0].to = \"0.0.0.0/0\"' %4")
                        .arg(yqBin, section, interfaceName, NETPLAN_FILE);

            commands << QString("%1 -i '.network.%2.%3.routes[0].via = \"%5\"' %4")
                        .arg(yqBin, section, interfaceName, NETPLAN_FILE, gateway);
        }

        commands << QString("%1 -i '.network.%2.%3.nameservers.addresses = [\"8.8.8.8\", \"4.2.2.4\"]' %4")
                    .arg(yqBin, section, interfaceName, NETPLAN_FILE);

        if (isWireless) {
            commands << QString("%1 -i '.network.%2.%3.optional = true' %4")
                        .arg(yqBin, section, interfaceName, NETPLAN_FILE);
        }
    }

    bool success = true;
    for (const QString &cmd : commands) {
        QProcess process;
        process.start("/bin/bash", QStringList() << "-c" << cmd);
        process.waitForFinished();

        QString errorOutput = process.readAllStandardError();

        if (process.exitCode() != 0 && !errorOutput.contains("does not exist")) {
            qDebug() << "❌ YQ Error executing:" << cmd;
            qDebug() << "   Stderr:" << errorOutput;
            success = false;
            break;
        }
    }

    if (success) {
        qDebug() << "✅ YAML updated successfully. Applying changes...";

        QProcess applyProcess;
        applyProcess.start("sudo", QStringList() << "netplan" << "apply");

        bool finished = applyProcess.waitForFinished(10000);

        if (finished && applyProcess.exitCode() == 0) {
            qDebug() << "🚀 Netplan applied successfully!";
        } else {
            qDebug() << "⚠️ Netplan apply failed or timed out:" << applyProcess.readAllStandardError();
        }
    }
}

static bool isIPv4Text(const QString &text)
{
    const QStringList parts = text.trimmed().split('.');
    if (parts.size() != 4)
        return false;
    return QHostAddress(text.trimmed()).protocol() == QAbstractSocket::IPv4Protocol;
}

bool Network::hasLocalAddress(const QString &ip) const
{
    const QHostAddress wanted(ip.trimmed());
    return QNetworkInterface::allAddresses().contains(wanted);
}

void Network::setCentralAddressData(RepNetworkSetting value)
{
    // an empty Central address is the request to switch the Central off
    if(!value.isCentral() && value.ipCentral ().trimmed () == ""){
        _centralEnabled = false;
        udp.kill ();
        closeCentralPorts();
    }
    if(!(_CentralAdress.BedNumber > 0))
        _CentralAdress.BedNumber = 1;

    // every field is only taken when it is meaningful, other pages send placeholders for the ones they do not edit
    if(isIPv4Text(value.ipCentral()))
        _CentralAdress.IpCentral = value.ipCentral().trimmed();
    if(isIPv4Text(value.ip()))
        _CentralAdress.MyIp = value.ip().trimmed();
    if(value.mac().trimmed() != "")
        _CentralAdress.MAC = value.mac();
    if(value.portUDP() > 0)
        _CentralAdress.portUDP = value.portUDP();
    if(value.portTCP() > 0)
        _CentralAdress.portTCP = value.portTCP();
}

void Network::onDisconnectSocket(){
    qDebug() << "Central link lost, waiting for the Central to connect again...";
    // the UDP side stays up and identifies this bedside again with the next status packet of the Central
    udp.linkLost();
    if (_centralEnabled && _CentralAdress.portTCP > 0) {
        centralStart();     // does nothing more than refresh when it is already running
    }
}

// RepNetworkResult.status carries the Central connection state to the UI (1 = connected)
void Network::setCentralConnected(bool connected)
{
    udp.setTcpConnected(connected);
    NetworkResult.setStatus(connected ? 1 : 0);
    Q_EMIT sendOutNetworkData(NetworkResult);
}

// the Central connection is always on : it is started at boot whatever the saved isCentral flag is
void Network::restoreFromSettings(RepNetworkSetting value)
{
    if (value.timestamp() <= 0)
        return;
    value.setIsCentral(true);
    qDebug() << "Starting the Central connection";
    getNetworkSetting(value);
}

// close the link of the old bed / address and identify with the current ones (the Central connects again by itself)
void Network::reidentify()
{
    udp.releaseIdentify();      // the new address is final now
    if (!_centralEnabled)
        return;
    centralLog("Bed number / address changed, identifying again");
    // The TCP layer closes the links that belong to the old address / bed. A link that was accepted after the new
    // address was applied is already on the new address and is kept (the Central found it by itself, e.g. at boot).
    Q_EMIT dropLinksBefore(_addressAppliedMs.load() > 0 ? _addressAppliedMs.load()
                                                       : QDateTime::currentMSecsSinceEpoch());
    udp.forceIdentify();
}

// the address change is finished : run the request that came in the meantime
void Network::netplanFinished()
{
    _netplanBusy = false;
    if (_netplanPending) {
        _netplanPending = false;
        getNetworkSetting(_pendingSetting);
    }
}

void Network::getNetworkSetting(RepNetworkSetting value)
{
    qDebug() << "📥📥📥 getNetworkSetting CALLED: ts=" << value.timestamp()
             << "ip=" << value.ip() << "ipMethod=" << value.ipMethod()
             << "name=" << value.name();

    if(value.timestamp() <= 0) {
        qDebug() << "❌ Invalid timestamp, ignoring request";
        sendInterfacesOnly();
        return;
    }

    setCentralAddressData(value);

    const bool isDhcp = (value.ipMethod() == 1) || (value.ip().toUpper() == "DHCP");

    if(value.isCentral()){
        _centralEnabled = true;
    }

    // Selecting "Central" (isCentral) only starts the connection. The interface is configured when a message carries an
    // address, or at start when the saved address is not on the interface (static address that was not applied).
    const bool hasAddress = value.ip().trimmed() != "";
    const bool needInterfaceConfig = hasAddress && (!value.isCentral() || (!isDhcp && !hasLocalAddress(value.ip())));

    if(needInterfaceConfig) {

        QString ifaceName = value.name();
        if (ifaceName.isEmpty()) ifaceName = "eth0";

        QString ip = value.ip();
        QString gateway = value.gateway();
        QString subnet = value.subnetMask();
        // The same request comes again while it is still being applied (at boot : saved settings of the backend, then
        // the UI sends them again). Applying netplan twice restarts the interface twice, and every restart cuts the
        // link that the Central made in between (connected, dropped, connected).
        const QString key = QStringList({ifaceName, ip, gateway, subnet, isDhcp ? "1" : "0"}).join('|');
        if (_netplanBusy) {
            if (key != _netplanKey) {       // another address : after this one
                _pendingSetting = value;
                _netplanPending = true;
            }
            qDebug() << "Address change already in progress, not applied again";
            return;
        }
        _netplanBusy = true;
        _netplanKey = key;
        _addressAppliedMs = 0;

        const bool restartCentral = _centralEnabled;
        // Until the new address is applied the Central must not be told about this bedside : it would connect to the
        // old address, and that link is lost again when the address changes (connected, dropped, connected).
        // 6 s wait + netplan (10 s at most) + margin. reidentify() releases the hold earlier.
        if (restartCentral)
            udp.holdIdentify(40000);
        QtConcurrent::run([=]() {
            applyNetplanWithYQ(ifaceName, ip, gateway, subnet, isDhcp);
            _addressAppliedMs = QDateTime::currentMSecsSinceEpoch();
            QThread::sleep(6);
            QMetaObject::invokeMethod(this, "sendInterfacesOnly", Qt::QueuedConnection);
            if (restartCentral) {
                QMetaObject::invokeMethod(this, "centralStart", Qt::QueuedConnection);
                // the address of this bedside changed : the Central has to learn it
                QMetaObject::invokeMethod(this, "reidentify", Qt::QueuedConnection);
            }
            QMetaObject::invokeMethod(this, "netplanFinished", Qt::QueuedConnection);
        });
    } else if(value.isCentral()) {
        centralStart();
    } else {
        qDebug() << "refresh :))";
        sendInterfacesOnly ();
    }
}

QString Network::getServiceName(int port)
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

QVariantList Network::getSystemFirewallRules()
{
    QVariantList rulesList;
    QMap<QString, QVariantMap> portMap;

    QProcess process;
    process.start("sudo", QStringList() << "ufw" << "status");
    process.waitForFinished();

    QString output = process.readAllStandardOutput();
    QStringList lines = output.split("\n");

    /*
     Sample Output parsing:
     To                         Action      From
     --                         ------      ----
     22                         ALLOW       Anywhere
     80/tcp                     DENY        Anywhere
     443                        ALLOW OUT   Anywhere
    */

    QList<int> defaultPorts = {22, 80, 443,3306};
    QSet<QString> inboundSeen;
    QSet<QString> outboundSeen;
    for(int p : defaultPorts) {
        QVariantMap rule;
        rule["port"] = QString::number(p);
        rule["service"] = getServiceName(p);
        rule["inbound"] = false;
        rule["outbound"] = false;
        portMap[QString::number(p)] = rule;
    }

    for (const QString &line : lines) {
        if (line.startsWith("To") || line.startsWith("--") || line.trimmed().isEmpty()) continue;

        QStringList parts = line.split(QRegExp("\\s+"), Qt::SkipEmptyParts);
        if (parts.size() < 2) continue;

        QString portPart = parts[0];
        QString action = parts[1];

        QString port = portPart.split("/")[0];

        if (parts.contains("(v6)")) continue;

        bool isOutboundRule = line.contains("OUT");
        bool isAllow = (action.toUpper() == "ALLOW");

        if (!portMap.contains(port)) {
            QVariantMap newRule;
            newRule["port"] = port;
            newRule["service"] = getServiceName(port.toInt());
            newRule["inbound"] = false;
            newRule["outbound"] = false;
            portMap[port] = newRule;
        }

        // ufw applies the first matching rule, so only the first rule of each port/direction counts
        QSet<QString> &seen = isOutboundRule ? outboundSeen : inboundSeen;
        if (seen.contains(port)) continue;
        seen.insert(port);

        QVariantMap currentRule = portMap[port];
        if (isOutboundRule) {
            currentRule["outbound"] = isAllow;
        } else {
            currentRule["inbound"] = isAllow;
        }
        portMap[port] = currentRule;
    }

    for(auto key : portMap.keys()) {
        rulesList.append(portMap[key]);
    }

    return rulesList;
}

void Network::getFirewallSetting(RepFirewallSetting value)
{
    qDebug() << "🛡️ getFirewallSetting Requested";

    if (value.timestamp() <= 0) return;

    int portInt = value.port();
    bool inbound = value.isInbound();
    bool outbound = value.isOutbound();

    QtConcurrent::run([=]() {
        QString port = QString::number(portInt);
        QStringList commands;

        // rules have no effect while ufw is inactive
        enableFirewallIfNeeded();

        // an older rule for this port (e.g. "3306/tcp" added by SetupWizard/openPort) would still match
        // first and win over the new one, so remove every rule on this port before adding the new ones
        deleteFirewallRules(port);

        if (inbound) {
            commands << QString("sudo ufw allow in %1").arg(port);
        } else {
            commands << QString("sudo ufw deny in %1").arg(port);
            // ufw only filters new connections; drop the ones already established to this port (best effort)
            commands << QString("sudo -n conntrack -D -p tcp --orig-port-dst %1").arg(port);
            commands << QString("sudo -n conntrack -D -p udp --orig-port-dst %1").arg(port);
        }

        if (outbound) {
            commands << QString("sudo ufw allow out %1").arg(port);
        } else {
            commands << QString("sudo ufw deny out %1").arg(port);
        }

        for (const QString &cmd : commands) {
            QProcess process;
            process.start("/bin/bash", QStringList() << "-c" << cmd);

            if (!process.waitForFinished(3000)) {
                qWarning() << "Command timed out or failed:" << cmd;
                process.kill();
                process.waitForFinished();
            }
        }

        qDebug() << "✅ Firewall rules updated via Background Thread for port" << port;

        QVariantList firewallRules = getSystemFirewallRules();
        NetworkResult.setFirewall(firewallRules);
        Q_EMIT sendOutNetworkData(NetworkResult);
    });
}

void Network::enableFirewallIfNeeded()
{
    QString status = Command("sudo ufw status");

    if (status.contains("Status: inactive")) {
        qDebug() << "🛡️ UFW is inactive. Enabling...";
        Command("sudo ufw --force enable");
    }
}

void Network::deleteFirewallRules(const QString &port)
{
    // "[ 3] 3306/tcp   ALLOW IN   Anywhere" , "[ 7] 3306 (v6)   DENY IN   Anywhere (v6)" , ...
    QRegularExpression rulePattern(QString("^\\[\\s*(\\d+)\\]\\s+%1(/(tcp|udp))?\\s")
                                   .arg(QRegularExpression::escape(port)));

    QList<int> ruleNumbers;
    const QStringList lines = Command("sudo ufw status numbered").split('\n');
    for (const QString &line : lines) {
        QRegularExpressionMatch match = rulePattern.match(line.trimmed());
        if (match.hasMatch())
            ruleNumbers.append(match.captured(1).toInt());
    }

    // delete from the bottom up so the remaining numbers stay valid
    std::sort(ruleNumbers.begin(), ruleNumbers.end(), std::greater<int>());
    for (int number : ruleNumbers)
        Command(QString("sudo ufw --force delete %1").arg(number));
}

void Network::sendInterfacesOnly()
{
    NetworkResult.setInterface(QList<QMap<QString, QVariant>>());
    Q_EMIT sendOutNetworkData(NetworkResult);

    QList<QMap<QString, QVariant>> NetworkInterface = getCurrentNetworkInterface();
    NetworkResult.setInterface(NetworkInterface);
    Q_EMIT sendOutNetworkData(NetworkResult);

    qDebug() << "✅ Signal emitted!";
}

void Network::addWifiToNetplan(const QString &ssid, const QString &password, bool isHidden)
{
    qDebug() << "📡 Adding Wi-Fi to Netplan:" << ssid;

    QString yqBin = "sudo /usr/bin/yq";
    QString netplanFile = "/etc/netplan/01-netcfg.yaml";

    auto needsQuotes = [](const QString &str) -> bool {
        return str.contains(' ')  ||
                str.contains('$')  ||
                str.contains('#')  ||
                str.contains(':')  ||
                str.contains('\'') ||
                str.contains('"')  ||
                str.contains('\\');
    };

    auto escapeForShell = [](const QString &str) -> QString {
        QString escaped = str;
        escaped.replace("\\", "\\\\");
        escaped.replace("\"", "\\\"");
        return escaped;
    };

    bool ssidNeedsQuotes = needsQuotes(ssid);

    QString escapedSsid = escapeForShell(ssid);
    QString escapedPassword = escapeForShell(password);

    QStringList commands;

    commands << QString("%1 -i '.network.wifis.wlan0.dhcp4 = true' %2")
                .arg(yqBin, netplanFile);

    commands << QString("%1 -i '.network.wifis.wlan0.optional = true' %2")
                .arg(yqBin, netplanFile);

    QString ssidKey;
    if (ssidNeedsQuotes) {
        ssidKey = QString("[\"%1\"]").arg(escapedSsid);
    } else {
        ssidKey = escapedSsid;
    }

    QString passwordValue = QString("\"%1\"").arg(escapedPassword);

    commands << QString("%1 -i '.network.wifis.wlan0.access-points.%2.password = %3' %4")
                .arg(yqBin, ssidKey, passwordValue, netplanFile);

    if (isHidden) {
        commands << QString("%1 -i '.network.wifis.wlan0.access-points.%2.hidden = true' %3")
                    .arg(yqBin, ssidKey, netplanFile);
    }

    bool success = true;
    for (const QString &cmd : commands) {
        qDebug() << "🔧 Running:" << cmd;

        QProcess process;
        process.start("/bin/bash", QStringList() << "-c" << cmd);
        process.waitForFinished(5000);

        if (process.exitCode() != 0) {
            qDebug() << "❌ YQ Error:" << process.readAllStandardError();
            success = false;
            break;
        } else {
            qDebug() << "✅ Command OK";
        }
    }

    if (success) {
        qDebug() << "✅ Wi-Fi config added. Applying netplan...";

        QProcess catProcess;
        catProcess.start("cat", QStringList() << netplanFile);
        catProcess.waitForFinished();

        QProcess applyProcess;
        applyProcess.start("sudo", QStringList() << "netplan" << "apply");

        if (!applyProcess.waitForFinished(10000)) {
            qDebug() << "⚠️ Netplan apply timeout";
        } else if (applyProcess.exitCode() == 0) {
            qDebug() << "🚀 Netplan applied!";
        } else {
            qDebug() << "❌ Apply failed:" << applyProcess.readAllStandardError();
        }
    }
}

void Network::getWifiSetting(RepWifiSetting value)
{
    qDebug() << "🛡️ getWifiSetting Requested";

    if (value.timestamp() <= 0) return;

    QString ssid = value.ssid();
    QString password = value.password();

    if (ssid.isEmpty()) {
        qDebug() << "❌ SSID is empty!";
        return;
    }



    QtConcurrent::run([=]() {
        if(password.isEmpty ()){
            updateWifiList();
        }
        else {
            addWifiToNetplan(ssid, password, false);

            qDebug() << "🔄 Refreshing Wi-Fi list only...";

            QThread::sleep(5);

            updateWifiList();
        }
    });
}

void Network::updateWifiList(){
    QList<QMap<QString, QVariant>> wifiList = getActiveWireless();
    NetworkResult.setIwlist(wifiList);
    Q_EMIT sendOutNetworkData(NetworkResult);
}

void Network::getPatientSetting(RepPatientSetting value)
{
    qDebug()<<"Ptime: "<<value.timestamp ();
    qDebug()<<"patient: "<<value.bedNo ();
    if  (value.timestamp ()>0){
        // The address and the port of the Central link do not come from here : they follow the bed number in the
        // network settings (Adapters), and a change of them closes the link and identifies again (TCP::getNetworkSetting,
        // getNetworkSetting). Reacting here too would drop a good link at boot, when the bed number is corrected
        // from the saved one.
        _CentralAdress.BedNumber = value.bedNo ();
        udp.setBedNumber(_CentralAdress.BedNumber);
    }
}

QString prefixToNetmask(int prefix) {
    if (prefix == 0) return "0.0.0.0";
    quint32 mask = 0xFFFFFFFF << (32 - prefix);
    return QHostAddress(mask).toString();
}

QList<QMap<QString,QVariant>> Network::getCurrentNetworkInterface()
{
    QList<QMap<QString, QVariant>> NetworkInterface;

    qDebug() << "🔍 Starting Network Discovery (via ip -j a)...";

    QProcess process;
    process.start("ip", QStringList() << "-j" << "a");
    process.waitForFinished();

    QByteArray jsonData = process.readAllStandardOutput();
    QJsonDocument doc = QJsonDocument::fromJson(jsonData);

    if (!doc.isArray()) {
        qDebug() << "❌ Error: Failed to parse 'ip -j a' output!";
        return NetworkInterface;
    }

    QJsonArray interfaces = doc.array();
    qDebug() << "📊 Raw interfaces found by OS:" << interfaces.size();

    for (const QJsonValue &val : interfaces) {
        QJsonObject obj = val.toObject();

        QString name = obj["ifname"].toString();
        QString operstate = obj["operstate"].toString();
        QString linkType = obj["link_type"].toString();

        qDebug() << "   ➡️ Checking Interface:" << name
                 << "| State:" << operstate
                 << "| LinkType:" << linkType;

        if (linkType == "loopback") {
            qDebug() << "      🚫 Skipping Loopback (lo)";
            continue;
        }

        QJsonArray flagArray = obj["flags"].toArray();
        QStringList flagList;
        for(const QJsonValue &f : flagArray) flagList.append(f.toString());
        QString flags = flagList.join(",");

        QMap<QString, QVariant> interface;
        interface.insert("Index", obj["ifindex"].toInt());
        interface.insert("Name", name);
        interface.insert("MTU", obj["mtu"].toInt());
        interface.insert("MAC", obj["address"].toString());
        interface.insert("Flags", flags);
        interface.insert("type", name.startsWith("wl") ? "WIFI" : "Ethernet");

        bool isConnected = (operstate.toUpper() == "UP");
        interface.insert("connected", isConnected);

        QJsonValue addrValCheck = obj.value("addr_info");
        if (!addrValCheck.isArray()) {
            qDebug() << "      ⚠️ No addr_info array at all (probably DOWN interface)";
            interface.insert("IpV4", "Not configured");
            interface.insert("netmask", "");
            interface.insert("broadcast", "");
            interface.insert("prefixlen", "");
            NetworkInterface.append(interface);
            continue;
        }

        QJsonArray addrInfo = addrValCheck.toArray();

        bool ipv4Found = false;

        for (const QJsonValue &addrVal : addrInfo) {
            QJsonObject addrObj = addrVal.toObject();

            if (addrObj["family"].toString() == "inet") {

                QString ip = addrObj["local"].toString();
                qDebug() << "      ✅ IPv4 Found:" << ip;

                QMap<QString, QVariant> ifaceWithIp = interface;
                int prefixLen = addrObj["prefixlen"].toInt();

                ifaceWithIp.insert("IpV4", ip);
                ifaceWithIp.insert("prefixlen", QString::number(prefixLen));
                ifaceWithIp.insert("netmask", prefixToNetmask(prefixLen));
                ifaceWithIp.insert("broadcast", addrObj["broadcast"].toString());

                NetworkInterface.append(ifaceWithIp);
                ipv4Found = true;
            }
        }

        if (!ipv4Found) {
            qDebug() << "      ⚠️ No IPv4 Configured (Cable might be unplugged or no DHCP)";
            interface.insert("IpV4", "Not configured");
            interface.insert("netmask", "");
            interface.insert("broadcast", "");
            interface.insert("prefixlen", "");

            NetworkInterface.append(interface);
        }
    }

    qDebug() << "🏁 Final List Size to UI:" << NetworkInterface.size();

    return NetworkInterface;
}

QList<QMap<QString, QVariant>> Network::getActiveWireless()
{
    QString iwlist = Command("sudo iwlist wlan0 scan");

    QString nmcli = Command("nmcli -t -f active,ssid dev wifi");

    return RegEx(iwlist.split("Cell "), nmcli);
}

QString Network::Command(QString value)
{
    QString  wifiScan = value;
    QProcess process;
    process.start("/bin/bash", {"-c" , wifiScan});
    process.waitForFinished();
    QString wirelessInfo = process.readAllStandardOutput ();
    QString wirelessError = process.readAllStandardError ();

    return wirelessInfo;
}

QList<QMap<QString, QVariant>> Network::RegEx(QStringList wifiList, QString wifiCurent)
{
    QList<QMap<QString, QVariant>> WiFisList;
    QMap<QString, QMap<QString, QVariant>> bestWiFiBySSID;

    QString connectedSSID = "";
    QStringList nmcliLines = wifiCurent.split('\n', Qt::SkipEmptyParts);

    for (const QString &line : nmcliLines) {
        QStringList parts = line.split(':');
        if (parts.size() >= 2 && parts[0] == "yes") {
            connectedSSID = parts[1];
            break;
        }
    }

    QRegularExpression reAddress("Address: ([0-9A-Fa-f:]{17})");
    QRegularExpression reESSID("ESSID:\"([^\"]*)\"");

    QRegularExpression reSignalDbm("Signal level=(-?\\d+) dBm");

    QRegularExpression reQualityFraction("Quality[=:]\\s*(\\d+)/(\\d+)");
    QRegularExpression reSignalFraction("Signal level[=:]\\s*(\\d+)/(\\d+)");

    QRegularExpression reKey("Encryption key:(on|off)");

    for (int k = 0; k < wifiList.size(); k++) {
        QString cellContent = wifiList[k];

        QRegularExpressionMatch matchAddr = reAddress.match(cellContent);
        if (!matchAddr.hasMatch()) continue;

        QString mac = matchAddr.captured(1).toUpper();

        QString ssid = "";
        QRegularExpressionMatch matchSSID = reESSID.match(cellContent);
        if (matchSSID.hasMatch()) {
            ssid = matchSSID.captured(1);
        }
        if (ssid.isEmpty())
            ssid = "Hidden Network";

        int qualityPercent = 0;
        int signalLevelInt = 0;
        int dBmValue = -100;

        // ✅ اول سعی کن dBm رو پیدا کنی
        QRegularExpressionMatch matchDbm = reSignalDbm.match(cellContent);
        if (matchDbm.hasMatch()) {
            dBmValue = matchDbm.captured(1).toInt();

            // تبدیل dBm به درصد (0-100%)
            if (dBmValue >= -50) {
                qualityPercent = 100;
            } else if (dBmValue <= -100) {
                qualityPercent = 0;
            } else {
                qualityPercent = 2 * (dBmValue + 100);
            }
        }
        // ✅ اگه dBm نبود، فرمت Quality=X/Y رو بررسی کن
        else {
            QRegularExpressionMatch matchQuality = reQualityFraction.match(cellContent);
            QRegularExpressionMatch matchSignal = reSignalFraction.match(cellContent);

            if (matchQuality.hasMatch()) {
                int qualityNum = matchQuality.captured(1).toInt();
                int qualityDen = matchQuality.captured(2).toInt();

                if (qualityDen > 0) {
                    qualityPercent = (qualityNum * 100) / qualityDen;
                }
            }

            if (matchSignal.hasMatch()) {
                int signalNum = matchSignal.captured(1).toInt();
                int signalDen = matchSignal.captured(2).toInt();

                if (signalDen > 0) {
                    int signalPercent = (signalNum * 100) / signalDen;

                    // اگه Quality نداشتیم، از Signal استفاده کن
                    if (qualityPercent == 0) {
                        qualityPercent = signalPercent;
                    }

                    // تبدیل درصد به dBm (تقریبی)
                    dBmValue = -100 + (signalPercent / 2);
                }
            }
        }

        if (qualityPercent >= 75) signalLevelInt = 4;
        else if (qualityPercent >= 50) signalLevelInt = 3;
        else if (qualityPercent >= 25) signalLevelInt = 2;
        else if (qualityPercent > 0) signalLevelInt = 1;
        else signalLevelInt = 0;

        bool isEncrypted = false;
        QRegularExpressionMatch matchKey = reKey.match(cellContent);
        if (matchKey.hasMatch()) {
            isEncrypted = (matchKey.captured(1) == "on");
        }

        QString securityType = "None";
        if (isEncrypted) {
            if (cellContent.contains("WPA2")) securityType = "WPA2";
            else if (cellContent.contains("WPA")) securityType = "WPA";
            else securityType = "WEP";
        }

        bool isConnected = (!connectedSSID.isEmpty() && ssid == connectedSSID);

        QMap<QString, QVariant> wifi;
        wifi.insert("MAC", mac);
        wifi.insert("ssid", ssid);
        wifi.insert("ESSID", ssid);
        wifi.insert("Quality", qualityPercent);
        wifi.insert("signal", signalLevelInt);
        wifi.insert("dBm", dBmValue);
        wifi.insert("Signal level", QString::number(qualityPercent) + "%");
        wifi.insert("Encryption key", isEncrypted);
        wifi.insert("security", securityType);
        wifi.insert("connected", isConnected);


        if (!bestWiFiBySSID.contains(ssid)) {
            bestWiFiBySSID[ssid] = wifi;
        } else {
            int currentBestQuality = bestWiFiBySSID[ssid]["Quality"].toInt();
            if (qualityPercent > currentBestQuality) {
                bestWiFiBySSID[ssid] = wifi;
            }
        }
    }

    for (const QString &ssid : bestWiFiBySSID.keys()) {
        WiFisList.append(bestWiFiBySSID[ssid]);
    }

    qDebug() << "📡 Total unique SSIDs:" << WiFisList.size();

    return WiFisList;
}

void Network::sendNetworkResult()
{
    QList<QMap<QString, QVariant>> NetworkInterface = getCurrentNetworkInterface();

    QList<QMap<QString, QVariant>> wifiList = getActiveWireless();

    NetworkResult.setInterface(NetworkInterface);
    NetworkResult.setIwlist(wifiList);

    QVariantList firewallRules = getSystemFirewallRules();
    NetworkResult.setFirewall(firewallRules);

    Q_EMIT sendOutNetworkData(NetworkResult);
}

void Network::setIP(QString ip)
{
    QString setbuff;
    //   QByteArray ba = ip.toLocal8Bit();
    // char* ip_buff = ba.data ();
    setbuff = QString("ifconfig eth0 %1 netmask 255.255.255.0 up").arg(ip);
    //  setbuff.sprintf("ifconfig eth0 %s netmask 255.255.255.0 up",ip_buff);
    qDebug() << setbuff;

    QProcess process;
    process.start("/bin/bash", {"-c" , setbuff});
    process.waitForFinished();
    qDebug() << process.readAllStandardOutput();
    qDebug() << "test";
    qDebug() << process.readAllStandardError();

    sendNetworkResult();


}

void Network::patient(int bed)
{
    _CentralAdress.BedNumber = bed;
    udp.setBedNumber(bed);
}

void Network::openPort(int port, Protocol proto, bool inbound)
{
    QString protoStr = (proto == Protocol::TCP) ? "tcp" : "udp";
    QString direction = inbound ? "in" : "out";

    QString cmd = QString("sudo ufw allow %1 %2/%3")
            .arg(direction)
            .arg(port)
            .arg(protoStr);

    qDebug() << "🔓 Opening port:" << cmd;

    QProcess process;
    process.start("/bin/bash", {"-c", cmd});

    if (!process.waitForFinished(3000)) {
        qWarning() << "❌ Timeout opening port";
        process.kill();
        return;
    }

    if (process.exitCode() == 0) {
        qDebug() << "✅ Port opened:" << port << protoStr;
    } else {
        qWarning() << "⚠️ UFW error:" << process.readAllStandardError();
    }
}

void Network::closePort(int port, Protocol proto, bool inbound)
{
    QString protoStr = (proto == Protocol::TCP) ? "tcp" : "udp";
    QString direction = inbound ? "in" : "out";

    QString cmd = QString("sudo ufw delete allow %1 %2/%3")
            .arg(direction)
            .arg(port)
            .arg(protoStr);

    qDebug() << "🔒 Closing port:" << cmd;

    QProcess process;
    process.start("/bin/bash", {"-c", cmd});

    if (!process.waitForFinished(3000)) {
        qWarning() << "❌ Timeout closing port";
        process.kill();
        return;
    }

    if (process.exitCode() == 0) {
        qDebug() << "✅ Port closed:" << port << protoStr;
    } else {
        qWarning() << "⚠️ UFW error:" << process.readAllStandardError();
    }
}


void Network::centralStart()
{
    qDebug() << _CentralAdress.MyIp;
    qDebug() << _CentralAdress.IpCentral;

    QHostAddress centralip(_CentralAdress.IpCentral);
    // the own address is optional here : it is taken from the interface when it is not configured
    if (QAbstractSocket::IPv4Protocol == centralip.protocol() && _CentralAdress.portUDP > 0){
        qDebug()<< "Trying to start udp :)";
        syncFirewallPorts();
        udp.run(_CentralAdress);
    }
}

void Network::closeCentralPorts()
{
    if (!_portsOpened)
        return;
    if (_openedUdpPort > 0)
        closePort(_openedUdpPort, Protocol::UDP, true);
    if (_openedTcpPort > 0)
        closePort(_openedTcpPort, Protocol::TCP, true);
    _portsOpened = false;
    _openedUdpPort = _openedTcpPort = 0;
}

// The TCP port follows the bed number, so the firewall rules are changed when the port changes
void Network::syncFirewallPorts()
{
    if (_portsOpened && (_openedUdpPort != _CentralAdress.portUDP || _openedTcpPort != _CentralAdress.portTCP))
        closeCentralPorts();
    if (_portsOpened)
        return;
    if (_CentralAdress.portUDP > 0)
        openPort(_CentralAdress.portUDP, Protocol::UDP, true);
    if (_CentralAdress.portTCP > 0)
        openPort(_CentralAdress.portTCP, Protocol::TCP, true);
    _openedUdpPort = _CentralAdress.portUDP;
    _openedTcpPort = _CentralAdress.portTCP;
    _portsOpened = true;
}
