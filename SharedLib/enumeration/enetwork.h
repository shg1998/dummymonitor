#ifndef ENETWORK_H
#define ENETWORK_H
#include <QObject>

namespace EnumNETWORK
{
Q_NAMESPACE

enum class Protocol {
    TCP = 0,
    UDP = 1
};
Q_ENUM_NS(Protocol)

struct CentralAdress{

    QString MyIp;
    QString IpCentral;
    QString MAC;
    int portUDP;
    int portTCP;
    int BedNumber;
};

struct NInterface{
    int Id;
    int Index;
    QString Name;
    QString type;
    QString Flags;
    int MTU;
    QString MAC;
    QString IpV4;
    QString netmask;
    QString broadcast;
    QString IpV6;
    QString prefixlen;
};
//enum SMN_GENERAL
//{
//    SMN_GENERAL_CHANGE_REQUEST = 100,
//    SMN_GENERAL_SIZE
//};



//Q_ENUM_NS(SMN_GENERAL);
}


#endif // ENETWORK_H
