#ifndef EDEVICE_H
#define EDEVICE_H
#include <QObject>

namespace EnumDevice
{
Q_NAMESPACE

struct DeviceConfig{
    bool Demo;

};
enum CURRENT_PAGE
{
    CURRENT_PAGE_NORMAL= 0,
    CURRENT_PAGE_FULPARAMETER,
    CURRENT_PAGE_BIGNUMERIC,
    CURRENT_PAGE_ECGFULLSCREEN,
    CURRENT_PAGE_NUM_SIZE
};

Q_ENUM_NS(CURRENT_PAGE);



}

#endif // EDEVICE_H
