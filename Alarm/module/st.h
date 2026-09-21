#ifndef ST_H
#define ST_H

#include "modulealarm.h"
#include <QTimer>
#include <QObject>



#define INVALID 9999
#define ENTRANCE_DELAY 5    // SEC





class St: public QObject, public moduleAlarm
{
    Q_OBJECT
public:
    St();
    QTimer timer;

private:

    struct DelayTime
    {
        int stI_high = 0;
        int stI_low = 0;

        int stII_high = 0;
        int stII_low = 0;

        int stIII_high = 0;
        int stIII_low = 0;

        int stAVR_high = 0;
        int stAVR_low = 0;

        int stAVL_high = 0;
        int stAVL_low = 0;

        int stAVF_high = 0;
        int stAVF_low = 0;

        int stV1_high = 0;
        int stV1_low = 0;

        int stV2_high = 0;
        int stV2_low = 0;

        int stV3_high = 0;
        int stV3_low = 0;

        int stV4_high = 0;
        int stV4_low = 0;

        int stV5_high = 0;
        int stV5_low = 0;

        int stV6_high = 0;
        int stV6_low = 0;
    };
    DelayTime DELAYTIME;
    stCurrentSituation temporarySTCS;

public Q_SLOTS:
    void getStConditions (const stCurrentSituation STCS);


private Q_SLOTS:
    void handleAlarms ();


Q_SIGNALS:
    /* send to ecg. */
    void sendStAlarmConditionToECG(stFinalSituation value);

};

#endif // ST_H
