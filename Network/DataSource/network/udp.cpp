#include "udp.h"
#include <QHostAddress>

#include <QTextStream>
#include <QString>

UDP::UDP(QObject *parent) :
    QObject(parent)
{
    socket = new QUdpSocket(this);

    connect(socket, SIGNAL(readyRead()), this, SLOT(readyRead()));

}

void UDP::run(CentralAdress value)
{
     _CentralAdress.IpCentral = value.IpCentral;
     _CentralAdress.MyIp = value.MyIp;
     _CentralAdress.MAC = value.MAC;
     _CentralAdress.portUDP = value.portUDP;
     _CentralAdress.portTCP = value.portTCP;

    // create a QUDP socket


    // The most common way to use QUdpSocket class is
    // to bind to an address and port using bind()
    // bool QAbstractSocket::bind(const QHostAddress & address,
    //     quint16 port = 0, BindMode mode = DefaultForPlatform)
    socket->bind(_CentralAdress.portUDP);
    //  socket->connectToHost("192.168.4.200",40);


    checkConnect=false;


}



void UDP::kill()
{
 //   if(socket->isOpen ())
    {
        socket->close ();
        checkConnect=false;
        qDebug() << "UDP Server stop!";
    }
}
void UDP::readyRead()
{

    // when data comes in
    QByteArray buffer;
    buffer.resize(socket->pendingDatagramSize());

    QHostAddress sender;
    quint16 senderPort;

    // qint64 QUdpSocket::readDatagram(char * data, qint64 maxSize,
    //                 QHostAddress * address = 0, quint16 * port = 0)
    // Receives a datagram no larger than maxSize bytes and stores it in data.
    // The sender's host address and port is stored in *address and *port
    // (unless the pointers are 0).

    socket->readDatagram(buffer.data(), buffer.size(),
                         &sender, &senderPort);

    // qDebug() << "Message from: " << sender.toString();
    // qDebug() << "Message port: " << senderPort;
    //  qDebug() << "Message: " << buffer;


    for (uint i=0;i<buffer.length();++i)
    {
        Qdata.enqueue(buffer[i]);
    }



    //for finding header------------------------------------
    for (int i=0;i<1000;++i)
    {
        if(Qdata.dequeue() == 0x4D)
        {
            if(Qdata.dequeue() == 0xBB)
            {
                if(Qdata.dequeue() == 0x29)
                {
                    if(Qdata.dequeue() == 0x4D)
                    {
                        break;
                    }
                }
            }
        }
    }

    uint8_t NumberData= Qdata.dequeue();
    uint8_t Ip= Qdata.dequeue();
    uint8_t Bed= Qdata.dequeue();
    //  qDebug() << "NumberData: " << NumberData;
//       qDebug() << "Ip: " << Ip;
//       qDebug() << "Bed: " << Bed;

    if(!checkConnect)
        connectCentral();



}

void UDP::connectCentral()
{
   QString hexIpAddress =  QString::number(QHostAddress(_CentralAdress.MyIp).toIPv4Address(), 16);
   QString hexMACAddress = QString::number(QHostAddress(_CentralAdress.MAC).toIPv4Address(), 16);
   QString hexBedNumber = QString::number(_CentralAdress.BedNumber).toLatin1().toHex();


   if(hexBedNumber.size()<4)
        hexBedNumber = QString('0').toLatin1().toHex()+hexBedNumber;

    checkConnect = true;
    QByteArray datagram;

    //Header
    datagram.append((char)0x4D);
    datagram.append((char)0xBB);
    datagram.append((char)0x29);
    datagram.append((char)0x4D);

    //IP
    datagram.append((char)0x01);//code
    datagram.append((char)0x04);//Len

//    datagram.append((char)0xC0);//192
//    datagram.append((char)0xA8);//168
//    datagram.append((char)0x04);//4
//    datagram.append((char)0x66);//102

    datagram.append(QByteArray::fromHex(hexIpAddress.toUtf8()));

    //MAC
    datagram.append((char)0x02);//code
    datagram.append((char)0x06);//Len

//    datagram.append((char)0xE4);
//    datagram.append((char)0x5F);
//    datagram.append((char)0x01);
//    datagram.append((char)0xBB);
//    datagram.append((char)0x08);
//    datagram.append((char)0x21);
    datagram.append(QByteArray::fromHex(hexMACAddress.toUtf8()));

    //BED Number
    datagram.append((char)0x03);//code
    datagram.append((char)0x05);//Len
    datagram.append((char)0x42);//66 =>B
    datagram.append((char)0x45);//69 =>E
    datagram.append((char)0x44);//68 =>D

//    datagram.append((char)0x30);//48 =>0
//    datagram.append((char)0x31);//49 =>1

    datagram.append(QByteArray::fromHex(hexBedNumber.toUtf8()));

    datagram.append((char)0x04);//code
    datagram.append((char)0x01);//Len
    datagram.append((char)0x00);

    datagram.append((char)0xff);//End

    //192.168.4.200:40
    socket->writeDatagram(datagram, QHostAddress(_CentralAdress.IpCentral), _CentralAdress.portUDP);

}
