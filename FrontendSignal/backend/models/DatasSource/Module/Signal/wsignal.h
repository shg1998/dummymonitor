#ifndef WSIGNAL_H
#define WSIGNAL_H

#include <QQmlApplicationEngine>
#include <QtCore/QObject>
#include <QtCharts/QAbstractSeries>
#include <QtCharts/QXYSeries>
#include <QtCharts/QScatterSeries>
#include <QQmlPropertyMap>
#include <QDateTime>
#include <QMap>
#include "backend/models/DatasSource/Module/Signal/tsafeBuffer.h"
#include "rep_ipcGlobal_merged.h"
//#include "extra/propertyhelper.h"
#include "eraserline.h"
#include "downsample.h"
#include "pace.h"
#include "enumeration/edevice.h"
#include "enumeration/eecg.h"
#include "enumeration/espo2.h"
#include "enumeration/eresp.h"
#include "enumeration/eibp.h"
#include "enumeration/egas.h"


using namespace EnumDevice;
using namespace EnumECG;
using namespace EnumSPO2;
using namespace EnumRESP;
using namespace EnumIBP;
using namespace EnumGAS;

class  WSignal: public QObject
{
    Q_OBJECT
public:
    explicit  WSignal(QObject *parent = nullptr);
    ~WSignal();



    void resetSignal();
    void sweepCallbackEcg(int value);
    void sweepCallbackSpo2(int value);
    void sweepCallbackResp(int value);
    void sweepCallbackIbp(int value);
    void sweepCallbackIbp2(int value);
    void sweepCallbackGas(int value);

    void gainCallbackResp(int value);


public slots:
    void preciseTimer();
    void startWorker();
    void stopWorker();

    void demo(bool value);

    void layoutChart(
            int cellWidth,
            int chartHeight,
            int curentPage,
            int countSignal,
            int boxHeightSpo2,
            int boxHeightResp,
            int boxHeightGas,
            int boxHeightIbp1,
            int boxHeightIbp2
            );


    void getEcg12LeadResult(QVector<QVector<quint8>> data,int gain,int sweep,bool paceDetect);
    void getEcgResult(QVector<quint8> data,int lead,int gain,int sweep,bool paceDetect);
    void getSpo2Result(QVector<quint8> data);
    void getRespResult(QVector<quint8> data);
    void getIbp1Result(QVector<quint8> data);
    void getIbp2Result(QVector<quint8> data);
    void getGasResult(QVector<quint8> data);

signals:
    void dataReadyEcg12(const QVector<QVector<QPointF>> &data1, const QVector<QVector<QPointF>> &data2,const QVector<QVector<QPointF>> &data3);
    void dataReadyEcg(const QVector<QVector<QPointF>> &data1, const QVector<QVector<QPointF>> &data2,const QVector<QVector<QPointF>>  &data3);
    void dataReadySpo2(const QVector<QPointF> &data1, const QVector<QPointF> &data2);
    void dataReadyResp(const QVector<QPointF> &data1, const QVector<QPointF> &data2);
    void dataReadyIbp(const QVector<QPointF> &data1, const QVector<QPointF> &data2);
    void dataReadyIbp2(const QVector<QPointF> &data1, const QVector<QPointF> &data2);
    void dataReadyGas(const QVector<QPointF> &data1, const QVector<QPointF> &data2);
    void buffSize(int ecg,int spo2,int resp,int ibp1,int ibp2,int gas);


private Q_SLOTS:

    //Ecg 12 lead
    bool updateECG12(QVector<QVector<quint8>> m_ecgDataBuff,int m_downSampleNumberEcg);
    void signalEraserline12Lead(QVector<QVector<quint8>>dara,int gain,int cellWidth,double chartHeight,int countSignal,int m_downSampleNumber);
    void addPoint12Lead(int x,int cellWidth);

    //Ecg
    bool updateECG(QVector<quint8> m_ecgDataBuff,int m_downSampleNumberEcg);

    void signalEraserline(QVector<quint8>dara,int curentlead,int gain,int cellWidth,int currentPage,double chartHeight,int countSignal,int m_downSampleNumber);
    void signalEraserlineCascade(QVector<quint8>dara,int curentlead,int gain,int cellWidth,int currentPage,double chartHeight,int countSignal,int m_downSampleNumber);
    int YScalingEcg(float Y, int NameSignal, int CurrentPage, int TotalHeight, int CountRow,int gain);
    void addPointEcg(int x,int curentlead,int CurrentPage);
    void paceDetect(int i,int j);


    //Spo2
    bool updateSpo2(QVector<quint8> m_spo2DataBuff,int m_downSampleNumberSpo2);
    int  YScalingSpo2(float Y);
    void signalEraserlineSpo2(QVector<quint8>dara,int cellWidth,int currentPage,double chartHeight,int countSignal,int m_downSampleNumber);
    void signalEraserlineSpo2_Sweep12_5(QVector<quint8>dara,int cellWidth,int currentPage,double chartHeight,int countSignal,int m_downSampleNumber);
    void addPointSpo2(int x,int CurrentPage);
    std::pair<qreal, qreal> findBestSpo2(QVector<quint8> arry,int DownSampleNumber);
   // int rowY_Spo2();

    //Resp
    bool updateResp(QVector<quint8> m_RespDataBuff,int m_downSampleNumberResp);

    int  YScalingResp(float Y);
    void signalEraserline(QVector<quint8>dara,int cellWidth,double chartHeight,int countSignal);
    void AddPointResp(int x);
    std::pair<qreal, qreal> findBestResp(QVector<quint8> arry,int DownSampleNumber);
   // int rowYResp();


    //Ibp1
    bool updateIBP1(QVector<quint8> m_Ibp1DataBuff,int m_downSampleNumberIbp1);
    float  YScalingIbp1(float Y);
    void signalEraserlineIBP1(QVector<quint8>dara,int cellWidth,double chartHeight,int countSignal,int m_downSampleNumberIbp);
    void AddPointIBP1(int x);
    std::pair<qreal, qreal> findBestIBP1(QVector<quint8> arry,int DownSampleNumber);
  //  int rowYIbp();


    //Ibp2
    bool updateIBP2(QVector<quint8> m_Ibp2DataBuff,int m_downSampleNumberIbp2);
    float  YScalingIbp2(float Y);
    void signalEraserlineIBP2(QVector<quint8>dara,int cellWidth,double chartHeight,int countSignal,int m_downSampleNumberIbp2);
    void AddPointIBP2(int x);
    std::pair<qreal, qreal> findBestIBP2(QVector<quint8> arry,int DownSampleNumber);
   // int rowYIbp2();



    //Gas
    bool updateGas(QVector<quint8> m_GasDataBuff,int m_downSampleNumberGas);

    int  YScalingGas(float Y);
    void signalEraserlineGas(QVector<quint8>dara,int cellWidth,double chartHeight,int countSignal,int m_downSampleNumberGas);
    void AddPointGas(int x);
    std::pair<qreal, qreal> findBestGas(QVector<quint8> arry,int DownSampleNumber);
   // int rowYGas();


private:
    std::atomic<bool> m_running{false};


    //ECG
    int m_downSampleNumberEcg;
    QVector<QVector<quint8>> m_ecg12DataBuff;
    ThreadSafeBuffer<QVector<quint8>> m_ecgDataBuff;
    QVector<QVector<QPointF>>m_data12Lead;
    // QVector<QPointF> m_dataECG;

    int _curentlead;
    int _gain;
    int _sweepEcg;
    bool _paceDetect;
   // QVector<QPointF> pace_data;
    QVector<QVector<QPointF>> pace_data12;
    int m_countECG;
    qreal MaxY_ecg;
    qreal MinY_ecg;
    qreal delta;
    qreal One_mmV;
    int _bufferSizeECG=0;
    //12
    int _columnMargin;
    int counterLineCascade = 0;

    //Spo2
    ThreadSafeBuffer<QVector<quint8>> m_spo2DataBuff;
    QVector<QPointF> m_dataSpO2;
    int m_downSampleNumberSpo2;
    int m_columnPoint;
    int m_countSpO2;
    float MaxY_spo2;
    int _bufferSizeSpo2=0;
    int _sweepSpo2;

    //Resp
    ThreadSafeBuffer<QVector<quint8>> m_respDataBuff;
    QVector<QPointF> m_dataResp;
    int m_downSampleNumberResp;
    int m_countResp;
    float MaxY_Resp;
    int _bufferSizeResp=0;
    int _gainResp=0;


    //Ibp
    ThreadSafeBuffer<QVector<quint8>>  m_ibp1DataBuff;
    //    QVector<quint16> m_ibp2DataBuff;
    //    QVector<quint16> m_ibp3DataBuff;
    //    QVector<quint16> m_ibp4DataBuff;
    QVector<QPointF> m_DataIbp1;
    int m_downSampleNumberIbp;
    int m_countIbp1;
    qreal MaxY_ibp;
    int _bufferSizeIBP=0;

    //Ibp2
    ThreadSafeBuffer<QVector<quint8>>  m_ibp2DataBuff;
    //    QVector<quint16> m_ibp2DataBuff;
    //    QVector<quint16> m_ibp3DataBuff;
    //    QVector<quint16> m_ibp4DataBuff;
    QVector<QPointF> m_DataIbp2;
    int m_downSampleNumberIbp2;
    int m_countIbp2;
    qreal MaxY_ibp2;
    int _bufferSizeIBP2=0;

    //Gas
    ThreadSafeBuffer<QVector<quint8>>  m_gasDataBuff;
    QVector<QPointF> m_DataGas;
    int m_downSampleNumberGas;
    int m_countGas;
    qreal MaxY_gas;
    int _bufferSizeGAS=0;


    //
    int _cellWidth = 0;
    int _curentPage = 0;
    double _chartHeight = 0;
    int _countSignal = 0;

    int _boxHeightSpo2 = 0;
    int _boxHeightResp = 0;
    int _boxHeightGas = 0;
    int _boxHeightIbp1 = 0;
    int _boxHeightIbp2 = 0;

    bool _demo= false;



};



#endif // WSIGNAL_H
