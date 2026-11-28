#ifndef ALVAND_HEARTRATEALARM_H
#define ALVAND_HEARTRATEALARM_H

#include <QObject>

#include "modulealarm.h"
#include "rep_ipcGlobal_merged.h"
#include "heartrateselector.h"

class HeartRateAlarm : public QObject, public moduleAlarm
{
    Q_OBJECT

public:
    explicit HeartRateAlarm(QObject *parent = nullptr)
        : QObject(parent)
    {
    }

public slots:
    void getSourceSetting(RepEcgSetting value);
    void getAlarmSetting(RepAlarmEcgSetting value);

    void getSpo2Rate(RepRainbow value);
    void getIbp1Rate(RepIbpParamResult value);
    void getIbp2Rate(RepIbpParamResult value);

    void getEcgCandidates(int rate, output high, output low);

    void resetRates();

signals:
    void sendRateAlarmBoard(int condition, output alarm);

private:
    void evaluate();

    int source = HeartRateSelection::Auto;

    int ecgRate = -1;
    int spo2Rate = 0;
    int ibp1Rate = 9998;
    int ibp2Rate = 9998;

    int lowLimit = 0;
    int highLimit = 0;
    int level = -1;

    bool sourceReady = false;
    bool settingsReady = false;
    bool enabled = false;

    output ecgHigh;
    output ecgLow;
};

#endif // ALVAND_HEARTRATEALARM_H
