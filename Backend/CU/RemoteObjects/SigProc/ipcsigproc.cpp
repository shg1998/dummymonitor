#include "ipcsigproc.h"

IpcSigProc::IpcSigProc(QObject *parent) : IpcSigProcSimpleSource(parent)
{

}

//destructor
IpcSigProc::~IpcSigProc()
{

}

void IpcSigProc::sendDeviceSetting(RepDeviceSetting value)
{
    Q_EMIT sendDeviceSettingCu(value);
}

void IpcSigProc::sendNibpData(RepNibpResult value)
{
    Q_EMIT sendNibpDataCu(value);
}
//void IpcSigProc::sendEcgSignalData(RepEcgResult value)
//{
//    //qDebug() << "sigProc => sendEcgData()";
//    Q_EMIT sendEcgDataCu(value);
//}

void IpcSigProc::sendEcgParamData(RepEcgParamResult value)
{
    Q_EMIT sendEcgParamDataCu(value);
}
void IpcSigProc::sendRespData(RepRespResult value)
{
    Q_EMIT sendRespDataCu(value);
}

//void IpcSigProc::sendHRData(RepHRParameter value)
//{
//    Q_EMIT sendHRDataCu(value);
//}

//void IpcSigProc::sendRrData(RepRrParameter value)
//{
//    Q_EMIT sendRRDataCu(value);
//}

//void IpcSigProc::sendTempData(RepTemp value)
//{
//    Q_EMIT sendTempDataCu(value);
//}

void IpcSigProc::sendIbp1Data(RepIbpSignalResult value1)
{
    Q_EMIT sendIBP1SignalDataCu(value1);
}

void IpcSigProc::sendIbp2Data(RepIbpSignalResult value2)
{
    Q_EMIT sendIBP2SignalDataCu(value2);
}

void IpcSigProc::sendIbp3Data(RepIbpSignalResult value3)
{
    Q_EMIT sendIBP3SignalDataCu(value3);
}

void IpcSigProc::sendIbp4Data(RepIbpSignalResult value4)
{
    Q_EMIT sendIBP4SignalDataCu(value4);
}

void IpcSigProc::sendIbp1ParamData(RepIbpParamResult value)
{
    Q_EMIT sendIBP1ParamDataCu(value);
}

void IpcSigProc::sendIbp2ParamData(RepIbpParamResult value)
{
    Q_EMIT sendIBP2ParamDataCu(value);
}

void IpcSigProc::sendIbp3ParamData(RepIbpParamResult value)
{
    Q_EMIT sendIBP3ParamDataCu(value);
}

void IpcSigProc::sendIbp4ParamData(RepIbpParamResult value)
{
    Q_EMIT sendIBP4ParamDataCu(value);
}



void IpcSigProc::sendCoData(RepCo value)
{
    Q_EMIT sendCODataCu(value);
}

//void IpcSigProc::sendSpO2SignalData(RepSpO2Result value)
//{
//    // qDebug() << "sigProc => SpO2SignalData() " << value.SignalData ();
//    Q_EMIT sendSpo2SignalDataCu(value);
//}

//void IpcSigProc::sendSpO2ParamData(RepSpO2ParamResult value)
//{
//    Q_EMIT sendSpO2ParamDataCu(value);
//}

void IpcSigProc::sendGasData(RepGasResult value)
{
    Q_EMIT sendGasDataCu(value);
}

void IpcSigProc::sendGasParamData(RepGasParamResult value)
{
    Q_EMIT sendGasParamDataCu (value);
}

void IpcSigProc::sendBfaData(RepBfa value)
{
    Q_EMIT sendBFADataCu(value);
}
