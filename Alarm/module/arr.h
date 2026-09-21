#ifndef ARR_H
#define ARR_H

#include "modulealarm.h"
#include "enumeration/ealarm.h"
#include "enumeration/eecg.h"
#include <QTimer>
#include <QObject>


#define HOLDING_PERIOD      3500    // ms - one cycle hold
#define REFRACTORY_PERIOD   30000   // ms


class Arr : public QObject, public moduleAlarm
{
    Q_OBJECT
public:
    explicit Arr(QObject *parent = nullptr);


    void resetHoldedFlags ();
    void transferActiveFlags (arrhythmiaCurrentSituation temp);
    void handleRefractoryPeriod ();



private:
    QList <bool> heldFlags;
    int currentNumberOfTrues = 0;
    int timerId = -2;
    arrhythmiaCurrentSituation AcsCopy;

    // for refractory period
    //----------------------------
    QTimer *timerCouplet            = new QTimer();
    QTimer *timerRonT               = new QTimer();
    QTimer *timerPvcPerMin          = new QTimer();
    QTimer *timerMultiForm          = new QTimer();
    QTimer *timerPvc                = new QTimer();
    QTimer *timerMissedBeat         = new QTimer();
    QTimer *timerPacerNotCapture    = new QTimer();
    QTimer *timerPacerNotPacing     = new QTimer();

    struct refractory
    {
        bool couplet         = false;
        bool rOnT            = false;
        bool pvcPerMin       = false;
        bool multiForm       = false;
        bool pvc             = false;
        bool missedBeat      = false;
        bool pacerNotCapture = false;
        bool pacerNotPacing  = false;
    };
    refractory refrac;


    struct previousFlag
    {
        bool couplet         = false;
        bool rOnT            = false;
        bool pvcPerMin       = false;
        bool multiForm       = false;
        bool pvc             = false;
        bool missedBeat      = false;
        bool pacerNotCapture = false;
        bool pacerNotPacing  = false;
    };
    previousFlag prevFlag;
    //----------------------------

protected:
    void timerEvent(QTimerEvent *event) override;


public Q_SLOTS:
    void getArrFlagConditions (const arrhythmiaCurrentSituation ACS);


Q_SIGNALS:
    /* send to ecg. */
    void sendArrAlarmConditionToECG(arrhythmiaFinalSituation value);

};

#endif // ARR_H
