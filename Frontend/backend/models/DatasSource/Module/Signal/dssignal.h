#ifndef DSSIGNAL_H
#define DSSIGNAL_H

#include <QtCharts/QAbstractSeries>
#include <QtCharts/QChartView>
#include <QtCharts/QXYSeries>
#include <QtCharts/QScatterSeries>
#include "extra/propertyhelper.h"
#include "qdatetime.h"
#include "qqmlpropertymap.h"
#include "rep_ipcGlobal_merged.h"
#include <QObject>
#include "backend/models/DatasSource/Module/Signal/wsignal.h"

#include "enumeration/edevice.h"

using namespace EnumDevice;

QT_CHARTS_USE_NAMESPACE
class DSSignal: public QObject
{
    Q_OBJECT
    QML_PROPERTY_MAP
    //Ecg
    REP_PROPERTY(RepEcgSetting,ecgSetting,EcgSetting,MANUAL_EMIT)
    QML_EMIT(RepEcgSetting,ecgSetting)

    public:
        DSSignal(QObject *parent = nullptr);
    ~DSSignal();

    Q_INVOKABLE void qxySeries(QAbstractSeries *PaceI,
                               QAbstractSeries *PaceII,
                               QAbstractSeries *PaceIII,
                               QAbstractSeries *PaceaVR,
                               QAbstractSeries *PaceaVL,
                               QAbstractSeries *PaceaVF,
                               QAbstractSeries *PaceV1,
                               QAbstractSeries *PaceV2,
                               QAbstractSeries *PaceV3,
                               QAbstractSeries *PaceV4,
                               QAbstractSeries *PaceV5,
                               QAbstractSeries *PaceV6,
                               QAbstractSeries *Graph1,
                               QAbstractSeries *Graph2,
                               QAbstractSeries *Graph3,
                               QAbstractSeries *Graph4,
                               QAbstractSeries *Graph5,
                               QAbstractSeries *Graph6,
                               QAbstractSeries *Graph7,
                               QAbstractSeries *Graph8,
                               QAbstractSeries *Graph9,
                               QAbstractSeries *Graph10,
                               QAbstractSeries *Graph11,
                               QAbstractSeries *Graph12,
                               QAbstractSeries *Graph13,
                               QAbstractSeries *Graph14,
                               QAbstractSeries *Graph15,
                               QAbstractSeries *Graph16,
                               QAbstractSeries *Graph17,
                               QAbstractSeries *Graph18,
                               QAbstractSeries *Graph19,
                               QAbstractSeries *Graph20,
                               QAbstractSeries *Graph21,
                               QAbstractSeries *Graph22,
                               QAbstractSeries *Graph23,
                               QAbstractSeries *Graph24

                               );

    Q_INVOKABLE void startSignal();
    Q_INVOKABLE void stopSignal();
    Q_INVOKABLE void resetSignal();
    Q_INVOKABLE void freeze();

    //ecg
    Q_INVOKABLE void sweepCallbackEcg(int value);
    Q_INVOKABLE int bufferSizeECG();
    int _bufferSizeECG;

    //Spo2
    Q_INVOKABLE void sweepCallbackSpo2(int value);
    Q_INVOKABLE int bufferSizeSpo2();
    Q_INVOKABLE void syncUpdateSpo2(int status);
    int _bufferSizeSpo2;

    //Resp
    Q_INVOKABLE void sweepCallbackResp(int value);
    Q_INVOKABLE void gainCallbackResp(int value);
    Q_INVOKABLE int bufferSizeResp();
    int _bufferSizeResp;

    //Ibp
    Q_INVOKABLE void sweepCallbackIbp(int value);
    Q_INVOKABLE int bufferSizeIBP();
    int _bufferSizeIBP;

    //Gas
    Q_INVOKABLE void sweepCallbackGas(int value);
    Q_INVOKABLE void isGas(bool value);
    bool _isGas=false;
    Q_INVOKABLE int bufferSizeGAS();
    int _bufferSizeGAS;

    Q_INVOKABLE void demoCallback(bool value);



signals:
    void startWorker();
    void stopWorker();

    void sresetSignal();
    void sweepEcg(int value);
    void sweepSpo2(int value);
    void sweepResp(int value);
    void sweepIbp(int value);
    void sweepGas(int value);

    void gainResp(int value);

    void calculateLayoutChart(int cellWidth,double chartHeight,int curentPage,int countSignal,double chartHeightIbp);

    void ecg12LeadResult (QVector<QVector<quint8>> value,int gain,int sweep,bool paceDetect);
    void ecgResult (QVector<quint8> value,int lead,int gain,int sweep,bool paceDetect);
    void spo2Result(QVector<quint8> value);
    void respResult(QVector<quint8> value);
    void ibp1Result(QVector<quint8> value);
    void gasResult(QVector<quint8> value);

    void demo(bool value);



public slots:
    //
    void getEcgSignalResult(RepEcgResult data);
    void getSpo2SignalResult(RepSpO2Result data);
    void getRespSignalResult(RepRespResult data);
    void getIbp1SignalResult(RepIbpResult data);
    void getIbp2SignalResult(RepIbpResult data);
    void getIbp3SignalResult(RepIbpResult data);
    void getIbp4SignalResult(RepIbpResult data);
    void getGasSignalResult(RepGasResult data);

    void buffSize(int ecg,int spo2,int resp,int ibp,int gas);

private slots:
    void handleDataReadyEcg12(const QVector<QVector<QPointF>> &data1, const QVector<QVector<QPointF>> &data2,const QVector<QVector<QPointF>> &data3);
    void handleDataReadyEcg(const QVector<QVector<QPointF>> &data1, const QVector<QVector<QPointF>> &data2,const QVector<QVector<QPointF>> &data3);
    void handleDataReadySpo2(const QVector<QPointF> &data1, const QVector<QPointF> &data2);
    void handleDataReadyResp(const QVector<QPointF> &data1, const QVector<QPointF> &data2);
    void handleDataReadyIbp(const QVector<QPointF> &data1, const QVector<QPointF> &data2);
    void handleDataReadyGas(const QVector<QPointF> &data1, const QVector<QPointF> &data2);
    void resetChart();

private:
    QThread m_workerThread;
    WSignal *m_worker;
    bool m_running{false};
    QElapsedTimer debounceTimer;
    bool m_freeze{false};
    int refreshRate=19;

    QVector<quint8> m_ecgDataBuff;
    QVector<quint8> m_spo2DataBuff;
    QVector<quint8> m_respDataBuff;
    QVector<quint8>  m_ibp1DataBuff;


    QPointer<QXYSeries> xySeries1;
    QPointer<QXYSeries> xySeries2;
    QPointer<QXYSeries> xySeries3;
    QPointer<QXYSeries> xySeries4;
    QPointer<QXYSeries> xySeries5;
    QPointer<QXYSeries> xySeries6;
    QPointer<QXYSeries> xySeries7;
    QPointer<QXYSeries> xySeries8;
    QPointer<QXYSeries> xySeries9;
    QPointer<QXYSeries> xySeries10;
    QPointer<QXYSeries> xySeries11;
    QPointer<QXYSeries> xySeries12;
    QPointer<QXYSeries> xySeries13;
    QPointer<QXYSeries> xySeries14;
    QPointer<QXYSeries> xySeries15;
    QPointer<QXYSeries> xySeries16;
    QPointer<QXYSeries> xySeries17;
    QPointer<QXYSeries> xySeries18;
    QPointer<QXYSeries> xySeries19;
    QPointer<QXYSeries> xySeries20;
    QPointer<QXYSeries> xySeries21;
    QPointer<QXYSeries> xySeries22;
    QPointer<QXYSeries> xySeries23;
    QPointer<QXYSeries> xySeries24;

    QPointer<QScatterSeries> paceI;
    QPointer<QScatterSeries> paceII;
    QPointer<QScatterSeries> paceIII;
    QPointer<QScatterSeries> paceaVR;
    QPointer<QScatterSeries> paceaVL;
    QPointer<QScatterSeries> paceaVF;
    QPointer<QScatterSeries> paceV1;
    QPointer<QScatterSeries> paceV2;
    QPointer<QScatterSeries> paceV3;
    QPointer<QScatterSeries> paceV4;
    QPointer<QScatterSeries> paceV5;
    QPointer<QScatterSeries> paceV6;


};

#endif // DSSIGNAL_H
