#include "alarm.h"

Alarm::Alarm(QObject *parent)
{

}

void Alarm::getAlarmResult(RepAlarmResult value)
{
    _Alarm.list.clear();
    for(int i=0;i < value.activeAlarm ().count();i++){
        QMap<int, int > alarm;

        if(value.activeAlarm ()[i].find(ALARM_PARAM_SMN).value().toInt() >= 0 &&
                value.activeAlarm ()[i].find(ALARM_PARAM_LEVEL).value().toInt() >= 0){

            alarm.insert (0,value.activeAlarm ()[i].find(ALARM_PARAM_SMN).value().toInt());
            alarm.insert (1,value.activeAlarm ()[i].find(ALARM_PARAM_LEVEL).value().toInt());

            _Alarm.list.append(alarm);
        }


    }

    getSMN_ALARM(_Alarm);
}
