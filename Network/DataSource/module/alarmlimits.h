#ifndef ALARMLIMITS_H
#define ALARMLIMITS_H

#include <QObject>
#include "DataSource/module/protocol/SMN/smn.h"
#include "rep_ipcGlobal_merged.h"

// Alarm limits / on-off / level of the vital signs. They are sent to the Central (SMN codes 213 and 500-525),
// so the Central shows and uses the same limits as the bedside.
class AlarmLimits : public SMN
{
    Q_OBJECT
public:
    explicit AlarmLimits(QObject *parent = nullptr);

public Q_SLOTS:
    /* receive from server. */
    void getAlarmEcgSetting (RepAlarmEcgSetting  value);
    void getAlarmNibpSetting(RepAlarmNibpSetting value);
    void getAlarmSpo2Setting(RepAlarmSpo2Setting value);
    void getAlarmIbp1Setting(RepAlarmIbpSetting  value);
    void getAlarmIbp2Setting(RepAlarmIbpSetting  value);
    void getAlarmTempSetting(RepAlarmTempSetting value);
    void getAlarmRespSetting(RepAlarmRespSetting value);
    void getAlarmGasSetting (RepAlarmGasSetting  value);

private:
    void getAlarmIbpSetting(const RepAlarmIbpSetting &value, int firstLimit);
};

#endif // ALARMLIMITS_H
