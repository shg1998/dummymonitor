#include "cu.h"
#include <QDebug>
#include <stdarg.h>

void Cu::getAnalogBoardDeviceData(RepDeviceSetting value)
{
    srcIpcUi.setDeviceSetting(value);
    srcIpcSigProc.setDeviceSetting(value);
    srcIpcDB.setDeviceSetting(value);
    srcIpcNetwork.setDeviceSetting(value);
    srcIpcAlarm.setDeviceSetting(value);
    srcIpcRecorder.setDeviceSetting(value);
}
void Cu::getAnalogBoardNibpRtcpData(RepNibpRtcpResult value)
{
    srcIpcUi.setNibpRtcpResult(value);
    srcIpcNetwork.setNibpRtcpResult(value);
}
void Cu::getAnalogBoardNibpData(RepNibpResult value)
{
    srcIpcUi.setNibpResult(value);
    srcIpcAlarm.setNibpResult(value);
    srcIpcNetwork.setNibpResult(value);
    srcIpcRecorder.setNibpResult(value);
    srcIpcDB.setNibpResult(value);
}

void Cu::getAnalogBoardNibpSetting(RepNibpSetting value)
{
    srcIpcUi.setNibpSetting (value);
}

void Cu::getAnalogBoardEcgFlag(RepEcgFlag value)
{
    srcIpcAlarm.setEcgFlag(value);
    srcIpcSigProc.setEcgFlag(value);
    srcIpcUi.setEcgFlag(value);
    srcIpcUiS.setEcgFlag (value);
}

void Cu::getAnalogBoardRawEcgIIData(RepEcgRawChosen value)
{
    srcIpcSigProc.setRawEcgRawChosen (value);
    srcIpcDB.setRawEcgRawChosen (value);    // raw ECG for alarm snapshots (CSV)
}

void Cu::getAnalogBoardRawEcgData(RepEcgRaw value)
{
    srcIpcSigProc.setRawEcgData(value);
}

void Cu::getAnalogBoardEcgData(RepEcgResult value)
{

    srcIpcUiS.setEcgResult(value);
    srcIpcNetwork.setEcgResult(value);
    srcIpcRecorder.setEcgResult(value);
    srcIpcDB.setEcgResult(value);

}

void Cu::getAnalogBoardRespData(RepRespResult value)
{
    //  srcIpcSigProc.setRespData(value);
    //  srcIpcUi.setRespResult(value);
    srcIpcUiS.setRespResult(value);
    srcIpcNetwork.setRespResult(value);
    //  srcIpcAlarm.setRespResult(value);
    srcIpcRecorder.setRespResult(value);
    srcIpcDB.setRespResult(value);


}

void Cu::getAnalogBoardRespParamData(RepRespParamResult value)
{

    srcIpcUi.setRespParamResult(value);
    srcIpcNetwork.setRespParamResult(value);
    srcIpcAlarm.setRespParamResult(value);
    srcIpcRecorder.setRespParamResult(value);
    srcIpcDB.setRespParamResult(value);
}

void Cu::getAnalogBoardRespFlag(RepRespFlag value)
{
    srcIpcAlarm.setRespFlag(value);
    srcIpcUiS.setRespFlag (value);
}

void Cu::getAnalogBoardTempData(RepTempResult value)
{
    srcIpcUi.setTempResult(value);
    srcIpcAlarm.setTempResult(value);
    srcIpcNetwork.setTempResult(value);
    srcIpcRecorder.setTempResult(value);
    srcIpcDB.setTempResult(value);
}

void Cu::getAnalogBoardIBP1Data(RepIbp value1)
{
    srcIpcSigProc.setIbp1Data(value1);

}

void Cu::getAnalogBoardIBP2Data(RepIbp value2)
{
    srcIpcSigProc.setIbp2Data(value2);
}

void Cu::getAnalogBoardIBP3Data(RepIbp value3)
{
    srcIpcSigProc.setIbp3Data(value3);
}

void Cu::getAnalogBoardIBP4Data(RepIbp value4)
{
    srcIpcSigProc.setIbp4Data(value4);
}

void Cu::getAnalogBoardCOData(RepCo value)
{
    srcIpcSigProc.setCoData(value);
}

void Cu::getAnalogBoardRainbowData(RepRainbow value)
{
    srcIpcAlarm.setRainbowData(value);
    srcIpcUiS.setRainbow (value);
}

void Cu::getSigProcSpo2SignalData(RepSpO2Result value)
{
    if (value.beat())
        {
//            qInfo()
//                << "[CU][SPO2_BEAT]"
//                << "timestamp=" << value.timestamp()
//                << "counter=" << value.counter()
//                << "sampleCount=" << value.signalData().size() << "\n\n";
            publishHeartBeat(value.timestamp(),
                             EnumECG::ECG_SOURCE_SPO2);
    }
    srcIpcUiS.setSpO2Result(value);
    srcIpcNetwork.setSpO2Result(value);
    srcIpcRecorder.setSpO2Result(value);
    srcIpcDB.setSpO2Result(value);
}
void Cu::getSigProcSpO2ParamData(RepSpO2ParamResult value)
{
    srcIpcPrph.setSpO2ParamResult(value);

    srcIpcUi.setSpO2ParamResult(value);
    srcIpcNetwork.setSpO2ParamResult(value);
    srcIpcRecorder.setSpO2ParamResult(value);
    srcIpcDB.setSpO2ParamResult(value);
}
void Cu::getAnalogBoardGasData(RepGas value)
{
    srcIpcSigProc.setGasData(value);
}

void Cu::getAnalogBoardGasParamData(RepGasParamResult value)
{

    srcIpcSigProc.setGasParamData (value);
    srcIpcAlarm.setGasParamData (value);
}

void Cu::getAnalogBoardBFAData(RepBfa value)
{
    srcIpcSigProc.setBfaData(value);
    srcIpcAlarm.setBfaData(value);
}

