#ifndef SANALYSIS_H
#define SANALYSIS_H
#include<qchar.h>

#include "rep_ipcGlobal_merged.h"

#include "enumeration/eecg.h"

using namespace EnumECG;

class SAnalysis
{
public:
    SAnalysis();
    QVector<QVector<ECG_DATA_TYPE>> EcgDownsample(QVector<QVector<ECG_DATA_TYPE>> arry,int sweep);
    QVector<RESP_DATA_TYPE> RespDownsample(QVector<RESP_DATA_TYPE> arry);
    QVector<IBP_DATA_TYPE> IbpDownsample(QVector<IBP_DATA_TYPE> arry);
};





#endif // SANALYSIS_H
