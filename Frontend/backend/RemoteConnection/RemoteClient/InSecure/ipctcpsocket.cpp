#include "ipctcpsocket.h"
#include <QTcpServer>
#include <QTcpSocket>
#include <QString>

IpcTcpSocket::IpcTcpSocket(QObject *parent) : QObject(parent)
{

}

void IpcTcpSocket::init(QRemoteObjectNode &ClientNode, const QUrl &Url)
{
    // Create the RemoteObjectSchemaHandler callback
    QRemoteObjectNode::RemoteObjectSchemaHandler setupTcp = [&ClientNode](QUrl url)
    {
        QTcpSocket *socket = new QTcpSocket(&ClientNode);
        QObject::connect(socket, &QTcpSocket::connected, [&ClientNode,socket]()
        {
            qDebug() << "✅ Connected to server";

            QByteArray clientID = "BEDUI\n";
            socket->write(clientID);
            socket->flush();
            socket->waitForBytesWritten();

            qDebug() << "📡 Sent ServiceID:" << clientID.trimmed();

            ClientNode.addClientSideConnection(socket);
        });

        QObject::connect(socket, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::error), [socket](QAbstractSocket::SocketError error)
        {
            socket->deleteLater(); // deleting the sender inside its own signal can crash
        });

        socket->connectToHost(url.host(), url.port());
    };

    ClientNode.registerExternalSchema(QStringLiteral("exttcp"), setupTcp);
}

