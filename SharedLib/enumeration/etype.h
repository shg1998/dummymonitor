#ifndef ETYPE_H
#define ETYPE_H

#include <QObject>

namespace EnumPrph{

Q_NAMESPACE
enum BOOL_TYPE
{
    DONT_CARE      = -1,
    BOOL_FALSE     = 0,
    BOOL_TRUE      = 1,
};

Q_ENUM_NS(BOOL_TYPE)

};

#endif // ETYPE_H
