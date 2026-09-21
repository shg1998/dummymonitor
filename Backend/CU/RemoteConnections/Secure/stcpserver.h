#ifndef STCPSERVER_H
#define STCPSERVER_H

#include <QObject>
#include <QRemoteObjectHost>
#include <QTcpServer>
#include "sslserver.h"

class StcpServer : public QObject
{
    Q_OBJECT
    public:
        explicit StcpServer(QObject *parent = nullptr);
        void init(QRemoteObjectHost &Node, const QUrl &ExtUrl);

    signals:
        void sendDeviceData(QStringList clients);

    public slots:
        void newConnection(QSslSocket *);
        void socketError(QAbstractSocket::SocketError error);

        void handleDeviceData(QStringList clients);

    private:
        QRemoteObjectHost *ServerNode;
        SslServer Server;


};

#endif // STCPSERVER_H
