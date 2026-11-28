#ifndef EBFA_H
#define EBFA_H

#include <QObject>


#define BFA_INVALID_VALUE  0xFF

namespace EnumBFA{
Q_NAMESPACE
enum BFA_MODULE{
    BFA_OFF=0,
    BFA_ON,
    BFA_NUM_SIZE
};
Q_ENUM_NS(BFA_MODULE);
};
#endif
