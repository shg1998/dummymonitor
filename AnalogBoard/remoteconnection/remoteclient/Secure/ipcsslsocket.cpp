#include "ipcsslsocket.h"
#include "qtimer.h"
#include <QSslSocket>

IpcSslSocket::IpcSslSocket(QObject *parent) : QObject(parent)
{

}

void IpcSslSocket::init(QRemoteObjectNode &ClientNode, const QUrl &url)
{

    //    QTimer* checkConnectionTimer = new QTimer(this);
    //        connect(checkConnectionTimer, &QTimer::timeout, [this, &ClientNode]() {
    //            if (!ClientNode.registry()) {
    //                qDebug() << "❌ Remote Object Disconnected!";
    //            } else {
    //                qDebug() << "✅ Remote Object Connected!";
    //            }
    //        });
    //        checkConnectionTimer->start(3000);
    // Create the RemoteObjectSchemaHandler callback
    QRemoteObjectNode::RemoteObjectSchemaHandler setupTcp = [&ClientNode](QUrl url)
    {
        QSslSocket *socket = new QSslSocket(&ClientNode);
        socket->addCaCertificates(":/cert/remoteconnection/remoteclient/Secure/cert/Server_ca.pem");
        socket->setPrivateKey(":/cert/remoteconnection/remoteclient/Secure/cert/Clinet_Key.key");
        socket->setLocalCertificate(":/cert/remoteconnection/remoteclient/Secure/cert/Client_Crt.pem");
        socket->setPeerVerifyMode(QSslSocket::VerifyNone);//VerifyPeer);

        QObject::connect(socket, &QSslSocket::connected, [socket, &ClientNode]()
        {
            qDebug() << "✅ Connected to server";

            QByteArray clientID = "BEDAB\n";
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
            delete socket;
        });

        socket->connectToHostEncrypted(url.host(), url.port());
    };

    ClientNode.registerExternalSchema(QStringLiteral("exttcp"), setupTcp);
}
