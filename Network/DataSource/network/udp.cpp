#include "udp.h"
#include "centrallog.h"
#include <QHostAddress>
#include <QNetworkInterface>
#include <QDateTime>

#include <QTextStream>
#include <QString>

namespace {
const int WATCHDOG_MS = 2000;
// Minimum time between two identification packets. The Central needs a moment to connect and to list the
// bedside; a second identification in the meantime makes it start the connection again (connection churn).
// It is only repeated when the first one was not answered at all.
const qint64 IDENT_MIN_INTERVAL_MS = 10000;
// The Central keeps listing this bedside while no TCP link is up (it may still hold a dead connection).
// After this time the identification is sent anyway, so the Central can replace the old connection.
const qint64 LISTED_WITHOUT_LINK_MS = 20000;
const qint64 IDENT_RETRY_WHEN_LISTED_MS = 5000;
// TCP is up here but the Central does not list the bedside any more for this long : it dropped the link
const qint64 NOT_LISTED_WITH_LINK_MS = 8000;
}

UDP::UDP(QObject *parent) :
    QObject(parent)
{
    _CentralAdress.portUDP = 0;
    _CentralAdress.portTCP = 0;
    _CentralAdress.BedNumber = 0;

    socket = new QUdpSocket(this);

    connect(socket, SIGNAL(readyRead()), this, SLOT(readyRead()));

    watchdog = new QTimer(this);
    watchdog->setInterval(WATCHDOG_MS);
    connect(watchdog, SIGNAL(timeout()), this, SLOT(onWatchdog()));
}

bool UDP::bindSocket()
{
    if (socket->state() == QAbstractSocket::BoundState)
        return true;

    socket->close();
    const bool ok = socket->bind(QHostAddress::AnyIPv4, quint16(_CentralAdress.portUDP),
                                 QAbstractSocket::ShareAddress | QAbstractSocket::ReuseAddressHint);
    if (!ok)
        qDebug() << "UDP bind failed on port" << _CentralAdress.portUDP << socket->errorString();
    return ok;
}

void UDP::run(CentralAdress value)
{
    const bool samePort = running && value.portUDP == _CentralAdress.portUDP;

    _CentralAdress.IpCentral = value.IpCentral;
    _CentralAdress.MyIp = value.MyIp;
    _CentralAdress.MAC = value.MAC;
    _CentralAdress.portUDP = value.portUDP;
    _CentralAdress.portTCP = value.portTCP;
    _CentralAdress.BedNumber = value.BedNumber;

    // already running with the same port : only the addresses were refreshed
    if (samePort && socket->state() == QAbstractSocket::BoundState)
        return;

    // The most common way to use QUdpSocket class is to bind to an address and port using bind().
    // The socket listens on all the addresses, so it keeps working when the interface address changes.
    socket->close();
    running = true;
    checkConnect = false;
    linkConfirmed = false;
    lastIdentMs = 0;
    listedSinceMs = 0;
    notListedSinceMs = 0;

    bindSocket();
    watchdog->start();
}

void UDP::kill()
{
    watchdog->stop();
    running = false;
    socket->close ();
    checkConnect=false;
    linkConfirmed = false;
    forceIdent = false;
    identHoldUntilMs = 0;
    qDebug() << "UDP Server stop!";
}

void UDP::setTcpConnected(bool connected)
{
    if (tcpConnected == connected)
        return;
    tcpConnected = connected;
    linkConfirmed = false;
    listedSinceMs = 0;
    notListedSinceMs = 0;
    if (!connected)
        linkLost();
}

void UDP::linkLost()
{
    // identify again on the next status packet of the Central
    checkConnect = false;
    lastIdentMs = 0;
    linkConfirmed = false;
    listedSinceMs = 0;
    notListedSinceMs = 0;
}

void UDP::setBedNumber(int bed)
{
    _CentralAdress.BedNumber = bed;
}

void UDP::forceIdentify()
{
    if (!running)
        return;
    forceIdent = true;
}

void UDP::holdIdentify(int timeoutMs)
{
    identHoldUntilMs = QDateTime::currentMSecsSinceEpoch() + timeoutMs;
    centralLog("UDP identification on hold while the address changes");
}

void UDP::releaseIdentify()
{
    identHoldUntilMs = 0;
}

void UDP::onWatchdog()
{
    // the socket can be lost (interface restarted by netplan,...) : bind it again
    if (running && socket->state() != QAbstractSocket::BoundState) {
        centralLog("UDP socket not bound, binding again");
        bindSocket();
    }

    if (running && ++statTick >= 5) {   // every 10 s
        statTick = 0;
        const QHostAddress local = localAddress();
        centralLog(QString("UDP status packets=%1 tcpConnected=%2 listed=%3 beds=%4 myIp=%5 bed=%6 bound=%7")
                   .arg(statusCount).arg(int(tcpConnected)).arg(int(lastListed)).arg(QString(lastBeds.toHex(' ')))
                   .arg(local.toString()).arg(_CentralAdress.BedNumber)
                   .arg(int(socket->state() == QAbstractSocket::BoundState)));
        statusCount = 0;
    }
}

void UDP::readyRead()
{
    while (socket->hasPendingDatagrams()) {
        QByteArray buffer;
        buffer.resize(int(socket->pendingDatagramSize()));

        QHostAddress sender;
        quint16 senderPort = 0;

        const qint64 size = socket->readDatagram(buffer.data(), buffer.size(),
                                                 &sender, &senderPort);
        if (size < 0)
            continue;
        buffer.truncate(int(size));

        // ignore what this bedside sent itself
        if (QNetworkInterface::allAddresses().contains(sender))
            continue;

        handleDatagram(buffer);
    }
}

// Status of the connected bedsides sent by the Central once per second :
// 4D BB 29 4D | Len | Bed1(IP.B4) ... Bedn(IP.B4) | FF
void UDP::handleDatagram(const QByteArray &datagram)
{
    static const QByteArray header = QByteArray::fromHex("4DBB294D");

    const int start = datagram.indexOf(header);
    if (start < 0 || !running)
        return;

    QByteArray beds;
    int pos = start + header.size();
    if (pos < datagram.size()) {
        const int len = quint8(datagram.at(pos));
        beds = datagram.mid(pos + 1);
        const int end = beds.indexOf(char(0xFF));   // 255 is never a host address
        if (end >= 0)
            beds.truncate(end);
        if (len > 0 && len < beds.size())
            beds.truncate(len);
    }

    const QHostAddress local = localAddress();
    const bool myAddressValid = local.protocol() == QAbstractSocket::IPv4Protocol;
    const quint8 myOctet = quint8(local.toIPv4Address() & 0xFF);
    const bool listed = myAddressValid && beds.contains(char(myOctet));

    const qint64 now = QDateTime::currentMSecsSinceEpoch();

    ++statusCount;
    lastBeds = beds;
    lastListed = listed;

    if (!tcpConnected) {
        linkConfirmed = false;
        notListedSinceMs = 0;

        // the address is being changed : identify only when it is final
        if (now < identHoldUntilMs)
            return;

        // the bed number / address changed : the Central has to learn the new ones now
        if (forceIdent) {
            forceIdent = false;
            listedSinceMs = 0;
            connectCentral();
            return;
        }

        if (!listed) {
            // the Central does not know this bedside : introduce it
            listedSinceMs = 0;
            if (now - lastIdentMs >= IDENT_MIN_INTERVAL_MS)
                connectCentral();
        } else {
            // Listed but not connected. Normally this means another bedside uses the same address, but it is also
            // what is seen when the Central still holds a dead connection after a network problem.
            if (listedSinceMs == 0)
                listedSinceMs = now;
            else if (now - listedSinceMs >= LISTED_WITHOUT_LINK_MS && now - lastIdentMs >= IDENT_RETRY_WHEN_LISTED_MS)
                connectCentral();
        }
    } else {
        listedSinceMs = 0;
        if (listed) {
            linkConfirmed = true;
            notListedSinceMs = 0;
        } else if (linkConfirmed) {
            // Only judged after the list was seen to contain this bedside during the link, so a Central
            // that does not report the list this way never gets its connection closed.
            if (notListedSinceMs == 0) {
                notListedSinceMs = now;
            } else if (now - notListedSinceMs >= NOT_LISTED_WITH_LINK_MS) {
                centralLog("UDP Central does not list this bedside any more, link is dead");
                qDebug() << "Central does not list this bedside any more, link is dead";
                notListedSinceMs = 0;
                linkConfirmed = false;
                Q_EMIT centralLinkStale();
            }
        }
    }
}

// the address of this bedside that is really configured on an interface
QHostAddress UDP::localAddress() const
{
    const QHostAddress configured(_CentralAdress.MyIp);
    const QList<QHostAddress> all = QNetworkInterface::allAddresses();
    if (configured.protocol() == QAbstractSocket::IPv4Protocol && all.contains(configured))
        return configured;

    // not configured (yet) : use the address in the network of the Central
    const QHostAddress central(_CentralAdress.IpCentral);
    if (central.protocol() == QAbstractSocket::IPv4Protocol) {
        const quint32 net = central.toIPv4Address() & 0xFFFFFF00;
        for (const QHostAddress &address : all) {
            if (address.protocol() == QAbstractSocket::IPv4Protocol &&
                    !address.isLoopback() &&
                    (address.toIPv4Address() & 0xFFFFFF00) == net)
                return address;
        }
    }
    return configured;
}

QByteArray UDP::localMac(const QHostAddress &local) const
{
    QString text = _CentralAdress.MAC;

    for (const QNetworkInterface &iface : QNetworkInterface::allInterfaces()) {
        for (const QNetworkAddressEntry &entry : iface.addressEntries()) {
            if (entry.ip() == local) {
                text = iface.hardwareAddress();
                break;
            }
        }
    }

    QByteArray mac = QByteArray::fromHex(text.remove(':').remove('-').toLatin1());
    if (mac.size() != 6)
        mac = QByteArray(6, char(0));
    return mac;
}

void UDP::connectCentral()
{
    checkConnect = true;
    lastIdentMs = QDateTime::currentMSecsSinceEpoch();

    const QHostAddress local = localAddress();
    const quint32 ip = local.protocol() == QAbstractSocket::IPv4Protocol ? local.toIPv4Address() : 0;

    int bed = _CentralAdress.BedNumber;
    if (bed < 0)
        bed = 0;
    const QByteArray bedName = QByteArray("BED") + QByteArray::number(bed).rightJustified(2, '0');

    QByteArray datagram;

    //Header
    datagram.append((char)0x4D);
    datagram.append((char)0xBB);
    datagram.append((char)0x29);
    datagram.append((char)0x4D);

    //IP
    datagram.append((char)0x01);//code
    datagram.append((char)0x04);//Len
    datagram.append(char((ip >> 24) & 0xFF));
    datagram.append(char((ip >> 16) & 0xFF));
    datagram.append(char((ip >> 8) & 0xFF));
    datagram.append(char(ip & 0xFF));

    //MAC
    datagram.append((char)0x02);//code
    datagram.append((char)0x06);//Len
    datagram.append(localMac(local));

    //BED Number ("BED" + number, 2 digits at least)
    datagram.append((char)0x03);//code
    datagram.append(char(bedName.size()));//Len
    datagram.append(bedName);

    datagram.append((char)0x04);//code
    datagram.append((char)0x01);//Len
    datagram.append((char)0x00);

    datagram.append((char)0xff);//End
    datagram.append((char)0x00);

    centralLog(QString("UDP sending identification to %1 as %2 ip %3").arg(_CentralAdress.IpCentral).arg(QString(bedName)).arg(local.toString()));
    qDebug() << "Sending identification to Central" << _CentralAdress.IpCentral << "as" << bedName
             << "ip" << local.toString();
    socket->writeDatagram(datagram, QHostAddress(_CentralAdress.IpCentral), quint16(_CentralAdress.portUDP));
}
