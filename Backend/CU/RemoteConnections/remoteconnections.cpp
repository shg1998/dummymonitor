#include "remoteconnections.h"
#include <QUrl>

RemoteConnections::RemoteConnections(QString IP, int RegPort, int ExtPort, QObject *parent) : QObject(parent)
{
    setExtUrl(IP, ExtPort);
    setRegUrl(IP, RegPort);
    srcNode.setHostUrl(extUrl, QRemoteObjectHost::AllowExternalRegistration);
    srcNode.setRegistryUrl(registryUrl);
    registry.setRegistryUrl(registryUrl);

//    connect(&SecureServer, &StcpServer::sendDeviceData, this,
//            [](RepDeviceSetting clients) {
//                qDebug() << "📢 Updated Client List:" << clients.serviceIDs();
//            }, Qt::QueuedConnection);
    connect(&SecureServer, &StcpServer::sendDeviceData, this, &RemoteConnections::handleDeviceData, Qt::QueuedConnection);
}

bool RemoteConnections::setRemoteObj(QObject *object)
{
    if(nullptr != object)
    {
        return srcNode.enableRemoting(object);
    }
    else return false;
}

void RemoteConnections::initInSecure()
{
    InSecureServer.init(srcNode, extUrl);
}

void RemoteConnections::initSecure()
{
    SecureServer.init(srcNode, extUrl);
}

void RemoteConnections::handleDeviceData(QStringList value)
{
    emit sendDeviceData(value);
}

void RemoteConnections::setRegUrl(QString IP, int Port)
{
    registryUrl.setUrl(QString("tcp://%1:%2").arg(IP, QString::number(Port)));
}

void RemoteConnections::setExtUrl(QString IP, int Port)
{
    extUrl.setUrl(QString("exttcp://%1:%2").arg(IP, QString::number(Port)));
}

//void RemoteConnections::secureNewConnection(QSslSocket *Socket)
//{
//    srcNode.addHostSideConnection(Socket);
//    connect(Socket, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::error), this, &RemoteConnections::secureSocketError);
//}
//
//void RemoteConnections::secureSocketError(QAbstractSocket::SocketError error)
//{
//    qDebug() << "QSslSocket::error" << error;
//}
