#include "ipcsslsocket.h"
#include "qsslconfiguration.h"
#include "qtimer.h"
#include <QSslSocket>

#define SSL_CERT_ADDR QString(":/ssl/backend/RemoteConnection/RemoteClient/Secure/cert/")

IpcSslSocket::IpcSslSocket(QObject *parent) : QObject(parent)
{

}

void IpcSslSocket::init(QRemoteObjectNode &ClientNode, const QUrl &url)
{

    // Create the RemoteObjectSchemaHandler callback
    QRemoteObjectNode::RemoteObjectSchemaHandler setupTcp = [&ClientNode](QUrl url)
    {
        QSslSocket *socket = new QSslSocket(&ClientNode);

        socket->addCaCertificates(SSL_CERT_ADDR + "Server_ca.pem");
        socket->setPrivateKey(SSL_CERT_ADDR + "Clinet_Key.key");
        socket->setLocalCertificate(SSL_CERT_ADDR + "Client_Crt.pem");
        socket->setPeerVerifyMode(QSslSocket::VerifyNone);//VerifyPeer);

        QObject::connect(socket, &QSslSocket::connected, [socket, &ClientNode]()
        {
            qDebug() << "✅ Connected to server";

            QByteArray clientID = "BEDUI\n";
            socket->write(clientID);
            socket->flush();
            socket->waitForBytesWritten();

            qDebug() << "📡 Sent ServiceID:" << clientID.trimmed();


            ClientNode.addClientSideConnection(socket);
        });



        QObject::connect(socket, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::error),[socket](QAbstractSocket::SocketError error1)
        {
            qDebug()<<error1 ;
            foreach( QSslError error, socket->sslErrors())
            {
                if(error.error() != QSslError::NoError)
                {
                    qDebug() << error.errorString();
                }
            }
            socket->deleteLater(); // deleting the sender inside its own signal can crash
        });

        socket->connectToHostEncrypted(url.host(), url.port());
    };

    ClientNode.registerExternalSchema(QStringLiteral("exttcp"), setupTcp);
}
