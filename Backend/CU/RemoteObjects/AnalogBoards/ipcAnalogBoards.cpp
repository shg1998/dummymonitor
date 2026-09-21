#include "ipcAnalogBoards.h"

// constructor
IpcAnalogBoards::IpcAnalogBoards(QObject *parent) : IpcAnalogBoardsSimpleSource(parent)
{

//    // DEMO
//    auto* coord = RecorderCoordinator::instance();

//    // ECG - graphical
//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_gr_ch0, &TimedChannelBuffer<ECG_DATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_gr_ch0, &TimedChannelBuffer<ECG_DATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_gr_ch1, &TimedChannelBuffer<ECG_DATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_gr_ch1, &TimedChannelBuffer<ECG_DATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_gr_ch2, &TimedChannelBuffer<ECG_DATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_gr_ch2, &TimedChannelBuffer<ECG_DATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_gr_ch3, &TimedChannelBuffer<ECG_DATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_gr_ch3, &TimedChannelBuffer<ECG_DATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_gr_ch4, &TimedChannelBuffer<ECG_DATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_gr_ch4, &TimedChannelBuffer<ECG_DATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_gr_ch5, &TimedChannelBuffer<ECG_DATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_gr_ch5, &TimedChannelBuffer<ECG_DATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_gr_ch6, &TimedChannelBuffer<ECG_DATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_gr_ch6, &TimedChannelBuffer<ECG_DATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_gr_ch7, &TimedChannelBuffer<ECG_DATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_gr_ch7, &TimedChannelBuffer<ECG_DATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_gr_ch8, &TimedChannelBuffer<ECG_DATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_gr_ch8, &TimedChannelBuffer<ECG_DATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_gr_ch9, &TimedChannelBuffer<ECG_DATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_gr_ch9, &TimedChannelBuffer<ECG_DATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_gr_ch10, &TimedChannelBuffer<ECG_DATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_gr_ch10, &TimedChannelBuffer<ECG_DATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_gr_ch11, &TimedChannelBuffer<ECG_DATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_gr_ch11, &TimedChannelBuffer<ECG_DATA_TYPE>::stopAndSave);

//    // ECG - raw
//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_raw_chosen, &TimedChannelBuffer<ECG_DATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_raw_chosen, &TimedChannelBuffer<ECG_DATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_raw_8leads_I, &TimedChannelBuffer<ECG_RAWDATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_raw_8leads_I, &TimedChannelBuffer<ECG_RAWDATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_raw_8leads_II, &TimedChannelBuffer<ECG_RAWDATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_raw_8leads_II, &TimedChannelBuffer<ECG_RAWDATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_raw_8leads_V1, &TimedChannelBuffer<ECG_RAWDATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_raw_8leads_V1, &TimedChannelBuffer<ECG_RAWDATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_raw_8leads_V2, &TimedChannelBuffer<ECG_RAWDATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_raw_8leads_V2, &TimedChannelBuffer<ECG_RAWDATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_raw_8leads_V3, &TimedChannelBuffer<ECG_RAWDATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_raw_8leads_V3, &TimedChannelBuffer<ECG_RAWDATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_raw_8leads_V4, &TimedChannelBuffer<ECG_RAWDATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_raw_8leads_V4, &TimedChannelBuffer<ECG_RAWDATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_raw_8leads_V5, &TimedChannelBuffer<ECG_RAWDATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_raw_8leads_V5, &TimedChannelBuffer<ECG_RAWDATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted,&ecgBuffer_raw_8leads_V6, &TimedChannelBuffer<ECG_RAWDATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ecgBuffer_raw_8leads_V6, &TimedChannelBuffer<ECG_RAWDATA_TYPE>::stopAndSave);

//    // ECG RepEcgFlag & RepEcgRaw & RepEcgRawChosen & RepEcgResult
//    connect(coord, &RecorderCoordinator::recordingStarted, &RepEcgFlagBuffer, &TimedChannelBuffer<RepEcgFlag>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped, &RepEcgFlagBuffer, &TimedChannelBuffer<RepEcgFlag>::stopAndSave);
//    connect(this, &IpcAnalogBoards::sendEcgFlagCu, &RepEcgFlagBuffer, qOverload<const RepEcgFlag&>(&TimedChannelBuffer<RepEcgFlag>::append));

//    connect(coord, &RecorderCoordinator::recordingStarted, &RepEcgRawBuffer, &TimedChannelBuffer<RepEcgRaw>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped, &RepEcgRawBuffer, &TimedChannelBuffer<RepEcgRaw>::stopAndSave);
//    connect(this, &IpcAnalogBoards::sendRawEcgDataCu, &RepEcgRawBuffer, qOverload<const RepEcgRaw&>(&TimedChannelBuffer<RepEcgRaw>::append));

//    connect(coord, &RecorderCoordinator::recordingStarted, &RepEcgResultBuffer, &TimedChannelBuffer<RepEcgResult>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped, &RepEcgResultBuffer, &TimedChannelBuffer<RepEcgResult>::stopAndSave);
//    connect(this, &IpcAnalogBoards::sendEcgDataCu, &RepEcgResultBuffer, qOverload<const RepEcgResult&>(&TimedChannelBuffer<RepEcgResult>::append));


//    connect(coord, &RecorderCoordinator::recordingStarted, &RepEcgRawChosenBuffer, &TimedChannelBuffer<RepEcgRawChosen>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped, &RepEcgRawChosenBuffer, &TimedChannelBuffer<RepEcgRawChosen>::stopAndSave);
//    connect(this, &IpcAnalogBoards::sendRawEcgIIDataCu, &RepEcgRawChosenBuffer, qOverload<const RepEcgRawChosen&>(&TimedChannelBuffer<RepEcgRawChosen>::append));

//    // RESP - graphical
//    connect(coord, &RecorderCoordinator::recordingStarted,&respBuffer_gr, &TimedChannelBuffer<RESP_DATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&respBuffer_gr, &TimedChannelBuffer<RESP_DATA_TYPE>::stopAndSave);

//    // RESP flag & param & RepRespResult
//    connect(coord, &RecorderCoordinator::recordingStarted, &respParam, &TimedChannelBuffer<RepRespParamResult>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped, &respParam, &TimedChannelBuffer<RepRespParamResult>::stopAndSave);
//    connect(this, &IpcAnalogBoards::sendRespParamDataCu, &respParam, qOverload<const RepRespParamResult&>(&TimedChannelBuffer<RepRespParamResult>::append));

//    connect(coord, &RecorderCoordinator::recordingStarted, &respFlag, &TimedChannelBuffer<RepRespFlag>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped, &respFlag, &TimedChannelBuffer<RepRespFlag>::stopAndSave);
//    connect(this, &IpcAnalogBoards::sendRespFlagCu, &respFlag, qOverload<const RepRespFlag&>(&TimedChannelBuffer<RepRespFlag>::append));

//    connect(coord, &RecorderCoordinator::recordingStarted, &RepRespResultBuffer, &TimedChannelBuffer<RepRespResult>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped, &RepRespResultBuffer, &TimedChannelBuffer<RepRespResult>::stopAndSave);
//    connect(this, &IpcAnalogBoards::sendRespDataCu, &RepRespResultBuffer, qOverload<const RepRespResult&>(&TimedChannelBuffer<RepRespResult>::append));

//    // IBP sig & RepIbp
//    connect(coord, &RecorderCoordinator::recordingStarted,&ibpBuffer_raw, &TimedChannelBuffer<RESP_DATA_TYPE>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped,&ibpBuffer_raw, &TimedChannelBuffer<RESP_DATA_TYPE>::stopAndSave);

//    connect(coord, &RecorderCoordinator::recordingStarted, &RepIbpBuffer, &TimedChannelBuffer<RepIbp>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped, &RepIbpBuffer, &TimedChannelBuffer<RepIbp>::stopAndSave);
//    connect(this, &IpcAnalogBoards::sendIBP1DataCu, &RepIbpBuffer, qOverload<const RepIbp&>(&TimedChannelBuffer<RepIbp>::append));

//    // Rainbow Data
//    connect(coord, &RecorderCoordinator::recordingStarted, &rainbowData, &TimedChannelBuffer<RepRainbow>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped, &rainbowData, &TimedChannelBuffer<RepRainbow>::stopAndSave);
//    connect(this, &IpcAnalogBoards::sendRainbowDataCu, &rainbowData, qOverload<const RepRainbow&>(&TimedChannelBuffer<RepRainbow>::append));

//    connect(coord, &RecorderCoordinator::recordingStarted, &rainbowWaveform, &TimedChannelBuffer<RepSpO2Result>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped, &rainbowWaveform, &TimedChannelBuffer<RepSpO2Result>::stopAndSave);
//    connect(this, &IpcAnalogBoards::sendSpo2SignalDataCu, &rainbowWaveform, qOverload<const RepSpO2Result&>(&TimedChannelBuffer<RepSpO2Result>::append));


//    // NIBP Data & setting
//    connect(coord, &RecorderCoordinator::recordingStarted, &nibpData, &TimedChannelBuffer<RepNibpResult>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped, &nibpData, &TimedChannelBuffer<RepNibpResult>::stopAndSave);
//    connect(this, &IpcAnalogBoards::sendNibpDataCu, &nibpData, qOverload<const RepNibpResult&>(&TimedChannelBuffer<RepNibpResult>::append));

//    connect(coord, &RecorderCoordinator::recordingStarted, &nibpsetting, &TimedChannelBuffer<RepNibpSetting>::startRecording);
//    connect(coord, &RecorderCoordinator::recordingStopped, &nibpsetting, &TimedChannelBuffer<RepNibpSetting>::stopAndSave);
//    connect(this, &IpcAnalogBoards::sendNibpSettingCu, &nibpsetting, qOverload<const RepNibpSetting&>(&TimedChannelBuffer<RepNibpSetting>::append));

















//    // to capture & save data for using in demo
//    coord->setRecordingEnabled (false); // important
//    coord->setStartTime(QDateTime::currentDateTime().addSecs(30));
//    coord->setEndTime(QDateTime::currentDateTime().addSecs(120));// same as smm
//    coord->startMonitoring(); qDebug () << "[IPC] javad's recording activated...";
//    qDebug() << "IPC coord address:" << coord;

}

//destructor
IpcAnalogBoards::~IpcAnalogBoards()
{
    // stateChangeTimer->stop();
}

void IpcAnalogBoards::sendDeviceSetting(RepDeviceSetting value)
{
    Q_EMIT sendDeviceSettingCu (value);
}
void IpcAnalogBoards::sendNibpRtcpData(RepNibpRtcpResult value)
{
    Q_EMIT sendNibpRtcpDataCu(value);
}
//void IpcAnalogBoards::sendEcgData(RepEcg value)
//{
//    Q_EMIT sendEcgDataCu(value);
//}
//void IpcAnalogBoards::sendEcgV26Data(RepEcgV26 value)
//{
//    Q_EMIT sendEcgV26DataCu(value);
//}
void IpcAnalogBoards::sendNibpData(RepNibpResult value)
{
    Q_EMIT sendNibpDataCu (value);
}

void IpcAnalogBoards::sendNibpSetting(RepNibpSetting value)
{
    Q_EMIT sendNibpSettingCu (value);
}

void IpcAnalogBoards::sendEcgFlag(RepEcgFlag value)
{
    Q_EMIT sendEcgFlagCu(value);



}
void IpcAnalogBoards::sendEcgRowIIData(RepEcgRawChosen value)
{
    // qDebug()<<value.ecgRawSignal().size ();
    Q_EMIT sendRawEcgIIDataCu(value);

  //  const auto& frame = value.ecgRawSignal ();
   // ecgBuffer_raw_chosen.append(frame);
}
void IpcAnalogBoards::sendEcgRowData(RepEcgRaw value)
{
    Q_EMIT sendRawEcgDataCu(value);


//    for (int ii = 0; ii < 8; ii++) // I, II, V1 ~ V6
//    {
//        auto& frame = value.ecgRawSignal ()[ii];
//        switch (ii)
//        {
//        case 0:
//            ecgBuffer_raw_8leads_I.append(frame);
//            break;
//        case 1:
//            ecgBuffer_raw_8leads_II.append(frame);
//            break;

//        case 2:
//            ecgBuffer_raw_8leads_V1.append(frame);
//            break;

//        case 3:
//            ecgBuffer_raw_8leads_V2.append(frame);
//            break;

//        case 4:
//            ecgBuffer_raw_8leads_V3.append(frame);
//            break;

//        case 5:
//            ecgBuffer_raw_8leads_V4.append(frame);
//            break;

//        case 6:
//            ecgBuffer_raw_8leads_V5.append(frame);
//            break;

//        case 7:
//            ecgBuffer_raw_8leads_V6.append(frame);
//            break;

//        }
//    }

}

void IpcAnalogBoards::sendEcgData(RepEcgResult value)
{
    Q_EMIT sendEcgDataCu(value);


//    for (int ii = 0; ii < 12; ii++)
//    {
//        auto& frame = value.ecgSignal ()[ii];
//        switch (ii)
//        {
//        case 0:
//            ecgBuffer_gr_ch0.append(frame);
//            break;

//        case 1:
//            ecgBuffer_gr_ch1.append(frame);
//            break;

//        case 2:
//            ecgBuffer_gr_ch2.append(frame);
//            break;

//        case 3:
//            ecgBuffer_gr_ch3.append(frame);
//            break;

//        case 4:
//            ecgBuffer_gr_ch4.append(frame);
//            break;

//        case 5:
//            ecgBuffer_gr_ch5.append(frame);
//            break;

//        case 6:
//            ecgBuffer_gr_ch6.append(frame);
//            break;

//        case 7:
//            ecgBuffer_gr_ch7.append(frame);
//            break;

//        case 8:
//            ecgBuffer_gr_ch8.append(frame);
//            break;

//        case 9:
//            ecgBuffer_gr_ch9.append(frame);
//            break;

//        case 10:
//            ecgBuffer_gr_ch10.append(frame);
//            break;

//        case 11:
//            ecgBuffer_gr_ch11.append(frame);
//            break;

//        }
//    }
//    auto& frame0 = value.ecgSignal ()[0];
//    ecgBuffer_ch0.append(frame0);

//    auto& frame1 = value.ecgSignal ()[1];
//    ecgBuffer_ch1.append(frame1);

//    auto& frame2 = value.ecgSignal ()[2];
//    ecgBuffer_ch2.append(frame2);
}
void IpcAnalogBoards::sendRespData(RepRespResult  value)
{
    Q_EMIT sendRespDataCu(value);

  //  const auto& frame = value.respData ();
   // respBuffer_gr.append(frame);
}

void IpcAnalogBoards::sendRespParamData(RepRespParamResult value)
{
    Q_EMIT sendRespParamDataCu(value);
}

void IpcAnalogBoards::sendRespFlag(RepRespFlag value)
{
    Q_EMIT sendRespFlagCu(value);
}

void IpcAnalogBoards::sendTempData(RepTempResult value)
{
    Q_EMIT sendTempDataCu(value);
}
void IpcAnalogBoards::sendIbp1Data(RepIbp value1)
{
    Q_EMIT sendIBP1DataCu(value1);

   // const auto& frame = value1.ibpData ();
   // ibpBuffer_raw.append(frame);
}
void IpcAnalogBoards::sendIbp2Data(RepIbp value2)
{
    Q_EMIT sendIBP2DataCu(value2);
}
void IpcAnalogBoards::sendIbp3Data(RepIbp value3)
{
    Q_EMIT sendIBP3DataCu(value3);
}
void IpcAnalogBoards::sendIbp4Data(RepIbp value4)
{
    Q_EMIT sendIBP4DataCu(value4);
}
void IpcAnalogBoards::sendCoData(RepCo value)
{
    Q_EMIT sendCODataCu(value);
}
void IpcAnalogBoards::sendRainbowData(RepRainbow value)
{
    Q_EMIT sendRainbowDataCu(value);
}

void IpcAnalogBoards::sendSpO2SignalData(RepSpO2Result value)
{
    Q_EMIT sendSpo2SignalDataCu(value);

//    const auto& frame = value.signalData ();
//    spo2Buffer.append(frame);
}

void IpcAnalogBoards::sendSpO2ParamData(RepSpO2ParamResult value)
{
    Q_EMIT sendSpO2ParamDataCu(value);
}
void IpcAnalogBoards::sendGasData(RepGas value)
{
    Q_EMIT sendGasDataCu(value);
}

void IpcAnalogBoards::sendGasParamData(RepGasParamResult value)
{
    Q_EMIT sendGasParamDataCu (value);
}
void IpcAnalogBoards::sendBfaData(RepBfa value)
{
    Q_EMIT sendBFADataCu(value);
}
