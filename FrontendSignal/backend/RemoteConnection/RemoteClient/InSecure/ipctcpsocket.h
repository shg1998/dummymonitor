#ifndef IPCTCPSOCKET_H
#define IPCTCPSOCKET_H

#include <QObject>
#include <QUrl>
#include <QRemoteObjectNode>


class IpcTcpSocket : public QObject
{
    Q_OBJECT
    public:
        explicit IpcTcpSocket(QObject *parent = nullptr);
        void init(QRemoteObjectNode &ClientNode, const QUrl &Url);

    signals:

    private:

};

#endif // IPCTCPSOCKET_H
