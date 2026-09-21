#ifndef IPC_SIGPROC_H
#define IPC_SIGPROC_H

#include "rep_ipcSigProc_source.h"
#include "types.h"

class IpcSigProc : public IpcSigProcSimpleSource
{
    Q_OBJECT

public:
    IpcSigProc(QObject *parent = nullptr);
    ~IpcSigProc();

    /* Data received from SignalProcessing */
    void sendDeviceSetting    (RepDeviceSetting value) override;
    void sendNibpData        (RepNibpResult      value) override;
    //    void sendEcgSignalData   (RepEcgResult       value) override;
    void sendEcgParamData    (RepEcgParamResult  value) override;
    void sendRespData        (RepRespResult      value) override;
    void sendIbp1Data        (RepIbpSignalResult       value) override;
    void sendIbp2Data        (RepIbpSignalResult       value) override;
    void sendIbp3Data        (RepIbpSignalResult       value) override;
    void sendIbp4Data        (RepIbpSignalResult       value) override;
    void sendIbp1ParamData   (RepIbpParamResult  value) override;
    void sendIbp2ParamData   (RepIbpParamResult  value) override;
    void sendIbp3ParamData   (RepIbpParamResult  value) override;
    void sendIbp4ParamData   (RepIbpParamResult  value) override;
    void sendCoData          (RepCo              value) override;
    //  void sendSpO2SignalData  (RepSpO2Result      value) override;
    // void sendSpO2ParamData   (RepSpO2ParamResult value) override;
    void sendGasData         (RepGasResult       value) override;
    void sendGasParamData    (RepGasParamResult  value) override;
    void sendBfaData         (RepBfa             value) override;



Q_SIGNALS:
    /* send, data received from SignalProcessing to CU*/
    void sendDeviceSettingCu    (RepDeviceSetting value);
    void sendNibpDataCu         (RepNibpResult      value);
    //   void sendEcgDataCu          (RepEcgResult       value);
    void sendEcgParamDataCu     (RepEcgParamResult  value);
    void sendRespDataCu         (RepRespResult      value);
    void sendTempDataCu         (RepTempResult      value);
    void sendIBP1SignalDataCu   (RepIbpSignalResult       value);
    void sendIBP2SignalDataCu   (RepIbpSignalResult       value);
    void sendIBP3SignalDataCu   (RepIbpSignalResult       value);
    void sendIBP4SignalDataCu   (RepIbpSignalResult       value);
    void sendIBP1ParamDataCu    (RepIbpParamResult       value);
    void sendIBP2ParamDataCu   (RepIbpParamResult       value);
    void sendIBP3ParamDataCu   (RepIbpParamResult       value);
    void sendIBP4ParamDataCu   (RepIbpParamResult       value);
    void sendCODataCu           (RepCo              value);
    //  void sendSpo2SignalDataCu   (RepSpO2Result      value);
    // void sendSpO2ParamDataCu    (RepSpO2ParamResult value);
    void sendGasDataCu          (RepGasResult       value);
    void sendGasParamDataCu     (RepGasParamResult  value);
    void sendBFADataCu          (RepBfa             value);

};

#endif // IPCSIGPROC_H
void sendAlarmEcgSetting (RepAlarmEcgSetting value);
void sendAlarmNibpSetting(RepAlarmNibpSetting value);
