#include "stcpserver.h"

StcpServer::StcpServer(QObject *parent) : QObject(parent)
{

    connect(&Server, &SslServer::sendDeviceData, this, &StcpServer::handleDeviceData, Qt::QueuedConnection);
}
void StcpServer::handleDeviceData(QStringList value)
{
    emit sendDeviceData(value);
}
void StcpServer::init(QRemoteObjectHost &Node, const QUrl &ExtUrl)
{
    ServerNode = &Node;
    Server.listen(QHostAddress(ExtUrl.host()), ExtUrl.port());
    connect(&Server, &SslServer::encryptedSocketReady, this, &StcpServer::newConnection);
}

void StcpServer::newConnection(QSslSocket *Socket)
{
    ServerNode->addHostSideConnection(Socket);
    connect(Socket, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::error), this, &StcpServer::socketError);
}

void StcpServer::socketError(QAbstractSocket::SocketError error)
{
    qDebug() << "QSslSocket::error" << error;
}
