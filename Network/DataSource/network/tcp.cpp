#include "tcp.h"
#include "centrallog.h"
#include <QDate>
#include <QDateTime>
#include <QFile>
#include <QProcess>

#ifdef Q_OS_LINUX
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#ifndef TCP_USER_TIMEOUT
#define TCP_USER_TIMEOUT 18
#endif
#endif

namespace {
// a packet is ~2 KB per second. If the Central stops reading (cable pulled, hung PC,...) the
// backlog is limited so the data never gets old and the memory never grows.
const qint64 MAX_PENDING_WRITE_BYTES = 64 * 1024;
// the socket did not accept any byte for this long : the link is dead
const qint64 WRITE_STALL_MS = 10000;
const int    WATCHDOG_MS = 2000;
const int    MAX_RX_BUFFER = 64 * 1024;
}

TCP::TCP(QObject *parent) :
    QThread(parent)
{
    server = new QTcpServer(this);

    connect(server, SIGNAL(newConnection()), this, SLOT(newConnection()));
    connect(server, SIGNAL(acceptError(QAbstractSocket::SocketError)),
            this, SLOT(handleSocketError(QAbstractSocket::SocketError)));

    thread = new QThread();
    worker = new SMN();

    worker->moveToThread(thread);

    connect(worker, SIGNAL(valueChanged(QByteArray)), this, SLOT(TaskResult(QByteArray)));
    connect(worker, SIGNAL(workRequested()), thread, SLOT(start()));
    connect(thread, SIGNAL(started()), worker, SLOT(doWork()));
    connect(worker, SIGNAL(finished()), thread, SLOT(quit()), Qt::DirectConnection);

    _CentralAdress.portTCP = 0;
    _CentralAdress.BedNumber = 0;

    watchdog = new QTimer(this);
    watchdog->setInterval(WATCHDOG_MS);
    connect(watchdog, SIGNAL(timeout()), this, SLOT(onWatchdog()));
    watchdog->start();
}

TCP::~TCP()
{
    cleanup();
}

void TCP::cleanup()
{
    watchdog->stop();
    isCentral = false;
    serverStop();

    foreach (QTcpSocket* socket, clientSockets) {
        if (socket) {
            socket->disconnect(this);
            socket->disconnectFromHost();
            if (socket->state() != QAbstractSocket::UnconnectedState) {
                socket->waitForDisconnected(1000);
            }
            socket->deleteLater();
        }
    }
    clientSockets.clear();
    rxBuffers.clear();
    lastWriteProgress.clear();
    acceptedAt.clear();

    worker->abort();
    if (thread->isRunning()) {
        thread->quit();
        thread->wait(2000);
    }
}

void TCP::cleanupSockets()
{
    const QList<QTcpSocket*> sockets = clientSockets;
    for (QTcpSocket *socket : sockets) {
        if (socket->state() == QAbstractSocket::UnconnectedState) {
            removeSocket(socket);
        }
    }
}

void TCP::handleSocketError(QAbstractSocket::SocketError socketError)
{
    qDebug() << "Socket Error:" << socketError << server->errorString();

    if (socketError == QAbstractSocket::NetworkError ||
            socketError == QAbstractSocket::ConnectionRefusedError) {
        qDebug() << "Network error detected, cleaning up...";
        cleanupSockets();
    }
}

void TCP::getPatientSetting(RepPatientSetting value)
{
    _CentralAdress.BedNumber = value.bedNo ();

    if(!(_CentralAdress.BedNumber > 0))
        _CentralAdress.BedNumber = 1;

    // patient info for the Central (codes 200-215)
    CentralObject_Patient patient;
    patient.valid = true;
    patient.bedNo = _CentralAdress.BedNumber;
    patient.name = (value.firstName().trimmed() + " " + value.lastName().trimmed()).trimmed();
    patient.id = value.patientNo();
    switch (value.gender()) {
    case 0: patient.gender = 1; break;   // male
    case 1: patient.gender = 2; break;   // female
    default: patient.gender = 0; break;  // unknown
    }
    // protocol system mode : 0 adult, 1 neonate, 2 pediatric
    switch (value.category()) {
    case 1:  patient.mode = 2; break;   // pediatric
    case 2:  patient.mode = 1; break;   // neonate
    default: patient.mode = 0; break;   // adult
    }
    patient.weight = value.weight();
    patient.height = qRound(value.height());

    const QString dob = value.dOB().trimmed();
    if (!dob.isEmpty()) {
        const QStringList formats = { "yyyy-MM-dd", "yyyy/MM/dd", "yyyy-M-d", "yyyy/M/d",
                                      "dd/MM/yyyy", "dd-MM-yyyy", "MM/dd/yyyy", "yyyyMMdd" };
        for (const QString &format : formats) {
            const QDate date = QDate::fromString(dob.left(10), format);
            if (date.isValid()) {
                patient.birthYear = date.year();
                patient.birthMonth = date.month();
                patient.birthDay = date.day();
                break;
            }
        }
    }
    worker->getSMN_PATIENT(patient);
}

void TCP::getNetworkSetting(RepNetworkSetting value)
{
    if(value.timestamp() <= 0) return;

    if (value.portTCP() > 0) {
        const bool portChanged = _CentralAdress.portTCP > 0 && _CentralAdress.portTCP != value.portTCP();
        _CentralAdress.portTCP = value.portTCP();
        if (portChanged && isCentral) {
            // The TCP port follows the bed number (pSMN : port = 50 + bed). The Central connects to the port that
            // belongs to the bed it was told about, so the server has to listen on the new port and the link of the
            // old bed is closed (the Central connects again after the new identification).
            centralLog(QString("TCP port changed to %1, listening again").arg(_CentralAdress.portTCP));
            dropConnections();
            serverRun(_CentralAdress.portTCP);
            return;
        }
    }

    // Turning the Central off is requested with an empty Central address. Messages that only change the
    // interface (isCentral=false, address present) must not break an already established connection.
    const bool turnOff = !value.isCentral() && value.ipCentral().trimmed().isEmpty();

    if(value.isCentral()){
        isCentral = true;
        if(_CentralAdress.portTCP > 0)
            serverRun(_CentralAdress.portTCP);   // does nothing when it is already listening on this port
    } else if (turnOff) {
        isCentral = false;
        serverStop();
    }
}

void TCP::serverStop()
{
    serverWanted = false;

    if (server->isListening()){
        server->close();
        qDebug() << "TCP Server stopped!";
    }

    // تمام اتصالات کلاینت را قطع کن
    const QList<QTcpSocket*> sockets = clientSockets;
    for (QTcpSocket *socket : sockets) {
        if (socket)
            dropSocket(socket);
    }

    worker->abort();
}

void TCP::serverRun(int port)
{
    serverWanted = true;
    serverPort = port;

    if (server->isListening()) {
        if (server->serverPort() == port)
            return;
        server->close();
    }

    if(!server->listen(QHostAddress::Any, port))
    {
        qDebug() << "TCP Server could not start:" << server->errorString();
        qDebug() << "Error details:" << server->serverError();

        // تلاش مجدد بعد از 2 ثانیه (only while the server is still wanted)
        QTimer::singleShot(2000, this, [this]() {
            if (serverWanted && !server->isListening()) {
                qDebug() << "Retrying to start server...";
                serverRun(serverPort);
            }
        });
    }
    else
    {
        qDebug() << "TCP Server started on port:" << port;
    }
}

void TCP::configureSocket(QTcpSocket *socket)
{
    // small realtime packets : no Nagle delay
    socket->setSocketOption(QAbstractSocket::LowDelayOption, 1);
    // a Central that disappears without closing the connection (power loss, cable, switch) is detected
    socket->setSocketOption(QAbstractSocket::KeepAliveOption, 1);

#ifdef Q_OS_LINUX
    const int fd = int(socket->socketDescriptor());
    if (fd >= 0) {
        int idle = 10;        // seconds without traffic before the first probe
        int interval = 5;     // seconds between probes
        int count = 3;        // probes before the connection is declared dead
        unsigned int userTimeout = 20000;   // ms the sent data may stay unacknowledged
        setsockopt(fd, IPPROTO_TCP, TCP_KEEPIDLE, &idle, sizeof(idle));
        setsockopt(fd, IPPROTO_TCP, TCP_KEEPINTVL, &interval, sizeof(interval));
        setsockopt(fd, IPPROTO_TCP, TCP_KEEPCNT, &count, sizeof(count));
        setsockopt(fd, IPPROTO_TCP, TCP_USER_TIMEOUT, &userTimeout, sizeof(userTimeout));
    }
#endif
}

void TCP::newConnection()
{
    while (server->hasPendingConnections())
    {
        QTcpSocket* newSocket = server->nextPendingConnection();

        if (!newSocket) {
            continue;
        }

        centralLog(QString("TCP connected from %1:%2").arg(newSocket->peerAddress().toString()).arg(newSocket->peerPort()));
        qDebug() << newSocket->socketDescriptor() << "Client connected from"
                 << newSocket->peerAddress().toString()
                 << ":" << newSocket->peerPort();

        configureSocket(newSocket);

        // اتصال سیگنال‌ها
        connect(newSocket, SIGNAL(readyRead()), this, SLOT(readyRead()));
        connect(newSocket, SIGNAL(disconnected()), this, SLOT(disconnected()));
        connect(newSocket, SIGNAL(bytesWritten(qint64)), this, SLOT(onBytesWritten()));
        connect(newSocket, SIGNAL(error(QAbstractSocket::SocketError)),
                this, SLOT(handleSocketError(QAbstractSocket::SocketError)));

        // اضافه کردن به لیست
        clientSockets.append(newSocket);
        lastWriteProgress.insert(newSocket, QDateTime::currentMSecsSinceEpoch());
        acceptedAt.insert(newSocket, QDateTime::currentMSecsSinceEpoch());
        updateCentralConnection();

        // راه‌اندازی worker
        worker->abort();
        if (thread->isRunning()) {
            thread->wait();
        }
        worker->requestWork();
    }
}

void TCP::readyRead()
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) return;

    QByteArray &buffer = rxBuffers[socket];
    const QByteArray received = socket->readAll();
    rxBytes += received.size();
    buffer.append(received);
    if (buffer.size() > MAX_RX_BUFFER)
        buffer.clear();

    parseCentralData(socket);
}

// Packets from the Central : Header(55 AA 00 99) { code(2) len(2) data(len) }... FF FF
void TCP::parseCentralData(QTcpSocket *socket)
{
    static const QByteArray header = QByteArray::fromHex("55AA0099");
    QByteArray &buffer = rxBuffers[socket];

    for (;;) {
        const int start = buffer.indexOf(header);
        if (start < 0) {
            // keep a possible start of a header that was split between two reads
            if (buffer.size() > 3)
                buffer.remove(0, buffer.size() - 3);
            return;
        }
        if (start > 0)
            buffer.remove(0, start);

        QList<QPair<int, QByteArray>> items;
        int pos = header.size();
        bool complete = false;
        bool broken = false;

        for (;;) {
            if (buffer.size() - pos < 2)
                break;
            const int c0 = quint8(buffer.at(pos));
            const int c1 = quint8(buffer.at(pos + 1));
            if (c0 == 0xFF && c1 == 0xFF) {
                pos += 2;
                complete = true;
                break;
            }
            if (buffer.size() - pos < 4)
                break;
            const int code = (c0 << 8) | c1;
            const int len = (quint8(buffer.at(pos + 2)) << 8) | quint8(buffer.at(pos + 3));
            if (len > 8192) {
                broken = true;
                break;
            }
            if (buffer.size() - pos - 4 < len)
                break;
            items.append(qMakePair(code, buffer.mid(pos + 4, len)));
            pos += 4 + len;
        }

        if (broken) {
            buffer.remove(0, header.size());   // bad packet : look for the next header
            continue;
        }
        if (!complete)
            return;                            // wait for the rest of the packet

        buffer.remove(0, pos);
        for (const auto &item : items)
            handleCentralCode(item.first, item.second);
    }
}

void TCP::handleCentralCode(int code, const QByteArray &data)
{
    switch (code) {
    case SMN_GENERAL_CHANGE_REQUEST:
    case SMN_GENERAL_END_CODE:
    case SMN_GENERAL_CHANNEL_NUMBER:
    case SMN_GENERAL_NUMBER_SUBSYSTEM:
    case SMN_GENERAL_LENGTH_TCP:
    case SMN_GENERAL_COUNTER_TCP:
    case SMN_GENERAL_RECEIVING:             // 112 : acknowledge of our packet
        break;
    case SMN_GENERAL_SENDING_DATA_ONE_TIME: // 104 : list of requested codes
        for (int i = 0; i + 1 < data.size(); i += 2) {
            const int requested = (quint8(data.at(i)) << 8) | quint8(data.at(i + 1));
            if (requested >= SMN_SETTING_PATIENT_NAME && requested <= SMN_SETTING_BIRTHDAY) {
                worker->resendPatient();     // settings are answered with the patient info
                break;
            }
        }
        break;
    case SMN_NIBP_COMMAND:                  // 1801 : 1 start, 2 stop (appendix 16)
        if (data.size() >= 1) {
            const int command = quint8(data.at(0));
            if (command == 1 || command == 2) {
                centralLog(QString("Central NIBP command %1").arg(command));
                Q_EMIT remoteCommand(1, command);
            } else {
                // 3..21 only change the NIBP mode / interval, they are not executed
                qDebug() << "Central NIBP mode command" << command << "not handled";
            }
        }
        break;
    case SMN_SETTING_DATE:                  // 210 : year(2) month day
        if (data.size() >= 4) {
            const int year = (quint8(data.at(0)) << 8) | quint8(data.at(1));
            pendingDate = QDate(year, quint8(data.at(2)), quint8(data.at(3)));
            applyCentralTime();
        }
        break;
    case SMN_SETTING_TIME:                  // 211 : hour minute second
        if (data.size() >= 3) {
            pendingTime = QTime(quint8(data.at(0)), quint8(data.at(1)), quint8(data.at(2)));
            applyCentralTime();
        }
        break;
    default:
        qDebug() << "Central code" << code << "len" << data.size() << "not handled";
        break;
    }
}

// The Central sends date and time as the time master of the network. The clock of this device is only set when the
// service is switched on with the file /home/Monitor/central_time_sync (the device may have its own NTP), and only
// when the difference is bigger than 3 seconds.
void TCP::applyCentralTime()
{
    if (!pendingDate.isValid() || !pendingTime.isValid())
        return;

    const QDateTime central(pendingDate, pendingTime);
    pendingDate = QDate();
    pendingTime = QTime();

    if (!QFile::exists("/home/Monitor/central_time_sync"))
        return;

    const qint64 diff = qAbs(QDateTime::currentDateTime().secsTo(central));
    if (diff <= 3)
        return;

    centralLog(QString("Setting the clock from the Central : %1 (difference %2 s)")
               .arg(central.toString("yyyy-MM-dd hh:mm:ss")).arg(diff));
    QProcess::startDetached("sudo", QStringList() << "date" << "-s" << central.toString("yyyy-MM-dd hh:mm:ss"));
    QProcess::startDetached("sudo", QStringList() << "hwclock" << "--systohc");
}

void TCP::disconnected()
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) return;

    centralLog(QString("TCP disconnected by peer %1 (%2)").arg(socket->peerAddress().toString()).arg(socket->errorString()));
    qDebug() << socket->socketDescriptor() << "Client disconnected";

    removeSocket(socket);
}

// forget a socket that is already closed (or about to be) and update the state
void TCP::removeSocket(QTcpSocket *socket)
{
    clientSockets.removeOne(socket);
    rxBuffers.remove(socket);
    lastWriteProgress.remove(socket);
    acceptedAt.remove(socket);

    socket->deleteLater();

    updateCentralConnection();

    // nobody to send to : stop producing packets until the next connection
    if (clientSockets.isEmpty())
        worker->abort();

    if(isCentral){
        Q_EMIT onDisconnectSocket();
    }
}

// close a socket that is still open, now
void TCP::dropSocket(QTcpSocket *socket)
{
    centralLog(QString("TCP dropping connection %1 (pending=%2 bytes)").arg(socket->peerAddress().toString()).arg(socket->bytesToWrite()));
    qDebug() << "Dropping Central connection" << socket->peerAddress().toString();
    socket->disconnect(this);     // no further signals : removeSocket does everything
    socket->abort();
    removeSocket(socket);
}

void TCP::dropConnections()
{
    const QList<QTcpSocket*> sockets = clientSockets;
    for (QTcpSocket *socket : sockets) {
        if (socket)
            dropSocket(socket);
    }
}

void TCP::dropConnectionsBefore(qint64 ms)
{
    const QList<QTcpSocket*> sockets = clientSockets;
    for (QTcpSocket *socket : sockets) {
        if (socket && acceptedAt.value(socket, 0) < ms)
            dropSocket(socket);
    }
}

void TCP::onBytesWritten()
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    if (socket)
        lastWriteProgress.insert(socket, QDateTime::currentMSecsSinceEpoch());
}

void TCP::onWatchdog()
{
    const qint64 now = QDateTime::currentMSecsSinceEpoch();

    if (++statTick >= 5 && !clientSockets.isEmpty()) {   // every 10 s while connected
        statTick = 0;
        for (QTcpSocket *socket : qAsConst(clientSockets))
            centralLog(QString("TCP %1: sent=%2 skipped=%3 rxBytes=%4 pending=%5 bytes state=%6 writeGap_ms(min/max)=%7/%8")
                       .arg(socket->peerAddress().toString()).arg(sentPackets).arg(skippedPackets)
                       .arg(rxBytes).arg(socket->bytesToWrite()).arg(int(socket->state()))
                       .arg(minWriteGap == 1000000 ? 0 : minWriteGap).arg(maxWriteGap));
        sentPackets = skippedPackets = rxBytes = 0;
        minWriteGap = 1000000; maxWriteGap = 0;
    }

    const QList<QTcpSocket*> sockets = clientSockets;
    for (QTcpSocket *socket : sockets) {
        if (!socket)
            continue;
        if (socket->state() != QAbstractSocket::ConnectedState) {
            removeSocket(socket);
        } else if (socket->bytesToWrite() == 0) {
            lastWriteProgress.insert(socket, now);
        } else if (now - lastWriteProgress.value(socket, now) > WRITE_STALL_MS) {
            centralLog("TCP central does not read the data any more");
            qWarning() << "Central does not read the data any more, closing the connection";
            dropSocket(socket);
        }
    }

    // the server must be listening whenever the Central is enabled
    if (serverWanted && serverPort > 0 && !server->isListening())
        serverRun(serverPort);
}

void TCP::updateCentralConnection()
{
    bool connected = false;
    for (QTcpSocket *socket : qAsConst(clientSockets)) {
        if (socket && socket->state() == QAbstractSocket::ConnectedState) {
            connected = true;
            break;
        }
    }

    if (connected == centralConnected)
        return;

    centralConnected = connected;
    qDebug() << "Central connection:" << (connected ? "connected" : "disconnected");
    Q_EMIT centralConnectionChanged(connected);
}

void TCP::setStandby(bool value)
{
    if (standby == value)
        return;
    standby = value;
    // connection to Central is kept (UDP discovery too), only patient data / alarms are not sent
    qDebug() << (standby ? "Standby - sending to Central stopped" : "Resume monitor - sending to Central restarted");
}

void TCP::TaskResult(QByteArray value)
{
    if (standby)
        return;

    // time between two packets leaving this program : shows how late the main thread serves the sending
    const qint64 nowMs = QDateTime::currentMSecsSinceEpoch();
    if (lastWriteAt > 0) {
        minWriteGap = qMin(minWriteGap, nowMs - lastWriteAt);
        maxWriteGap = qMax(maxWriteGap, nowMs - lastWriteAt);
    }
    lastWriteAt = nowMs;

    foreach (QTcpSocket* socket, clientSockets) {
        if (socket && socket->state() == QAbstractSocket::ConnectedState) {
            // never queue behind a slow reader : old data is useless on a realtime display
            if (socket->bytesToWrite() > MAX_PENDING_WRITE_BYTES) {
                ++skippedPackets;
                continue;
            }
            socket->write(value);   // no blocking wait
            socket->flush();        // send now, do not wait for the next turn of the event loop
            ++sentPackets;
        }
    }
}
