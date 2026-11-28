#include "batteryalarm.h"

#include <QDateTime>

using namespace EnumALARM;

void BatteryAlarm::getPrphData(RepPrph value)
{
    /* RepPrph is also filled by other peripheral sources; -1 (don't care) means "no information". */
    if (value.lowBattery() < 0)
        return;

    output O;   // default output (alarmLevel = -1) means "no alarm"

    if (value.lowBattery() == 1)
    {
        O.alarmLevel = ALARM_LEVEL_2;
        O.alarmMsg = "LOW BATTERY";
        O.alarmEndTime = QDateTime::currentDateTime().toString("dd.MM.yyyy hh:mm:ss");
    }

    Q_EMIT sendBatteryAlarmBoard(BATTERY_TECH_LOW_BATTERY, O);
}
