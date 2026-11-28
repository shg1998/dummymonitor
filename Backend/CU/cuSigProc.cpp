#include "cu.h"
#include <QDebug>
#include <stdarg.h>

void Cu::getSigProcDeviceData(RepDeviceSetting value)
{
    srcIpcAnalogBoard.setDeviceSetting(value);
    srcIpcUi.setDeviceSetting(value);
    srcIpcDB.setDeviceSetting(value);
    srcIpcNetwork.setDeviceSetting(value);
    srcIpcAlarm.setDeviceSetting(value);
    srcIpcRecorder.setDeviceSetting(value);
}

void Cu::getSigProcNibpData(RepNibpResult value)
{
    //  srcIpcUi.setNibpResult(value);
}

void Cu::getSigProcEcgData(RepEcgResult value)
{
    //  srcIpcUi.setEcgResult(value);
}

void Cu::getSigProcEcgParamData(RepEcgParamResult value)
{
    if (value.beatSet())
            publishHeartBeat(value.timestamp(), EnumECG::ECG_SOURCE_ECG);

    srcIpcUi.setEcgParamResult(value);
    srcIpcAlarm.setEcgParamResult(value);
    srcIpcNetwork.setEcgParamResult(value);
    srcIpcRecorder.setEcgParamResult(value);
    srcIpcDB.setEcgParamResult(value);
    srcIpcPrph.setEcgParamResult(value);
    srcIpcUiS.setEcgParamResult(value);
}

void Cu::getSigProcRespData(RepRespResult value)
{
    //  srcIpcUi.setRespResult(value);
    //  srcIpcUiS.setRespResult(value);
    //  srcIpcNetwork.setRespResult(value);
    //  srcIpcAlarm.setRespResult(value);
    // srcIpcRecorder.setRespResult(value);
    // srcIpcDB.setRespResult(value);


}

void Cu::getSigProcTempData(RepTempResult value)
{
    // srcIpcUi.setTempResult(value);
    //  srcIpcNetwork.setTempResult(value);
    //  srcIpcAlarm.setTempResult(value);
}

void Cu::getSigProcCOData(RepCo value)
{
    srcIpcUi.setCo(value);
}

//void Cu::getSigProcSpo2SignalData(RepSpO2Result value)
//{
//    srcIpcUiS.setSpO2Result(value);
//    srcIpcNetwork.setSpO2Result(value);
//    srcIpcRecorder.setSpO2Result(value);
//    srcIpcDB.setSpO2Result(value);
//}

//void Cu::getSigProcSpO2ParamData(RepSpO2ParamResult value)
//{
//    srcIpcUi.setSpO2ParamResult(value);
//    srcIpcNetwork.setSpO2ParamResult(value);
//    srcIpcRecorder.setSpO2ParamResult(value);
//    srcIpcDB.setSpO2ParamResult(value);
//}

void Cu::getSigProcIBP1SignalData(RepIbpSignalResult value)
{
    srcIpcUiS.setIbp1Result(value);
    srcIpcNetwork.setIbp1Signal(value);
    srcIpcRecorder.setIbp1Result(value);
    srcIpcDB.setIbp1Result(value);
}

void Cu::getSigProcIBP2SignalData(RepIbpSignalResult value)
{
    srcIpcUiS.setIbp2Result(value);
    srcIpcNetwork.setIbp2Signal(value);
    srcIpcRecorder.setIbp2Result(value);
}

void Cu::getSigProcIBP3SignalData(RepIbpSignalResult value)
{
    srcIpcUiS.setIbp3Result(value);
}

void Cu::getSigProcIBP4SignalData(RepIbpSignalResult value)
{
    srcIpcUiS.setIbp4Result(value);
}

void Cu::getSigProcIBP1ParamData(RepIbpParamResult value)
{
    if (value.beatSet())
            publishHeartBeat(value.timestamp(), EnumECG::ECG_SOURCE_IBP1);

    srcIpcUi.setIbp1Result(value);
    srcIpcNetwork.setIbp1Result(value);   // Central (SMN)
    srcIpcAlarm.setIbp1Result(value);
    srcIpcRecorder.setIbp2ParamResult(value);
    srcIpcUiS.setIbp1ParamResult (value);
    srcIpcPrph.setIbp1ParamResult(value);
}

void Cu::getSigProcIBP2ParamData(RepIbpParamResult value)
{
    if (value.beatSet())
           publishHeartBeat(value.timestamp(), EnumECG::ECG_SOURCE_IBP2);

    srcIpcUi.setIbp2Result(value);
    srcIpcNetwork.setIbp2Result(value);   // Central (SMN)
    srcIpcAlarm.setIbp2Result(value);
    srcIpcRecorder.setIbp2ParamResult(value);
    srcIpcUiS.setIbp2ParamResult (value);
    srcIpcPrph.setIbp2ParamResult(value);

}

void Cu::getSigProcIBP3ParamData(RepIbpParamResult value)
{
    if (value.beatSet())
            publishHeartBeat(value.timestamp(), EnumECG::ECG_SOURCE_IBP3);

    srcIpcUi.setIbp3Result(value);
    srcIpcNetwork.setIbp3Result(value);   // Central (SMN)
    srcIpcAlarm.setIbp3Result(value);
}

void Cu::getSigProcIBP4ParamData(RepIbpParamResult value)
{
    if (value.beatSet())
           publishHeartBeat(value.timestamp(), EnumECG::ECG_SOURCE_IBP4);

    srcIpcUi.setIbp4Result(value);
    srcIpcNetwork.setIbp4Result(value);   // Central (SMN)
    srcIpcAlarm.setIbp3Result(value);
}

void Cu::getSigProcGasData(RepGasResult value)
{
    srcIpcUiS.setGasData (value);
    srcIpcNetwork.setGasResult (value);
    srcIpcDB.setGasResult(value);
    srcIpcRecorder.setGasData (value);
}

void Cu::getSigProcGasParamData(RepGasParamResult value)
{
    srcIpcUi.setGasParamData (value);
    srcIpcNetwork.setGasParamResult (value);
    srcIpcDB.setGasParamResult(value);
    srcIpcRecorder.setGasParamData (value);
    srcIpcUiS.setGasParamData (value);
}

void Cu::getSigProcBFAData(RepBfa value)
{
    srcIpcUi.setBfaData(value);
}


