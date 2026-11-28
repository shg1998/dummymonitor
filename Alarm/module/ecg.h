#ifndef ECG_H
#define ECG_H

#include <QObject>
#include <QVector>
#include <QTimer>
#include "module/arr.h"
#include "rep_ipcGlobal_merged.h"

#include <enumeration/ealarm.h>
#include <enumeration/eecg.h>
#include "modulealarm.h"



using namespace EnumECG;
using namespace EnumALARM;




struct Situation
{
    bool ASYS;
    bool SIG_WEAK;
    bool No_CABLE;
    bool ECG_DEFECT;
    bool ECG_LEARNING;
    bool CANNOT_ANALYZE_ECG;
};

struct DisconnectedWire
{
    int WIRES;
    bool RL;
    bool LL;
    bool RA;
    bool LA;
    bool C1;
    bool C2;
    bool C3;
    bool C4;
    bool C5;
    bool C6;
};

struct Inputs
{
    int HR_ALARM_LEVEL;
    int HR;
    int HR_LIMIT_LOW;
    int HR_LIMIT_HIGH;

    int HR_LIMIT_EXT_TACHY;
    int HR_LIMIT_EXT_BRADY;
};

struct currentSituation
{
    Situation Situ;              // ASYS | SIG WEAK | NO CABLE | CHECK LEADS | 3/5 wires | 10 wires | ECG defect
    DisconnectedWire LeadOff;    // RL | LL | RA | LA | C1 | C2 | C3 | C4 | C5 | C6
    Inputs  UserInputs;          // HR LEVEL | HR | LIMIT LOW | LIMIT HIGH
    int SelectedLead;
};


class Ecg: public QObject, public moduleAlarm
{

    Q_OBJECT

public:
    explicit Ecg(QObject *parent = nullptr);



    inline static arrhythmiaCurrentSituation  arrCS;

    // will be handeled within the ST class with itsown internal timer
    stCurrentSituation stCS;

    static bool isEcgHrAlarmActivated();

Q_SIGNALS:
    void sendECGAlarmBoard (int alarmCondition, output alarmParam);
    void sendArrAlarmConditions(arrhythmiaCurrentSituation ACS);
    void sendStAlarmConditions (stCurrentSituation STCS);
    void sendRateCandidates(int rate, output high, output low);



public Q_SLOTS:
    void EcgFlag(RepEcgFlag value);
    void getECGSettingData (RepEcgSetting value);
    void getECGAlarmSettingData (RepAlarmEcgSetting value);
    void getEcgResultParam(RepEcgParamResult value);
    void getArrAlarmCondition(arrhythmiaFinalSituation afs);
    void getStAlarmCondition(stFinalSituation stfs);
    void resetRateInput();


private:


    QTimer* ecgSettingTimer;
    RepEcgSetting pendingEcgSetting;

    void applyPendingEcgSetting();



    void ecgCheckLeadOffs(output o);
    void ecgCheckLeadOff10Wires(output O);
    void ecgHeartRateRange(output);
    void publishRateCandidates();

    arrhythmiaFinalSituation lastRateArr{};




    currentSituation CS = currentSituation();

    // finals to send to MGMT (setAlarmBoard)
    struct final_situation
    {
        //output alarmParam_ECG_ASYSTOLE;
        output alarmParam_HR_HIGH;
        output alarmParam_HR_LOW;
        output alarmParam_EXT_TACHY;
        output alarmParam_EXT_BRADY;

        output alarmParam_ECG_LEARNING;
        output alarmParam_ECG_CANNOT_ANALYZE;

        output alarmParam_ECG_NoCable;
        output alarmParam_ECG_DEFECT;
        output alarmParam_ECG_SigWeak;
        output alarmParam_ECG_R;
        output alarmParam_ECG_L;
        output alarmParam_ECG_F;
        output alarmParam_ECG_RorALL;
        output alarmParam_ECG_LorALL;
        output alarmParam_ECG_ForALL;
        output alarmParam_ECG_ALL;
        output alarmParam_ECG_C;
        output alarmParam_ECG_C1;
        output alarmParam_ECG_C2;
        output alarmParam_ECG_C3;
        output alarmParam_ECG_C4;
        output alarmParam_ECG_C5;
        output alarmParam_ECG_C6;
    };
    final_situation FS = final_situation();


    inline static bool ECGHrAlarmActivated = true;


    void techAlarms() ;
    void physAlarms() ;
};

#endif // ECG_H
