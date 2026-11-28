#ifndef WALARMSMGMT_H
#define WALARMSMGMT_H

#include "modulealarm.h"
#include "qobject.h"
#include "qdebug.h"
#include "rep_ipcGlobal_merged.h"

#include "enumeration/ealarm.h"
#include "enumeration/esmn.h"
#include "enumeration/eperiph.h"

#include <QTimer>
#include <QObject>
#include "module/ecg.h"
#include "module/nibp.h"
#include "module/spo2.h"
#include "module/resp.h"
#include "module/temp.h"
#include "module/ibp.h"
#include "module/gas.h"
#include "modulealarm.h"
#include <enumeration/esmn.h>
#include <QtConcurrent>
#include <QListIterator>



#define SOUND_LEVEL_1       "qrc:/sound/high_.wav"
#define SOUND_LEVEL_2       "qrc:/sound/medium_.wav"
#define SOUND_LEVEL_3       "qrc:/sound/low_.wav"
#define SOUND_REMINDER_TONE "qrc:/sound/cylindrical-wrench-bell-2-170504_1501-46956.mp3"


#define AUDIO_OFF       10



// reminderStatus:
#define NOTIFICATION    20
#define RE_ALARM        30
#define REMINDER_OFF    40



#define LED_OFF     5
#define LED_ON      10



#define INTER_BURST_INTV_HIGH           7       // SEC
#define INTER_BURST_INTV_MEDIUM         12      // SEC
#define INTER_BURST_INTV_LOW            18      // SEC
//#define INTER_BURST_INTV_REMINDER       30      // SEC


#define PERIPHERAL_TEST     600


using namespace EnumALARM;
using namespace EnumSMN;

class WAlarmsMgmt: public QObject, public moduleAlarm
{
    Q_OBJECT
public:
    explicit WAlarmsMgmt(QObject *parent = nullptr);
    ~WAlarmsMgmt();




    inline static QList <output> alarmsBoard;
    inline static QList <output> alarmsBoard_Latched;

    QPointer <QTimer> timer         ;
    QPointer <QTimer> SOUNDtimer    ;

public slots:
    void preciseTimer();
    void startWorker();
    void stopWorker();
    void acknowledgement();
    void getalarmsBoard(int alarmCondition, output alarmParam);
    void getDemoStatus(bool status);
    void getAlarmSettingData (RepAlarmSetting value);
    void handleDischarge (bool DischargeStatus);
    void handleStandby (bool StandbyStatus);



Q_SIGNALS:
    /* send to server. */
    void sendOutAlarmData      (RepAlarmResult value);
    void setAlarmSignals (RepNotifier value);

private:
    QPointer <QTimer> reminderTimer;
    QTimer* pauseTimer;


    std::atomic<bool> m_running{false};
    std::atomic_bool isDemoActive = false;

    QList <output> currentList_Phys;
    QList <output> currentList_Phys1;
    QList <output> currentList_Tech;
    QList <output> currentList_MSG;

    QList <output> currentActiveAlarms;
    QList <output> non_acknowledged_alarms;
    QList <output> acknowledged_alarms;

    QList<QMap<int, QVariant>> boxItems;
    QList<QMap<int, QVariant>> ListActiveAlarms;
    QList <output> oldActiveAlarms;

    inline static int index_box1 = 0;
    inline static int index_box2 = 0;
    inline static int index_box3 = 0;
    inline static int index_box4 = 0;

    // termination states:
    bool ACK = false;
    bool audioPause = false;
    bool audioOff = false;
    bool alarmPause = false;
    bool alarmOff = false;

    bool NIBP_Alarms_Cleared = false;
    bool NIBP_Phys_Alarms_Cleared = false;
    bool NIBP_NoAlarmSignal = false;

    bool latching = false;

    bool initialAlarmOff = false;
    bool timedPause = false;

    bool previousDischarge = false;
    bool currentDischarge = false;

    bool currentStandby = false;    // UI standby: no alarm until Resume Monitor
    bool previousStandby = false;

    bool desiredAlarm = true;
    bool desiredAudio = false;


    int interBurstInterval;
    int lastSoundState = AUDIO_OFF;
    int reminderStatus = REMINDER_OFF;
    int lastReminderState = REMINDER_OFF;
    int lastAuditoyState = 0;
    int reminderInterval = 30; // SEC
    int initialAlarmPausePeriod;
    int pauseInterval;

    QMap<int, QMap<int, QVariant>> mapActiveAlarms;
    QMap <int, int> SMN;

    struct initialTest
    {
        bool soundTest = false;
        bool ledTest   = false;
    };
    initialTest periphInit = initialTest();

    struct updatedList
    {
        QList <output> list;
        int numberOfRemovedItems;
    };
    updatedList cleanList (QList <output> list);

    output alarmPauseObject;
    output audioPauseObject;

    RepAlarmSetting dischargeRep;
    RepNotifier previousNotifier;
    bool hasPreviousNotifier = false;





    bool existInList (output O, QList <output> list);
    void markNewAlarms (QList <output>& currentList, const QList <output>& oldList);
    int highestLevelInList (QList <output> list);
    int setAlarmColor(int P);
    void initializePeripheral();
    void BroadcastAlarms();
    void collectAllModuleOutputs();
    void handleAlarmSignals ();
    void nextIndex ();
    void removeDeactivatedFromLatchingList();
    void addLatchedItem2Lists (int p);
    void clearAllLatched();
    void clearAcknowledge();
    void pauseHandler ();
    void sendAlarmSignalsIfChanged(RepNotifier currentNotifier);
    QMap <int, QVariant> toQmap (output O);
    output deEscalation (output z);


private Q_SLOTS:


};



#endif // WALARMSMGMT_H
