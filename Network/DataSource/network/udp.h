#ifndef UDP_H
#define UDP_H

#include <QObject>
#include <QUdpSocket>
#include <QtCore/QtCore>

#include "enumeration/enetwork.h"

using namespace EnumNETWORK;

class UDP: public QObject
{
    Q_OBJECT
public:
     explicit UDP(QObject *parent = 0);
     void HelloUDP();

signals:
    // the TCP link looks connected here but the Central does not list this bedside any more
    void centralLinkStale();

public slots:
    void run(CentralAdress value);

    void kill();
    void readyRead();

    // state of the TCP link to the Central (the identification is only sent while it is not connected)
    void setTcpConnected(bool connected);
    // the TCP link was lost : identify again on the next status packet of the Central
    void linkLost();
    void setBedNumber(int bed);
    // identify this bedside again on the next status packet of the Central, without waiting for the usual delays
    void forceIdentify();
    // The address of this bedside is being changed : no identification is sent until releaseIdentify() (or the timeout),
    // otherwise the Central would learn the old address, connect to it and lose the link again when the address changes.
    void holdIdentify(int timeoutMs);
    void releaseIdentify();

private slots:
    void connectCentral();
    void onWatchdog();

private:
    bool bindSocket();
    void handleDatagram(const QByteArray &datagram);
    QHostAddress localAddress() const;
    QByteArray localMac(const QHostAddress &local) const;

    QUdpSocket *socket;
    QQueue<uint8_t> Qdata;

    bool checkConnect = false;

    CentralAdress _CentralAdress;

    QTimer *watchdog = nullptr;
    bool running = false;
    bool tcpConnected = false;
    bool forceIdent = false;          // identify on the next status packet (bed number / address changed)
    bool linkConfirmed = false;       // the Central listed us at least once while the TCP link was up
    qint64 identHoldUntilMs = 0;      // no identification before this time (address change in progress)
    qint64 lastIdentMs = 0;
    qint64 listedSinceMs = 0;         // listed by the Central while not connected
    qint64 notListedSinceMs = 0;      // not listed by the Central while connected
    int statTick = 0;
    int statusCount = 0;
    QByteArray lastBeds;
    bool lastListed = false;

};

#endif // UDP_H
