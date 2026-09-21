#include "cu.h"
#include <QDebug>
#include <stdarg.h>


void Cu::getDBDeviceSetting   (RepDeviceSetting value)
{
    srcIpcAnalogBoard.setDeviceSetting(value);
    srcIpcSigProc.setDeviceSetting(value);
    srcIpcUi.setDeviceSetting(value);
    srcIpcNetwork.setDeviceSetting(value);
    srcIpcAlarm.setDeviceSetting(value);
}

void Cu::getDBPatientSetting  (RepPatientSetting value)
{
    srcIpcUi.setPatientSetting(value);
}

void Cu::getDBPatientList(RepPatientList value)
{
    srcIpcUi.setPatientList (value);
}

void Cu::getDBDBCom(RepDBCom value)
{
    srcIpcUi.setDBCom (value);

    if(value.target () == DBCOMTARGET_PatientList_NOACTION){

        srcIpcRecorder.setDBCom (value);
    }
}



