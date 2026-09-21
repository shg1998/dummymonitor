#ifndef REMOTECLIENT_H
#define REMOTECLIENT_H

#include <QObject>
#include "ipctcpsocket.h"
#include "ipcsslsocket.h"

template <class T>
class RemoteClients// : public QObject
{
    //Q_OBJECT
    public:
         RemoteClients();//QObject *parent = nullptr);
        void initInSecure(QString Ip, int Port);
        void initSecure(QString Ip, int Port);
        void setUrl(QString IP, int Port);
        QSharedPointer<T>& getNodePtr();

    signals:

    private:
        QSharedPointer<T> ptr;
        QRemoteObjectNode ClientNode;  //This time create the node connected to the registry
        IpcTcpSocket TcpSocket;
        IpcSslSocket SslSocket;
        QUrl Url;// = QUrl(QStringLiteral("tcp://192.168.4.80:65212"));

};

template <class T>
RemoteClients<T>::RemoteClients()//QObject *parent) : QObject(parent)/*, Url(QUrl(QStringLiteral("tcp://192.168.4.80:65212")))*/
{
    ptr.reset(ClientNode.acquire<T>());
}

template <class T>
void RemoteClients<T>::initInSecure(QString IP, int Port)
{
    Url.setUrl(QString("tcp://%1:%2").arg(IP, QString::number(Port)));
    ClientNode.setRegistryUrl(Url);
    TcpSocket.init(ClientNode, Url);
}

template <class T>
void RemoteClients<T>::initSecure(QString IP, int Port)
{
    Url.setUrl(QString("tcp://%1:%2").arg(IP, QString::number(Port)));
    ClientNode.setRegistryUrl(Url);
    SslSocket.init(ClientNode, Url);
}

template <class T>
void RemoteClients<T>::setUrl(QString IP, int Port)
{
    Url.setUrl(QString("tcp://%1:%2").arg(IP, QString::number(Port)));
    ClientNode.setRegistryUrl(Url);
}

template <class T>
QSharedPointer<T> &RemoteClients<T>::getNodePtr()
{
    return ptr;
}


#endif // REMOTECLIENT_H
