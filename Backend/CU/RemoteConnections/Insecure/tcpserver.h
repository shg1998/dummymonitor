#ifndef TCPSERVER_H
#define TCPSERVER_H

#include <QObject>
#include <QRemoteObjectHost>
#include <QTcpServer>

class TcpServer : public QObject
{
    Q_OBJECT
    public:
        explicit TcpServer(QObject *parent = nullptr);
        void init(QRemoteObjectHost &Node, const QUrl &ExtUrl);

    public slots:
        void newConnection();

    private:
        QTcpServer Server;
        QRemoteObjectHost *ServerNode;

signals:

};

#endif // TCPSERVER_H
