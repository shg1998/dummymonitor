#ifndef ECG_H
#define ECG_H

#include <QObject>
#include <QTimer>
#include "extra/qconst.h"
#include "qglobal.h"
#include "rep_ipcGlobal_merged.h"
#include <enumeration/eecg.h>
#include <enumeration/epatient.h>
#include <enumeration/ealarm.h>

#include "../Algorithms/EcgAlg/EcgAlg.h"

using namespace EnumECG;
using namespace EnumPATIENT;

#define PACE_CODE   65534

class Ecg: public QObject
{
    Q_OBJECT
public:
    explicit Ecg(QObject *parent = nullptr);

private:

    // Create class and struct objects
    EcgAlg              ECG;
    EcgAlgStrIn         EcgAlgIn;
    EcgAlgStrOut        EcgAlgOut;


    QFile               fileRawEcg[8] ;
    QFile               fileRawEcgChosen;
    RepEcgRaw           EcgRaw ;
    RepEcgRawChosen     EcgRawChosen;
    RepEcgSetting       ECGSetting ;
    RepAlarmEcgSetting  AlarmECGSetting ;
    RepPatientSetting   PatientSetting ;
    RepDeviceSetting    DeviceSetting;
    RepEcgParamResult   ECGParamResult ;
    RepEcgFlag          EcgFlag ;
    RepEcgParamResult   previous_EcgParamResult;

    bool                ecgHeartBeat ;
    int                 lastValidData[12] ;
    int                 analysisLead;
    QVector<int>        ecgProcessingSignal[12] ;
    QVector<bool>       ecgPaceLocation;
    bool                ecgLeadOff[12] ;     //connectivity of leads. true: lead disconnected , false: lead connected

    int                 algResetFlag ;

    QVector<QVector<int>> stBeatTemplate ;

    void                ecgInitWriteToFile(void);
    void                ecgWriteToFile();
    void                ecgExtractSignal(void);
    void                ecgExtractSetting(void);
    void                ecgCheckLeads(void);
    void                ecgCheckAlgorithmResets(void);
    void                ecgExecuteAlg();
    void                ecgCollectResult();
    RepEcgParamResult   mainECG();
    void                ecgFindBestLead();
    int                 ecgPaceOffsetRemove(quint16,int);
    void                ecgExtractPaceLocation();

    QConst _qConst;

Q_SIGNALS:
    /* send to server. */
    void sendOutDeviceData(RepDeviceSetting value);
    void sendOutEcgParamData      (RepEcgParamResult value);

public Q_SLOTS:
    /* receive from server. */
    void getRawEcgData     (RepEcgRaw   value);
    void getRawEcgChosenData     (RepEcgRawChosen   value);
    void getECGSettingData (RepEcgSetting value);
    void getECGFlagData    (RepEcgFlag value);
    void getPatientSettingData(RepPatientSetting value);
    void getIDeviceSettingData(RepDeviceSetting value);
    void getAlarmEcgSettingData(RepAlarmEcgSetting value);

};

#endif // ECG_H
