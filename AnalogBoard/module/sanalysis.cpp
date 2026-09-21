//#include "sanalysis.h"

//SAnalysis::SAnalysis()
//{

//}

//QVector<QVector<ECG_DATA_TYPE>> SAnalysis::EcgDownsample(QVector<QVector<ECG_DATA_TYPE>> arry,int sweep)
//{
//    qDebug()<<sweep;
//    QVector<QVector<ECG_DATA_TYPE>> myData;
//    myData.resize(12);

//    switch (sweep) {
//    case ECG_SWEEP_12_5://8 -> 2

//        for(quint8 i=0;i< arry.length();i++){
//            QVector<ECG_DATA_TYPE> Data;
//            if(!arry[i].isEmpty())
//                Data.append (findBest(arry[i]));

//            myData[i].append(Data);
//        }
//        return myData;

//        break;
//    case ECG_SWEEP_25://8 -> 4

//        for(quint8 i=0;i< arry.length();i++){
//            QVector<ECG_DATA_TYPE> Data;
//            if(!arry[i].isEmpty())
//                Data.append (findBest(arry[i]));

//            myData[i].append(Data);
//        }
//        return myData;


//        break;
//    case ECG_SWEEP_50://8 -> 8

//        return arry;

//        break;

//    }



//}

//QVector<quint8> SAnalysis::RespDownsample(QVector<quint8> arry)
//{
//    QVector<ECG_DATA_TYPE> myData;
//    myData.append (findBest(arry));
//    return myData;
//}

//QVector<quint16> SAnalysis::IbpDownsample(QVector<quint16> arry)
//{
//    QVector<IBP_DATA_TYPE> myData;
//    myData.append (findBest(arry));
//    return myData;
//}
