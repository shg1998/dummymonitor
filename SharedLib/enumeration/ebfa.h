#ifndef EBFA_H
#define EBFA_H

#include <QObject>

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
