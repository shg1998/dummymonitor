#include "dssignal.h"


DSSignal::DSSignal(QObject *parent):
    QObject(parent)
{
    m_worker = new WSignal();
    m_worker->moveToThread(&m_workerThread);
    refreshRate = 19;




    connect(&m_workerThread, &QThread::finished, m_worker, &QObject::deleteLater);
    connect(this, &DSSignal::startWorker, m_worker, &WSignal::startWorker);
    connect(this, &DSSignal::stopWorker, m_worker, &WSignal::stopWorker);

    connect(&m_workerThread, &QThread::started, [this]() {
        QTimer *timer = new QTimer;
        timer->setTimerType(Qt::PreciseTimer);
        timer->moveToThread(&m_workerThread);


        connect(timer, &QTimer::timeout, m_worker, &WSignal::preciseTimer);

        timer->start(refreshRate); // هر 19 میلی‌ثانیه
    });

    connect(this, &DSSignal::calculateLayoutChart,  m_worker, &WSignal::layoutChart,Qt::QueuedConnection);
    //  connect(this, &DSSignal::sqxySeries,  m_worker, &WSignal::qxySeries,Qt::QueuedConnection);
    connect(this, &DSSignal::sresetSignal,  m_worker, &WSignal::resetSignal,Qt::QueuedConnection);


    connect(this, &DSSignal::ecg12LeadResult,  m_worker, &WSignal::getEcg12LeadResult,Qt::QueuedConnection);
    connect(this, &DSSignal::ecgResult,  m_worker, &WSignal::getEcgResult,Qt::QueuedConnection);
    connect(this, &DSSignal::spo2Result, m_worker, &WSignal::getSpo2Result,Qt::QueuedConnection);
    connect(this, &DSSignal::respResult, m_worker, &WSignal::getRespResult,Qt::QueuedConnection);
    connect(this, &DSSignal::ibp1Result, m_worker, &WSignal::getIbp1Result,Qt::QueuedConnection);
    connect(this, &DSSignal::gasResult,  m_worker, &WSignal::getGasResult,Qt::QueuedConnection);

    connect(this, &DSSignal::sweepEcg,  m_worker, &WSignal::sweepCallbackEcg);
    connect(this, &DSSignal::sweepSpo2,  m_worker, &WSignal::sweepCallbackSpo2);
    connect(this, &DSSignal::sweepResp,  m_worker, &WSignal::sweepCallbackResp);
    connect(this, &DSSignal::sweepIbp,  m_worker, &WSignal::sweepCallbackIbp);
    connect(this, &DSSignal::sweepGas,  m_worker, &WSignal::sweepCallbackGas);
    connect(this, &DSSignal::gainResp,  m_worker, &WSignal::gainCallbackResp);
    connect(this, &DSSignal::demo,  m_worker, &WSignal::demo);

    connect(m_worker, &WSignal::dataReadyEcg12, this, &DSSignal::handleDataReadyEcg12, Qt::QueuedConnection);
    connect(m_worker, &WSignal::dataReadyEcg, this, &DSSignal::handleDataReadyEcg, Qt::QueuedConnection);
    connect(m_worker, &WSignal::dataReadySpo2, this, &DSSignal::handleDataReadySpo2, Qt::QueuedConnection);
    connect(m_worker, &WSignal::dataReadyResp, this, &DSSignal::handleDataReadyResp, Qt::QueuedConnection);
    connect(m_worker, &WSignal::dataReadyIbp, this, &DSSignal::handleDataReadyIbp, Qt::QueuedConnection);
    connect(m_worker, &WSignal::dataReadyGas, this, &DSSignal::handleDataReadyGas, Qt::QueuedConnection);
    connect(m_worker, &WSignal::buffSize, this, &DSSignal::buffSize, Qt::QueuedConnection);

    m_running = true;

}

DSSignal::~DSSignal()
{
    m_workerThread.quit();
    m_workerThread.wait();

}

void DSSignal::qxySeries(
        QAbstractSeries *PaceI,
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
        QAbstractSeries *Graph24)
{

    xySeries1 = qobject_cast<QXYSeries *>(Graph1);
    xySeries2 = qobject_cast<QXYSeries *>(Graph2);
    xySeries3 = qobject_cast<QXYSeries *>(Graph3);
    xySeries4 = qobject_cast<QXYSeries *>(Graph4);
    xySeries5 = qobject_cast<QXYSeries *>(Graph5);
    xySeries6 = qobject_cast<QXYSeries *>(Graph6);
    xySeries7 = qobject_cast<QXYSeries *>(Graph7);
    xySeries8 = qobject_cast<QXYSeries *>(Graph8);
    xySeries9 = qobject_cast<QXYSeries *>(Graph9);
    xySeries10 = qobject_cast<QXYSeries *>(Graph10);
    xySeries11 = qobject_cast<QXYSeries *>(Graph11);
    xySeries12 = qobject_cast<QXYSeries *>(Graph12);
    xySeries13 = qobject_cast<QXYSeries *>(Graph13);
    xySeries14 = qobject_cast<QXYSeries *>(Graph14);
    xySeries15 = qobject_cast<QXYSeries *>(Graph15);
    xySeries16 = qobject_cast<QXYSeries *>(Graph16);
    xySeries17 = qobject_cast<QXYSeries *>(Graph17);
    xySeries18 = qobject_cast<QXYSeries *>(Graph18);
    xySeries19 = qobject_cast<QXYSeries *>(Graph19);
    xySeries20 = qobject_cast<QXYSeries *>(Graph20);
    xySeries21 = qobject_cast<QXYSeries *>(Graph21);
    xySeries22 = qobject_cast<QXYSeries *>(Graph22);
    xySeries23 = qobject_cast<QXYSeries *>(Graph23);
    xySeries24 = qobject_cast<QXYSeries *>(Graph24);

    paceI =   qobject_cast<QScatterSeries  *>(PaceI);
    paceII =  qobject_cast<QScatterSeries *>(PaceII);
    paceIII = qobject_cast<QScatterSeries *>(PaceIII);
    paceaVR = qobject_cast<QScatterSeries *>(PaceaVR);
    paceaVL = qobject_cast<QScatterSeries *>(PaceaVL);
    paceaVF = qobject_cast<QScatterSeries *>(PaceaVF);
    paceV1 = qobject_cast<QScatterSeries *>(PaceV1);
    paceV2 = qobject_cast<QScatterSeries *>(PaceV2);
    paceV3 = qobject_cast<QScatterSeries *>(PaceV3);
    paceV4 = qobject_cast<QScatterSeries *>(PaceV4);
    paceV5 = qobject_cast<QScatterSeries *>(PaceV5);
    paceV6 = qobject_cast<QScatterSeries *>(PaceV6);

    if (!xySeries1 || !xySeries2) {
        qWarning() << "Invalid series passed.";
    }
}

void DSSignal::startSignal()
{
    QTimer::singleShot(4000, this, [=]() {
        m_workerThread.start();
        m_workerThread.setPriority(QThread::HighPriority);
        emit startWorker();
    });
}

void DSSignal::stopSignal()
{
    emit stopWorker();
}

void DSSignal::resetSignal()
{
    emit sresetSignal();
    QTimer::singleShot(refreshRate, this, SLOT(resetChart()));

}

void DSSignal::freeze()
{
    if (std::exchange(m_freeze, !m_freeze))
        emit startWorker();
    else
        emit stopWorker();

}

int DSSignal::bufferSizeECG()
{
    return _bufferSizeECG;
}
void DSSignal::sweepCallbackEcg(int value)
{
    emit sweepEcg(value);

}
void DSSignal::sweepCallbackSpo2(int value)
{
    emit sweepSpo2(value);
}
void DSSignal::sweepCallbackResp(int value)
{
    emit sweepResp(value);
}

void DSSignal::gainCallbackResp(int value)
{
    emit gainResp(value);
}
void DSSignal::sweepCallbackIbp(int value)
{
    emit sweepIbp(value);
}
int DSSignal::bufferSizeSpo2()
{
    return _bufferSizeSpo2;
}

void DSSignal::syncUpdateSpo2(int status)
{

}

int DSSignal::bufferSizeResp()
{
    return _bufferSizeResp;

}

int DSSignal::bufferSizeIBP()
{
    return _bufferSizeIBP;
}

void DSSignal::sweepCallbackGas(int value)
{
    emit sweepGas (value);
}

void DSSignal::isGas(bool value)
{
    _isGas = value;
    resetSignal();
}

int DSSignal::bufferSizeGAS()
{
    return _bufferSizeGAS;
}

void DSSignal::demoCallback(bool value)
{
    emit demo (value);
}

void DSSignal::getEcgSignalResult(RepEcgResult value)
{

    if(value.timestamp() > 0){

        if (properties["currentPage"].toInt() == CURRENT_PAGE_ECGFULLSCREEN) {

            if (!value.ecgSignal().at(ECG_LEAD_I).isEmpty() || !value.ecgSignal().at(ECG_LEAD_V2).isEmpty ()){
                emit ecg12LeadResult(value.ecgSignal(),ecgSetting().gain(),ecgSetting().sweep (),ecgSetting().paceDetect ());
            }

        }else

            if (value.ecgSignal().at(ecgSetting().lead()).size() > 1) {

                emit  ecgResult(value.ecgSignal().at(ecgSetting().lead()),ecgSetting().lead(),ecgSetting().gain(),ecgSetting().sweep (),ecgSetting().paceDetect ());
            }

    }
    emit calculateLayoutChart(
                properties["cellWidth"].toInt(),
            properties["chartHeight"].toInt(),
            properties["currentPage"].toInt(),
            properties["countSignal"].toInt(),
            properties["chartHeightIBP"].toInt()
            );


}

void DSSignal::getSpo2SignalResult(RepSpO2Result value)
{
    if(!value.signalData().isEmpty()){
        if(properties["currentPage"].toInt() != CURRENT_PAGE_ECGFULLSCREEN){

            emit  spo2Result(value.signalData());
        }
    }

}

void DSSignal::getRespSignalResult(RepRespResult value)
{
    if(!value.respData().isEmpty () && !_isGas){
        if(properties["currentPage"].toInt() != CURRENT_PAGE_ECGFULLSCREEN){

            emit  respResult(value.respData());
        }

    }

}

void DSSignal::getIbp1SignalResult(RepIbpResult value)
{
    if (!value.signalData().isEmpty()) {
        if (properties["currentPage"].toInt() != CURRENT_PAGE_ECGFULLSCREEN){

            emit  ibp1Result(value.signalData());
        }
    }

}

void DSSignal::getIbp2SignalResult(RepIbpResult data)
{

}

void DSSignal::getIbp3SignalResult(RepIbpResult data)
{

}

void DSSignal::getIbp4SignalResult(RepIbpResult data)
{

}

void DSSignal::getGasSignalResult(RepGasResult data)
{

    // qDebug()<<"gas signal";
    if(!data.Data ().isEmpty () && _isGas){
        if(properties["currentPage"].toInt() != CURRENT_PAGE_ECGFULLSCREEN){
            emit  gasResult(data.Data ());
        }

    }

}

void DSSignal::buffSize(int ecg, int spo2, int resp, int ibp,int gas)
{
    _bufferSizeECG = ecg;
    _bufferSizeSpo2 = spo2;
    _bufferSizeResp=resp;
    _bufferSizeIBP=ibp;
    _bufferSizeGAS=gas;

}

void DSSignal::handleDataReadyEcg12(const QVector<QVector<QPointF> > &data1, const QVector<QVector<QPointF> > &data2, const QVector<QVector<QPointF> > &data3)
{
    if (m_running && xySeries1 && xySeries2 && paceI &&
            xySeries3 && xySeries4 && paceII &&
            xySeries5 && xySeries6 && paceIII &&
            xySeries7 && xySeries8 && paceaVF &&
            xySeries9 && xySeries10 && paceaVL &&
            xySeries11 && xySeries12 && paceaVR &&
            xySeries13 && xySeries14 && paceV1 &&
            xySeries15 && xySeries16 && paceV2 &&
            xySeries17 && xySeries18 && paceV3 &&
            xySeries19 && xySeries20 && paceV4 &&
            xySeries21 && xySeries22 && paceV5 &&
            xySeries23 && xySeries24 && paceV6) {

        QMetaObject::invokeMethod(this, [this, data1, data2,data3]() {
            xySeries1->replace(data1[ECG_LEAD_I]);
            xySeries2->replace(data2[ECG_LEAD_I]);
            paceI->replace(data3[ECG_LEAD_I]);
            xySeries3->replace(data1[ECG_LEAD_II]);
            xySeries4->replace(data2[ECG_LEAD_II]);
            paceII->replace(data3[ECG_LEAD_II]);
            xySeries5->replace(data1[ECG_LEAD_III]);
            xySeries6->replace(data2[ECG_LEAD_III]);
            paceIII->replace(data3[ECG_LEAD_III]);
            xySeries7->replace(data1[ECG_LEAD_aVR]);
            xySeries8->replace(data2[ECG_LEAD_aVR]);
            paceaVR->replace(data3[ECG_LEAD_aVR]);
            xySeries9->replace(data1[ECG_LEAD_aVL]);
            xySeries10->replace(data2[ECG_LEAD_aVL]);
            paceaVL->replace(data3[ECG_LEAD_aVL]);
            xySeries11->replace(data1[ECG_LEAD_aVF]);
            xySeries12->replace(data2[ECG_LEAD_aVF]);
            paceaVF->replace(data3[ECG_LEAD_aVF]);
            xySeries13->replace(data1[ECG_LEAD_V1]);
            xySeries14->replace(data2[ECG_LEAD_V1]);
            paceV1->replace(data3[ECG_LEAD_V1]);
            xySeries15->replace(data1[ECG_LEAD_V2]);
            xySeries16->replace(data2[ECG_LEAD_V2]);
            paceV2->replace(data3[ECG_LEAD_V2]);
            xySeries17->replace(data1[ECG_LEAD_V3]);
            xySeries18->replace(data2[ECG_LEAD_V3]);
            paceV3->replace(data3[ECG_LEAD_V3]);
            xySeries19->replace(data1[ECG_LEAD_V4]);
            xySeries20->replace(data2[ECG_LEAD_V4]);
            paceV4->replace(data3[ECG_LEAD_V4]);
            xySeries21->replace(data1[ECG_LEAD_V5]);
            xySeries22->replace(data2[ECG_LEAD_V5]);
            paceV5->replace(data3[ECG_LEAD_V5]);
            xySeries23->replace(data1[ECG_LEAD_V6]);
            xySeries24->replace(data2[ECG_LEAD_V6]);
            paceV6->replace(data3[ECG_LEAD_V6]);
        }, Qt::QueuedConnection);

    }
}

void DSSignal::handleDataReadyEcg(const QVector<QVector<QPointF>> &data1, const QVector<QVector<QPointF>> &data2, const QVector<QVector<QPointF>> &data3)
{
    if (m_running && xySeries1 && xySeries2 && paceI) {
        QMetaObject::invokeMethod(this, [this, data1, data2,data3]() {
            if(properties["currentPage"].toInt() == CURRENT_PAGE_NORMAL){//cascade

                xySeries1->replace(data1[0]);
                xySeries2->replace(data2[0]);

                xySeries9->replace(data1[1]);
                xySeries10->replace(data2[1]);


                paceI->replace(data3[0]);
                paceII->replace(data3[1]);
            }else {
                xySeries1->replace(data1[ecgSetting().lead()]);
                xySeries2->replace(data2[ecgSetting().lead()]);

                paceI->replace(data3[ecgSetting().lead()]);
            }

        }, Qt::QueuedConnection);
    }

}

void DSSignal::handleDataReadySpo2(const QVector<QPointF> &data1, const QVector<QPointF> &data2)
{
    if (m_running && xySeries3 && xySeries4 ) {
        QMetaObject::invokeMethod(this, [this, data1, data2]() {

            xySeries3->replace(data1);
            xySeries4->replace(data2);

        }, Qt::QueuedConnection);
    }

}

void DSSignal::handleDataReadyResp(const QVector<QPointF> &data1, const QVector<QPointF> &data2)
{

    if (m_running && xySeries5 && xySeries6 && !_isGas) {
        QMetaObject::invokeMethod(this, [this, data1, data2]() {
            xySeries5->replace(data1);
            xySeries6->replace(data2);
        }, Qt::QueuedConnection);
    }

}

void DSSignal::handleDataReadyIbp(const QVector<QPointF> &data1, const QVector<QPointF> &data2)
{
    if (m_running && xySeries7 && xySeries8) {
        QMetaObject::invokeMethod(this, [this, data1, data2]() {
            xySeries7->replace(data1);
            xySeries8->replace(data2);
        }, Qt::QueuedConnection);
    }

}

void DSSignal::handleDataReadyGas(const QVector<QPointF> &data1, const QVector<QPointF> &data2)
{
    if (m_running && xySeries5 && xySeries6 && _isGas) {
        QMetaObject::invokeMethod(this, [this, data1, data2]() {
            xySeries5->replace(data1);
            xySeries6->replace(data2);
        }, Qt::QueuedConnection);
    }
}

void DSSignal::resetChart()
{
    m_running = false;
    QMetaObject::invokeMethod(this, [this]() {

        QList<QAbstractSeries*> seriesList = {paceI, paceII, paceIII, paceaVR, paceaVL, paceaVF,
                                              paceV1, paceV2, paceV3, paceV4, paceV5, paceV6,
                                              xySeries1,xySeries2,xySeries3,xySeries4,xySeries5,
                                              xySeries6,xySeries7,xySeries8,xySeries9,xySeries10,
                                              xySeries11,xySeries12,xySeries13,xySeries14,xySeries15,
                                              xySeries16,xySeries17,xySeries18,xySeries19,xySeries20,
                                              xySeries21,xySeries22,xySeries23,xySeries24
                                             };
        for (auto series : seriesList) {
            if (series) {
                // تبدیل به QXYSeries
                QXYSeries *xySeries = qobject_cast<QXYSeries*>(series);
                if (xySeries) {
                    xySeries->clear();
                } else {
                    qWarning() << "Series does not support clear operation:" << series;
                }
            }
        }

    }, Qt::QueuedConnection);

    m_running = true;
}
