#ifndef BASEMODULE_H
#define BASEMODULE_H
#include "qobject.h"


class BaseModule
{
public:
    BaseModule();

protected:
    struct output
    {
        int parameterName = -1;
        int alarmParameterValue = -1;
        int alarmParameterLimLow= -1;
        int alarmParameterLimHigh= -1;
        int physioAlarmSituation= -1;       // high/low
        QString alarmMsg;
        int alarmLevel = -1;
        QString alarmTimeText;
        int alarmColor = -1;



        bool operator== (const output& o) const
        {
            if (    parameterName == o.parameterName &&
                    alarmParameterValue == o.alarmParameterValue &&
                    alarmParameterLimLow == o.alarmParameterLimLow &&
                    alarmParameterLimHigh == o.alarmParameterLimHigh &&
                    physioAlarmSituation == o.physioAlarmSituation &&
                    alarmMsg == o.alarmMsg &&
                    alarmLevel == o.alarmLevel &&
                    //alarmTimeText == o.alarmTimeText &&
                    alarmColor == o.alarmColor)
                return true;
            else
                return false;
        }
    };

    int setAlarmColor(int P);
};

#endif // BASEMODULE_H
