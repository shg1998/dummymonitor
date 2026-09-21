#ifndef ALARM_H
#define ALARM_H

#include <QObject>
#include "DataSource/module/protocol/SMN/smn.h"
#include "rep_ipcGlobal_merged.h"
#include <enumeration/ealarm.h>

using namespace EnumALARM;
class Alarm : public SMN
{
    Q_OBJECT
public:
    explicit Alarm(QObject *parent = 0);
public Q_SLOTS:
    /* receive from server. */
    void getAlarmResult(RepAlarmResult value);

private:
     CentralObject_Alarm _Alarm;
};

#endif // ALARM_H
