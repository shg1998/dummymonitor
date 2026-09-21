#ifndef ECG2_H
#define ECG2_H


#include "imodulealarm.h"
#include "qdebug.h"


class ecg2: public IModuleAlarm
{
    //Q_OBJECT
    Q_INTERFACES (IModuleAlarm)
public:
    ecg2();


    void print_log();
//    output OO = output();
};

#endif // ECG2_H
