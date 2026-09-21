#ifndef IPCSSLSOCKET_H
#define IPCSSLSOCKET_H

#include <QObject>
#include <QUrl>
#include <QRemoteObjectNode>

class IpcSslSocket : public QObject
{
    Q_OBJECT
    public:
        explicit IpcSslSocket(QObject *parent = nullptr);
        void init(QRemoteObjectNode &ClientNode, const QUrl &url);

    signals:

};

#endif // IPCSSLSOCKET_H
