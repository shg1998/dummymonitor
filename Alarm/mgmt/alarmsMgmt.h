#ifndef ALARMSMGMT_H
#define ALARMSMGMT_H



#include <QTimer>
#include <QObject>
#include "mgmt/walarmsmgmt.h"
#include "module/ecg.h"
#include "module/nibp.h"
#include "module/spo2.h"
#include "module/resp.h"
#include "module/temp.h"
#include "module/ibp.h"
#include "modulealarm.h"
#include <enumeration/esmn.h>
#include <QtConcurrent>
#include <QListIterator>

using namespace EnumALARM;



class AlarmsMgmt : public QObject, public moduleAlarm
{
    Q_OBJECT
public:
    explicit AlarmsMgmt(QObject *parent = nullptr);
    void startThread();



public slots:
    void sendOutAlarm      (RepAlarmResult value);
    void getAlarmBoard(int alarmCondition, moduleAlarm:: output alarmParam);
    void getAlarmSettingData (RepAlarmSetting value);
    void getDemoStatus(bool status);
    void getAlarmSignals (RepNotifier value);
    void getDischargeStatus (bool value);
    void getStandbyStatus (bool value);




private:
    QThread m_workerThread;
    bool serviceReady = false;
    WAlarmsMgmt *m_worker;
    int refreshRate= 1000;
    QTimer m_timer;








private Q_SLOTS:



Q_SIGNALS:
    /* send to server. */
    void sendOutAlarmData      (RepAlarmResult value);

    void startWorker();
    void stopWorker();
    void sendDemoStatus2Worker (bool s);
    void sendOutput2Worker (int alarmCondition, moduleAlarm::output alarmParam);
    void setAlarmSignals (RepNotifier value);
    void setAlarmSettingData (RepAlarmSetting value);
    void setDischargeStatus (bool value);
    void setStandbyStatus (bool value);
};



#endif // ALARMSMGMT_H
