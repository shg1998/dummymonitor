#ifndef CU_H
#define CU_H

#include <QObject>
#include <QRemoteObjectHost>
#include <QTimer>
#include <enumeration/eecg.h>
#include <enumeration/ealarm.h>
#include "ipcAnalogBoards.h"
#include "ipcRecorder.h"
#include "ipcUi.h"
#include "ipcUiS.h"
#include "ipcsigproc.h"
#include "ipcalarm.h"
#include "ipcdtsmn.h"
#include "ipcDB.h"
#include "ipcPrph.h"
#include "remoteconnections.h"
#include <QTimer>
#include "global.h"
#include "timedchannelbuffer.h"

#include "enumeration/edb.h"

using namespace EnumDB;

using namespace EnumECG;
using namespace EnumALARM;
class Cu : public QObject
{
    Q_OBJECT

public:
    Cu();
    void initConnections(void);

public Q_SLOTS:

    //void cb();

    /* slots for AnalogBoard. receive form AnalogBoard. */
    void getAnalogBoardDeviceData   (RepDeviceSetting value);
    void getAnalogBoardNibpRtcpData (RepNibpRtcpResult value);
    void getAnalogBoardNibpData     (RepNibpResult     value);
    void getAnalogBoardNibpSetting  (RepNibpSetting     value);
    void getAnalogBoardEcgFlag      (RepEcgFlag        value);
  //  void getAnalogBoardEcgData      (RepEcg            value);
  //  void getAnalogBoardEcgV26Data   (RepEcgV26         value);
    void getAnalogBoardRawEcgIIData (RepEcgRawChosen       value);
    void getAnalogBoardRawEcgData   (RepEcgRaw         value);
    void getAnalogBoardEcgData      (RepEcgResult     value);
    void getAnalogBoardRespData     (RepRespResult     value);
    void getAnalogBoardRespParamData     (RepRespParamResult     value);
    void getAnalogBoardRespFlag   (RepRespFlag     value);
    void getAnalogBoardTempData     (RepTempResult     value);
    void getAnalogBoardIBP1Data     (RepIbp            value);
    void getAnalogBoardIBP2Data     (RepIbp            value);
    void getAnalogBoardIBP3Data     (RepIbp            value);
    void getAnalogBoardIBP4Data     (RepIbp            value);
    void getAnalogBoardCOData       (RepCo             value);
    void getAnalogBoardRainbowData  (RepRainbow        value);
    void getSigProcSpo2SignalData   (RepSpO2Result      value);
    void getSigProcSpO2ParamData    (RepSpO2ParamResult value);
    void getAnalogBoardGasData      (RepGas value);
    void getAnalogBoardGasParamData (RepGasParamResult value);
    void getAnalogBoardBFAData      (RepBfa            value);

    /* slots for SignalProcessing. receive form SignalProcessing. */
    void getSigProcDeviceData      (RepDeviceSetting value);
    void getSigProcNibpData         (RepNibpResult      value);
    void getSigProcEcgData          (RepEcgResult       value);
    void getSigProcEcgParamData     (RepEcgParamResult  value);
    void getSigProcRespData         (RepRespResult      value);
    void getSigProcTempData         (RepTempResult      value);
    void getSigProcIBP1SignalData   (RepIbpSignalResult       value);
    void getSigProcIBP2SignalData   (RepIbpSignalResult       value);
    void getSigProcIBP3SignalData   (RepIbpSignalResult       value);
    void getSigProcIBP4SignalData   (RepIbpSignalResult       value);
    void getSigProcIBP1ParamData   (RepIbpParamResult       value);
    void getSigProcIBP2ParamData   (RepIbpParamResult       value);
    void getSigProcIBP3ParamData   (RepIbpParamResult       value);
    void getSigProcIBP4ParamData   (RepIbpParamResult       value);
    void getSigProcCOData           (RepCo              value);
//    void getSigProcSpo2SignalData   (RepSpO2Result      value);
//    void getSigProcSpO2ParamData    (RepSpO2ParamResult value);
    void getSigProcGasData          (RepGasResult       value);
    void getSigProcGasParamData     (RepGasParamResult  value);
    void getSigProcBFAData          (RepBfa             value);

    /* slots for Ui. receive for Ui. */
    void initialized                (bool             Initialized);
    void getUIDBComData             (RepDBCom          value);
    void getUINotifierData          (RepNotifier      value);
    void getUIDeviceData            (RepDeviceSetting  value);
    void getUINetworkData           (RepNetworkSetting value);
    void getUIPatientData           (RepPatientSetting value);
    void getUINibpSetting           (RepNibpSetting    value);
    void getUIIBP1Setting           (RepIbpSetting     value);
    void getUIIBP2Setting           (RepIbpSetting     value);
    void getUIIBP3Setting           (RepIbpSetting     value);
    void getUIIBP4Setting           (RepIbpSetting     value);
    void getUIECGSetting            (RepEcgSetting     value);
    void getUISPO2Setting           (RepSpo2Setting    value);
    void getUIRESPSetting           (RepRespSetting    value);
    void getUITEMPSetting           (RepTempSetting    value);
    void getUIGASSetting            (RepGasSetting    value);
    void getUIBFASetting            (RepBfaSetting    value);
    void getUIAlarmEcgSetting       (RepAlarmEcgSetting    value);
    void getUIAlarmNibpSetting       (RepAlarmNibpSetting    value);
    void getUIAlarmSpo2Setting       (RepAlarmSpo2Setting    value);
    void getUIAlarmIBP1Setting       (RepAlarmIbpSetting    value);
    void getUIAlarmIBP2Setting       (RepAlarmIbpSetting    value);
    void getUIAlarmIBP3Setting       (RepAlarmIbpSetting    value);
    void getUIAlarmIBP4Setting       (RepAlarmIbpSetting    value);
    void getUIAlarmTempSetting       (RepAlarmTempSetting    value);
    void getUIAlarmRespSetting       (RepAlarmRespSetting    value);
    void getUIAlarmGasSetting        (RepAlarmGasSetting    value);
    void getUIAlarmBfaSetting        (RepAlarmBfaSetting    value);
    void getUIAlarmSetting           (RepAlarmSetting    value);
    void getUIRecorderSetting        (RepRecorderSetting    value);
    void getUINIBPListSetting        (RepNIBPListSetting    value);
    void getUILayout                 (RepLayout    value);
    void getUIVolume                 (RepVolume    value);
    void getUIBrightness             (RepBrightness    value);
    void getUIFirewall               (RepFirewallSetting    value);
    void getUIWifi                   (RepWifiSetting    value);

    /* slots for Alarm. receive for Alarm. */
    void getAlarmDeviceData         (RepDeviceSetting  value);
    void getAlarmData               (RepAlarmResult  value);
    void getAlarmSignalData         (RepNotifier  value);

    void getRECSetting    (RepRecorderSetting value) ;
    void getNIBPLSetting    (RepNIBPListSetting value) ;

    /* slots for DB. receive for DB. */
    void getDBDBCom           (RepDBCom        value);
    void getDBDeviceSetting   (RepDeviceSetting     value);
    void getDBPatientSetting  (RepPatientSetting    value);
    void getDBPatientList     (RepPatientList    value);

    /* slots for Network. receive for Network. */
   // void getNetworkDeviceData         (RepDeviceSetting  value);
    void getNetworkData               (RepNetworkResult  value);
    void getNetworkRemoteCommand      (RepRemoteCommand  value);

    /* slots for CU. receive for CU. */
    void handleDeviceData         (QStringList clients);
    void getDeviceData  (RepDeviceSetting  value);
    void getDemo  (RepDeviceSetting  value);
    void getStandby  (RepDeviceSetting  value);

    /* slots for Prph. receive for Prph. */
    void getPrph(RepPrph  value);

private Q_SLOTS:
    QString generateVersion();
    void initialize();

    void writetoFileEcg(const QVector<QVector<ECG_DATA_TYPE>> &data);
    void writetoFileResp(const QVector<RESP_DATA_TYPE> &data);
    void writetoFileSpo2(const QVector<quint8> &data);
    void writetoFileIbp(const QVector<IBP_DATA_TYPE> &data);
    void publishHeartBeat(qint64 timestamp, int source);


private:
    //QTimer timer;

    RemoteConnections RemoteConnection;
    QRemoteObjectHost srcNode;

    IpcUi           srcIpcUi;
    IpcUiS          srcIpcUiS;
    IpcAnalogBoards srcIpcAnalogBoard;
    IpcSigProc      srcIpcSigProc;
    IpcAlarm        srcIpcAlarm;
    ipcDTSMN        srcIpcNetwork;
    IpcDB           srcIpcDB;
    IpcRecorder     srcIpcRecorder;
    IpcPrph         srcIpcPrph;

    RepDeviceSetting _RepDeviceSetting;

    int contfile = 0;
    qint64 m_heartBeatCounter {0};

//    // DEMO fields
//    TimedChannelBuffer<ECG_DATA_TYPE>   ecgBuffer_ch0   {"/root/demo_ecg_ch0.txt"};
//    TimedChannelBuffer<ECG_DATA_TYPE>   ecgBuffer_ch1   {"/root/demo_ecg_ch1.txt"};
//    TimedChannelBuffer<ECG_DATA_TYPE>   ecgBuffer_ch2   {"/root/demo_ecg_ch2.txt"};

//    TimedChannelBuffer<RESP_DATA_TYPE>  respBuffer      {"/root/demo_resp.txt"};
//    TimedChannelBuffer<IBP_DATA_TYPE>   ibpBuffer       {"/root/demo_ibp1.txt"};
//    TimedChannelBuffer<SPO2_DATA_TYPE>  spo2Buffer      {"/root/demo_spo2.txt"};




};



#endif // CU_H

