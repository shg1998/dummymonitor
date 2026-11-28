#include "alarm.h"

Alarm::Alarm(QObject *parent)
{

}

void Alarm::getAlarmResult(RepAlarmResult value)
{
    _Alarm.list.clear();
    const QList<QMap<int, QVariant>> &active = value.activeAlarm ();
    for(int i=0;i < active.count();i++){
        QMap<int, int > alarm;

        // a missing key must never be dereferenced
        if(!active[i].contains(ALARM_PARAM_SMN) || !active[i].contains(ALARM_PARAM_LEVEL))
            continue;

        const int smnCode = active[i].value(ALARM_PARAM_SMN).toInt();
        const int level = active[i].value(ALARM_PARAM_LEVEL).toInt();

        if(smnCode >= 0 && level >= 0){
            alarm.insert (0,smnCode);
            alarm.insert (1,level);

            _Alarm.list.append(alarm);
        }
    }

    getSMN_ALARM(_Alarm);
}
