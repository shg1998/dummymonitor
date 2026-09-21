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

public slots:
    void run(CentralAdress value);

    void kill();
    void readyRead();

private slots:
    void connectCentral();

private:
    QUdpSocket *socket;
    QQueue<uint8_t> Qdata;

    bool checkConnect;

     CentralAdress _CentralAdress;

};

#endif // UDP_H
