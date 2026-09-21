#include "tcpserver.h"
#include <QTcpSocket>

TcpServer::TcpServer(QObject *parent) : QObject(parent)
{

}

void TcpServer::init(QRemoteObjectHost &Node, const QUrl &ExtUrl)
{
    ServerNode = &Node;
    Server.listen(QHostAddress(ExtUrl.host()), ExtUrl.port());
    connect(&Server, &QTcpServer::newConnection, this, &TcpServer::newConnection);
}

void TcpServer::newConnection()
{
    qDebug()<<"connect";
    ServerNode->addHostSideConnection(Server.nextPendingConnection());
}
