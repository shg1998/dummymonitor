#include "tcp.h"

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
}

TCP::~TCP()
{
    cleanup();
}

void TCP::cleanup()
{
    serverStop();

    foreach (QTcpSocket* socket, clientSockets) {
        if (socket) {
            socket->disconnectFromHost();
            if (socket->state() != QAbstractSocket::UnconnectedState) {
                socket->waitForDisconnected(1000);
            }
            socket->deleteLater();
        }
    }
    clientSockets.clear();

    worker->abort();
    if (thread->isRunning()) {
        thread->quit();
        thread->wait(2000);
    }
}

void TCP::cleanupSockets()
{
    for (int i = clientSockets.size() - 1; i >= 0; --i) {
        QTcpSocket* socket = clientSockets[i];
        if (socket->state() == QAbstractSocket::UnconnectedState) {
            socket->deleteLater();
            clientSockets.removeAt(i);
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
}

void TCP::getNetworkSetting(RepNetworkSetting value)
{
    if(value.timestamp() <= 0) return;

    isCentral = value.isCentral ();

    _CentralAdress.portTCP = value.portTCP();

    if(value.isCentral()){
        if(_CentralAdress.portTCP > 0) {
            if (server->isListening()) {
                serverStop();
                QThread::msleep(100);
            }
            serverRun(_CentralAdress.portTCP);
        }
    } else {
        if(value.ip ().trimmed ()!= "" || value.ipCentral ().trimmed () == ""){
            serverStop();
        }
    }
}

void TCP::serverStop()
{
    if (server->isListening()){
        server->close();
        qDebug() << "TCP Server stopped!";
    }

    // تمام اتصالات کلاینت را قطع کن
    foreach (QTcpSocket* socket, clientSockets) {
        if (socket && socket->state() != QAbstractSocket::UnconnectedState) {
            socket->disconnectFromHost();
        }
    }

    worker->abort();
}

void TCP::serverRun(int port)
{
    if (server->isListening()) {
        server->close();
    }

    if(!server->listen(QHostAddress::Any, port))
    {
        qDebug() << "TCP Server could not start:" << server->errorString();
        qDebug() << "Error details:" << server->serverError();

        // تلاش مجدد بعد از 2 ثانیه
        QTimer::singleShot(2000, this, [this, port]() {
            qDebug() << "Retrying to start server...";
            serverRun(port);
        });
    }
    else
    {
        qDebug() << "TCP Server started on port:" << port;
    }
}

void TCP::newConnection()
{
    while (server->hasPendingConnections())
    {
        QTcpSocket* newSocket = server->nextPendingConnection();

        if (!newSocket) {
            continue;
        }

        qDebug() << newSocket->socketDescriptor() << "Client connected from"
                 << newSocket->peerAddress().toString()
                 << ":" << newSocket->peerPort();

        // اتصال سیگنال‌ها
        connect(newSocket, SIGNAL(readyRead()), this, SLOT(readyRead()));
        connect(newSocket, SIGNAL(disconnected()), this, SLOT(disconnected()));
        connect(newSocket, SIGNAL(error(QAbstractSocket::SocketError)),
                this, SLOT(handleSocketError(QAbstractSocket::SocketError)));

        // اضافه کردن به لیست
        clientSockets.append(newSocket);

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

    QByteArray Data = socket->readAll();
    qDebug() << "Data in from" << socket->socketDescriptor() << ":" << Data;
}

void TCP::disconnected()
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) return;

    qDebug() << socket->socketDescriptor() << "Client disconnected";

    clientSockets.removeOne(socket);

    socket->deleteLater();

    if(isCentral){
        onDisconnectSocket();
    }
}

void TCP::TaskResult(QByteArray value)
{
    foreach (QTcpSocket* socket, clientSockets) {
        if (socket && socket->state() == QAbstractSocket::ConnectedState) {
            socket->write(value);
            socket->waitForBytesWritten(1000);
        }
    }
}
