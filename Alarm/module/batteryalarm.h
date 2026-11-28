#ifndef BATTERYALARM_H
#define BATTERYALARM_H

#include <QObject>

#include "modulealarm.h"
#include "rep_ipcGlobal_merged.h"
#include "enumeration/ealarm.h"

/* Low battery technical alarm.
 * Peripheral decides (voltage <= 10.36V) and sends it in RepPrph::lowBattery ; this module only
 * converts that flag to an alarm condition for the alarm manager. */
class BatteryAlarm : public QObject, public moduleAlarm
{
    Q_OBJECT

public:
    explicit BatteryAlarm(QObject *parent = nullptr) : QObject(parent) {}

public Q_SLOTS:
    /* receive from server. */
    void getPrphData(RepPrph value);

Q_SIGNALS:
    /* send to alarm manager. */
    void sendBatteryAlarmBoard(int alarmCondition, output alarmParam);
};

#endif // BATTERYALARM_H
