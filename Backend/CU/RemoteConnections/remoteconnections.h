#ifndef REMOTECONNECTIONS_H
#define REMOTECONNECTIONS_H

#include <QObject>
#include <QTcpServer>
#include <QRemoteObjectHost>
#include "tcpserver.h"
#include "stcpserver.h"

class RemoteConnections : public QObject
{
    Q_OBJECT
    public:
        explicit RemoteConnections(QString IP, int RegPort, int ExtPort, QObject *parent = nullptr);
        bool setRemoteObj(QObject *object);
        void initInSecure();
        void initSecure();

    signals:
        void sendDeviceData(QStringList clients);

    private slots:
        void handleDeviceData(QStringList clients);

    private:
        void setRegUrl(QString IP, int Port);
        void setExtUrl(QString IP, int Port);
        TcpServer InSecureServer;
        StcpServer SecureServer;
        QRemoteObjectRegistryHost registry;
        QRemoteObjectHost srcNode;
        /*const*/ QUrl registryUrl;// = QUrl(QStringLiteral("tcp://192.168.4.39:65212"));
        /*const*/ QUrl extUrl;// = QUrl(QStringLiteral("exttcp://192.168.4.39:65213")); //Use "exttcp" for the "external" interface

};

#endif // REMOTECONNECTIONS_H
