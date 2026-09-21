#ifndef IPC_ANALOG_BOARDS_H
#define IPC_ANALOG_BOARDS_H

//#include "rep_ipcGlobal_merged.h"
#include "rep_ipcAnalogBoards_source.h"
#include "types.h"
#include "timedchannelbuffer.h"

class IpcAnalogBoards : public IpcAnalogBoardsSimpleSource
{
    Q_OBJECT

public:
    IpcAnalogBoards(QObject *parent = nullptr);
    ~IpcAnalogBoards() override;


    void sendDeviceSetting   (RepDeviceSetting value) override;
    void sendNibpRtcpData (RepNibpRtcpResult   value) override;
    void sendNibpData     (RepNibpResult       value) override;
    void sendNibpSetting  (RepNibpSetting     value) override;
    void sendEcgFlag      (RepEcgFlag          value) override;
    // void sendEcgData      (RepEcg              value) override;
    // void sendEcgV26Data   (RepEcgV26           value) override;
    void sendEcgRowIIData (RepEcgRawChosen     value) override;
    void sendEcgRowData   (RepEcgRaw           value) override;
    void sendEcgData      (RepEcgResult        value) override;
    void sendRespData     (RepRespResult       value) override;
    void sendRespParamData     (RepRespParamResult       value) override;
    void sendRespFlag     (RepRespFlag         value) override;
    void sendTempData     (RepTempResult       value) override;
    void sendIbp1Data     (RepIbp              value) override;
    void sendIbp2Data     (RepIbp              value) override;
    void sendIbp3Data     (RepIbp              value) override;
    void sendIbp4Data     (RepIbp              value) override;
    void sendCoData       (RepCo               value) override;
    void sendRainbowData  (RepRainbow          value) override;
    void sendSpO2SignalData  (RepSpO2Result      value) override;
    void sendSpO2ParamData   (RepSpO2ParamResult value) override;
    void sendGasData      (RepGas              value) override;
    void sendGasParamData (RepGasParamResult   value) override;
    void sendBfaData      (RepBfa              value) override;

public Q_SLOTS:

Q_SIGNALS:
    /* send data received from AnalogBoards to CU*/
    void sendDeviceSettingCu  (RepDeviceSetting value);
    void sendNibpRtcpDataCu (RepNibpRtcpResult   value);
    void sendNibpDataCu     (RepNibpResult       value);
    void sendNibpSettingCu  (RepNibpSetting     value);
    void sendEcgFlagCu      (RepEcgFlag          value);
    //  void sendEcgDataCu      (RepEcg              value);
    //  void sendEcgV26DataCu   (RepEcgV26           value);
    void sendRawEcgIIDataCu (RepEcgRawChosen     value);
    void sendRawEcgDataCu   (RepEcgRaw           value);
    void sendEcgDataCu      (RepEcgResult        value);
    void sendRespDataCu     (RepRespResult       value);
    void sendRespParamDataCu     (RepRespParamResult       value);
    void sendRespFlagCu     (RepRespFlag          value);
    void sendTempDataCu     (RepTempResult       value);
    void sendIBP1DataCu     (RepIbp              value);
    void sendIBP2DataCu     (RepIbp              value);
    void sendIBP3DataCu     (RepIbp              value);
    void sendIBP4DataCu     (RepIbp              value);
    void sendCODataCu       (RepCo               value);
    void sendRainbowDataCu  (RepRainbow          value);
    void sendSpo2SignalDataCu   (RepSpO2Result      value);
    void sendSpO2ParamDataCu    (RepSpO2ParamResult value);
    void sendGasDataCu      (RepGas        value);
    void sendGasParamDataCu (RepGasParamResult   value);
    void sendBFADataCu      (RepBfa              value);


private:

    // DEMO fields
    // ECG
//    TimedChannelBuffer<ECG_DATA_TYPE>       ecgBuffer_gr_ch0                {"/root/demo_ecg_gr_ch0.txt"};
//    TimedChannelBuffer<ECG_DATA_TYPE>       ecgBuffer_gr_ch1                {"/root/demo_ecg_gr_ch1.txt"};
//    TimedChannelBuffer<ECG_DATA_TYPE>       ecgBuffer_gr_ch2                {"/root/demo_ecg_gr_ch2.txt"};
//    TimedChannelBuffer<ECG_DATA_TYPE>       ecgBuffer_gr_ch3                {"/root/demo_ecg_gr_ch3.txt"};
//    TimedChannelBuffer<ECG_DATA_TYPE>       ecgBuffer_gr_ch4                {"/root/demo_ecg_gr_ch4.txt"};
//    TimedChannelBuffer<ECG_DATA_TYPE>       ecgBuffer_gr_ch5                {"/root/demo_ecg_gr_ch5.txt"};
//    TimedChannelBuffer<ECG_DATA_TYPE>       ecgBuffer_gr_ch6                {"/root/demo_ecg_gr_ch6.txt"};
//    TimedChannelBuffer<ECG_DATA_TYPE>       ecgBuffer_gr_ch7                {"/root/demo_ecg_gr_ch7.txt"};
//    TimedChannelBuffer<ECG_DATA_TYPE>       ecgBuffer_gr_ch8                {"/root/demo_ecg_gr_ch8.txt"};
//    TimedChannelBuffer<ECG_DATA_TYPE>       ecgBuffer_gr_ch9                {"/root/demo_ecg_gr_ch9.txt"};
//    TimedChannelBuffer<ECG_DATA_TYPE>       ecgBuffer_gr_ch10               {"/root/demo_ecg_gr_ch10.txt"};
//    TimedChannelBuffer<ECG_DATA_TYPE>       ecgBuffer_gr_ch11               {"/root/demo_ecg_gr_ch11.txt"};

//    TimedChannelBuffer<ECG_RAWDATA_TYPE>    ecgBuffer_raw_chosen            {"/root/demo_ecg_raw_chosen.txt"};

//    TimedChannelBuffer<ECG_RAWDATA_TYPE>    ecgBuffer_raw_8leads_I          {"/root/demo_ecg_raw_8leads_I.txt"};
//    TimedChannelBuffer<ECG_RAWDATA_TYPE>    ecgBuffer_raw_8leads_II         {"/root/demo_ecg_raw_8leads_II.txt"};
//    TimedChannelBuffer<ECG_RAWDATA_TYPE>    ecgBuffer_raw_8leads_V1         {"/root/demo_ecg_raw_8leads_V1.txt"};
//    TimedChannelBuffer<ECG_RAWDATA_TYPE>    ecgBuffer_raw_8leads_V2         {"/root/demo_ecg_raw_8leads_V2.txt"};
//    TimedChannelBuffer<ECG_RAWDATA_TYPE>    ecgBuffer_raw_8leads_V3         {"/root/demo_ecg_raw_8leads_V3.txt"};
//    TimedChannelBuffer<ECG_RAWDATA_TYPE>    ecgBuffer_raw_8leads_V4         {"/root/demo_ecg_raw_8leads_V4.txt"};
//    TimedChannelBuffer<ECG_RAWDATA_TYPE>    ecgBuffer_raw_8leads_V5         {"/root/demo_ecg_raw_8leads_V5.txt"};
//    TimedChannelBuffer<ECG_RAWDATA_TYPE>    ecgBuffer_raw_8leads_V6         {"/root/demo_ecg_raw_8leads_V6.txt"};

//    TimedChannelBuffer<RepEcgFlag>          RepEcgFlagBuffer                {"/root/demo_ecg_RepEcgFlag_Clean.txt"};

//    TimedChannelBuffer<RepEcgRaw>           RepEcgRawBuffer                 {"/root/demo_ecg_RepEcgRawBuffer_Clean.txt"};

//    TimedChannelBuffer<RepEcgRawChosen>     RepEcgRawChosenBuffer           {"/root/demo_ecg_RepEcgRawChosenBuffer_Clean.txt"};

//    TimedChannelBuffer<RepEcgResult>        RepEcgResultBuffer              {"/root/demo_ecg_RepEcgResultBuffer_Clean.txt"};

//    // RESP
//    TimedChannelBuffer<RESP_DATA_TYPE>      respBuffer_gr                   {"/root/demo_resp_gr.txt"};

//    TimedChannelBuffer<RepRespParamResult>  respParam                       {"/root/demo_resp_param.txt"};

//    TimedChannelBuffer<RepRespFlag>         respFlag                        {"/root/demo_resp_flag.txt"};

//    TimedChannelBuffer<RepRespResult>       RepRespResultBuffer             {"/root/demo_resp_RepRespResultBuffer.txt"};

//    //IBP
//    TimedChannelBuffer<IBP_DATA_TYPE>       ibpBuffer_raw                   {"/root/demo_ibp1_raw.txt"};

//    TimedChannelBuffer<RepIbp>              RepIbpBuffer                    {"/root/demo_ibp1_RepIbpBuffer.txt"};

//    // RAINBOW
// //    TimedChannelBuffer<RepRainbow>          rainbowData                     {"/root/demo_rainbowData.txt"};
//    TimedChannelBuffer<RepSpO2Result>       rainbowWaveform                 {"/root/demo_rainbowWaveform.txt"};
//    // NIBP
//    TimedChannelBuffer<RepNibpResult>       nibpData                        {"/root/demo_nibpData.txt"};

//    TimedChannelBuffer<RepNibpSetting>      nibpsetting                     {"/root/demo_nibpSetting.txt"};




};



//inline QTextStream &operator<<(QTextStream &out, const RepEcgFlag &flag)
//{
//    out << flag.timestamp()   << ","
//        << flag.wireType()    << ","
//        << flag.gain()        << ","
//        << 0/*flag.check_RF()*/    << ","
//        << 0/*flag.check_LL()*/    << ","
//        << 0/*flag.check_RA()*/    << ","
//        << 0/*flag.check_LA()*/    << ","
//        << 0/*flag.check_C1()*/    << ","
//        << 0/*flag.check_C2()*/    << ","
//        << 0/*flag.check_C3()*/    << ","
//        << 0/*flag.check_C4()*/    << ","
//        << 0/*flag.check_C5()*/    << ","
//        << 0/*flag.check_C6()*/   << ","
//        << 0/*flag.check_LEADS()*/ << ","
//        << flag.beat()        << ","
//        << flag.asystole()    << ","
//        << flag.signalWeak()  << ","
//        << flag.noCable();
//    return out;
//}


//inline QTextStream &operator<<(QTextStream &out, const RepRespParamResult &flag)
//{
//    out << flag.pId()   << ","
//        << flag.timestamp()   << ","
//        << flag.respRate()   << ","
//        << flag.apnea()  ;
//    return out;
//}


//inline QTextStream &operator<<(QTextStream &out, const RepRespFlag &flag)
//{
//    out << flag.timestamp()   << ","
//        << flag.beat()   << ","
//        << flag.checkLead()  ;
//    return out;
//}


//inline QTextStream &operator<<(QTextStream &out, const RepRainbow &flag)
//{

//    out << flag.pId() << ","
//        << flag.timestamp() << ",";

//    // نوشتن وکتور signalData با جداکننده‌ی semicolon
//    const auto &vec = flag.signalData();
//    for (int i = 0; i < vec.size(); ++i) {
//        if (i > 0) out << "-";
//        out << vec[i];
//    }
//    out << ","
//        << flag.spo2() << ","
//        << flag.pr() << ","
//        << flag.pi() << ","
//        << flag.exceptions1() << ","
//        << flag.sensorType() << ","
//        << flag.waveformMode() << ","
//        << flag.exceptions2() << ","
//        << flag.productID() << ","
//        << flag.dspFirmware() << ","
//        << flag.mcuFirmware() << ","
//        << flag.hwRevision() << ","
//        << flag.sensorFailure() << ","
//        << flag.boardMode() << ","
//        << flag.waveform01() << ","
//        << flag.waveform23() << ","
//        << flag.waveform45() << ","
//        << flag.averagingTime() << ","
//        << flag.algorithmMode() << ","
//        << flag.pvi() << ","
//        << flag.alarmSpo2() << ","
//        << flag.exceptions3_1() << ","
//        << flag.exceptions3_2() << ","
//        << flag.hostConfigurableFeatures() << ","
//        << flag.diagnosticFailureCode() << ","
//        << flag.boardFailureCode();
//    return out;
//}

//inline QTextStream &operator<<(QTextStream &out, const RepSpO2Result &flag)
//{
//    out << flag.pId() << ","
//        << flag.timestamp() << ",";

//    const auto &vec = flag.signalData();
//    for (int i = 0; i < vec.size(); ++i) {
//        if (i > 0) out << "-";
//        out << vec[i];
//    }
//    return out;
//}

//inline QTextStream &operator<<(QTextStream &out, const RepNibpResult &flag)
//{
//    out << flag.pId()   << ","
//        << flag.timestamp()   << ","
//        << flag.moduleStatus()   << ","
//        << flag.msgError()   << ","
//        << flag.sys()   << ","
//        << flag.dia()   << ","
//        << flag.map()   << ","
//        << flag.pulseRate()   << ","
//        << flag.patientMode()   << ","
//        << flag.initialPressure()   << ","
//        << flag. nextTime().toString ();
//    return out;
//}


//inline QTextStream &operator<<(QTextStream &out, const RepNibpSetting &flag)
//{
//    out << flag. timestamp()<< ","
//        << flag. isModuleActive()<< ","
//        << flag. unit()<< ","
//        << flag. interval()<< ","
//        << flag. intervalAutoTime()<< ","
//        << flag. initialPressure()<< ","
//        << flag. displayFormat()<< ","
//        << flag. startMode()<< ","
//        << flag. state()<< ","
//        << flag. venipuncture()<< ","
//        << flag. displayPR()<< ","
//        << flag. endTone()<< ","
//        << flag. showPr()<< ","
//        << flag. flothingWindow()<< ","
//        << flag. showHistory()<< ","
//        << flag. color();
//    return out;
//}


//inline QTextStream &operator<<(QTextStream &out, const RepEcgRaw &flag)
//{
//    out << flag.timestamp();
//    const auto &channels = flag.ecgRawSignal();
//    for (const auto &channel : channels) {
//        for (auto sample : channel) {
//            out << "," << sample;
//        }
//    }
//    return out;
//}


//inline QTextStream &operator<<(QTextStream &out, const RepEcgRawChosen &flag)
//{
//    out << flag.timestamp();
//    for (auto sample : flag.ecgRawSignal())
//        out << "," << sample;
//    return out;
//}


//inline QTextStream &operator<<(QTextStream &out, const RepEcgResult &flag)
//{
//    out << flag.pId() << ","
//        << flag.timestamp() << ","
//        << flag.gain();
//    for (const auto &channel : flag.ecgSignal())
//        for (auto sample : channel)
//            out << "," << sample;
//    out << "," << flag.heartRateDemo();
//    return out;
//}


//inline QTextStream &operator<<(QTextStream &out, const RepRespResult &flag)
//{
//    out << flag.pId() << ","
//        << flag.timestamp();
//    for (auto sample : flag.respData())
//        out << "," << sample;
//    return out;
//}


//inline QTextStream &operator<<(QTextStream &out, const RepIbp &flag)
//{
//    out << flag.pId() << ","
//        << flag.timestamp();
//    for (auto sample : flag.ibpData())
//        out << "," << sample;
//    return out;
//}


#endif
