#include "modulealarm.h"
#include "enumeration/ealarm.h"
#include "mgmt/alarmsMgmt.h"
using namespace EnumALARM;



moduleAlarm::moduleAlarm()
{

}

bool moduleAlarm::isActive(output alarmParam)
{
    if (alarmParam.alarmLevel != -1)
        return true;
    else
        return false;
}
