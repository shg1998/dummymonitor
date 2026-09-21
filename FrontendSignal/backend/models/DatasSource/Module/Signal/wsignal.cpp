#include "wsignal.h"
WSignal::WSignal(QObject *parent):
    QObject(parent)
{

    //Ibp1
    m_countIbp1 = 0;
    m_downSampleNumberIbp = 4;
    MaxY_ibp = 100;

    //Ibp2
    m_countIbp2 = 0;
    m_downSampleNumberIbp2 = 4;
    MaxY_ibp2 = 100;

    //Resp
    m_downSampleNumberResp=2;
    m_countResp = 0;
    MaxY_Resp = 100;

    //Gas
    m_downSampleNumberGas=8;
    m_countGas = 0;
    MaxY_gas = 100;


    //spo2
    m_downSampleNumberSpo2=2;
    MaxY_spo2 = 100;
    _sweepSpo2 = 0;
    m_countSpO2 = 0;

    //Ecg
    m_ecg12DataBuff.resize(12);
    pace_data12.resize(12);
    m_data12Lead.resize(12);
    m_countECG = 0;
    m_downSampleNumberEcg = 15;
    MaxY_ecg = 1;
    MinY_ecg = 160;
    One_mmV = 0.65;
    _columnMargin = 20;


}

WSignal::~WSignal()
{

}


void WSignal::layoutChart(int cellWidth,
                          int chartHeight,
                          int curentPage,
                          int countSignal,
                          int boxHeightSpo2,
                          int boxHeightResp,
                          int boxHeightGas,
                          int boxHeightIbp1,
                          int boxHeightIbp2
                          )
{
  //  qDebug()<<"WUISignal cellWidth :"<<cellWidth ;
  //  qDebug()<<"WUISignal chartHeight :"<<chartHeight;
  //  qDebug()<<"WUISignal currentPage :"<< curentPage;
  //  qDebug()<<"WUISignal countSignal :"<<countSignal;
  //  qDebug()<<"WUISignal boxHeightIbp1 :"<<boxHeightIbp1;
   // qDebug()<<"WUISignal boxHeightIbp2 :"<<boxHeightIbp2;


    if(_cellWidth != cellWidth ||
            _curentPage !=curentPage ||
            _chartHeight!=chartHeight||
            _countSignal!=countSignal||
            _boxHeightSpo2!=boxHeightSpo2 ||
             _boxHeightResp!=boxHeightResp ||
             _boxHeightGas!=boxHeightGas ||
             _boxHeightIbp1!=boxHeightIbp1 ||
             _boxHeightIbp2!=boxHeightIbp2
            ) {

        _cellWidth = cellWidth;
        _curentPage =curentPage;
        _chartHeight=chartHeight;
        _countSignal=countSignal;
        _boxHeightSpo2=boxHeightSpo2;
        _boxHeightResp=boxHeightResp;
        _boxHeightGas=boxHeightGas;
        _boxHeightIbp1=boxHeightIbp1;
        _boxHeightIbp2=boxHeightIbp2;

      //  resetSignal();
    }

}

void WSignal::startWorker()
{

    if (m_running) {
        qWarning() << "Worker is already running!";
        return;
    }

    m_running = true;


}

void WSignal::stopWorker()
{
    if (!m_running) {
        qWarning() << "Worker is already stopped!";
        return;
    }

    m_running = false;



}

void WSignal::demo(bool value)
{
    _demo = value;
}
void WSignal::preciseTimer()
{

    if(m_running){
        {//ECG 12 Lead
            if(updateECG12(m_ecg12DataBuff,m_downSampleNumberEcg)){
                qDebug("dssignal: => ECG Force");
                //remove bufer
                for (qint16 i=0;i<ECG_LEAD_NUM_SIZE ;i++) {
                    if(m_ecg12DataBuff[i].size () >= m_downSampleNumberEcg){
                        m_ecg12DataBuff[i].remove(0,m_downSampleNumberEcg);
                    }
                }

                updateECG12(m_ecg12DataBuff,m_downSampleNumberEcg);

            }
            //remove bufer
            for (qint16 i=0;i<ECG_LEAD_NUM_SIZE ;i++) {
                if(m_ecg12DataBuff[i].size () >= m_downSampleNumberEcg){
                    m_ecg12DataBuff[i].remove(0,m_downSampleNumberEcg);
                }
            }
        }
        {//ECG
            if(updateECG(m_ecgDataBuff.getBufferSnapshot (),m_downSampleNumberEcg)){
                qDebug("dssignal: => ECG Force");
                //remove bufer
                if (m_ecgDataBuff.size ()>= m_downSampleNumberEcg) {
                    m_ecgDataBuff.remove(0, m_downSampleNumberEcg);
                }
                updateECG(m_ecgDataBuff.getBufferSnapshot (),m_downSampleNumberEcg);

            }
            //remove bufer
            if (m_ecgDataBuff.size ()>= m_downSampleNumberEcg) {
                m_ecgDataBuff.remove(0, m_downSampleNumberEcg);
            }
        }
        {//SPO2
            if(updateSpo2(m_spo2DataBuff.getBufferSnapshot (),m_downSampleNumberSpo2)){
                // qDebug("dssignal: => SPO2 Force");
                //remove bufer
                if(m_spo2DataBuff.size() >=m_downSampleNumberSpo2){
                    m_spo2DataBuff.remove(0,m_downSampleNumberSpo2);
                }
                updateSpo2(m_spo2DataBuff.getBufferSnapshot (),m_downSampleNumberSpo2);

            }
            //remove bufer
            if(m_spo2DataBuff.size() >=m_downSampleNumberSpo2){
                m_spo2DataBuff.remove(0,m_downSampleNumberSpo2);
            }
        }
        {//RESP
            if(updateResp(m_respDataBuff.getBufferSnapshot (),m_downSampleNumberResp)){
                qDebug("dssignal: => RESP Force");
                //remove bufer
                if(m_respDataBuff.size() >= m_downSampleNumberResp){
                    m_respDataBuff.remove(0,m_downSampleNumberResp);
                }
                updateResp(m_respDataBuff.getBufferSnapshot (),m_downSampleNumberResp);

            }
            //remove bufer
            if(m_respDataBuff.size() >= m_downSampleNumberResp){
                m_respDataBuff.remove(0,m_downSampleNumberResp);
            }

        }
        {//Gas
            if(updateGas(m_gasDataBuff.getBufferSnapshot (),m_downSampleNumberGas)){
                qDebug("dssignal: => Gas Force");
                //remove bufer
                if(m_gasDataBuff.size() >= m_downSampleNumberGas){
                    m_gasDataBuff.remove(0,m_downSampleNumberGas);
                }
                updateGas(m_gasDataBuff.getBufferSnapshot (),m_downSampleNumberGas);

            }
            //remove bufer
            if(m_gasDataBuff.size() >= m_downSampleNumberGas){
                m_gasDataBuff.remove(0,m_downSampleNumberGas);
            }

        }
        {//IBP
            if(updateIBP1(m_ibp1DataBuff.getBufferSnapshot (),m_downSampleNumberIbp)){
                qDebug("dssignal: => IBP Force");
                //Ibp remove bufer
                if (m_ibp1DataBuff.size() >= m_downSampleNumberIbp) {
                    m_ibp1DataBuff.remove(0, m_downSampleNumberIbp);
                }
                updateIBP1(m_ibp1DataBuff.getBufferSnapshot (),m_downSampleNumberIbp);

            }
            //Ibp remove bufer
            if (m_ibp1DataBuff.size() >= m_downSampleNumberIbp) {
                m_ibp1DataBuff.remove(0, m_downSampleNumberIbp);
            }
        }
        {//IBP2
            if(updateIBP2(m_ibp2DataBuff.getBufferSnapshot (),m_downSampleNumberIbp2)){
                qDebug("dssignal: => IBP2 Force");
                //Ibp remove bufer
                if (m_ibp2DataBuff.size() >= m_downSampleNumberIbp2) {
                    m_ibp2DataBuff.remove(0, m_downSampleNumberIbp2);
                }
                updateIBP1(m_ibp2DataBuff.getBufferSnapshot (),m_downSampleNumberIbp2);

            }
            //Ibp remove bufer
            if (m_ibp2DataBuff.size() >= m_downSampleNumberIbp2) {
                m_ibp2DataBuff.remove(0, m_downSampleNumberIbp2);
            }
        }
    }

}

void WSignal::resetSignal()
{
    //Ecg
    for (qint16 i = 0; i < ECG_LEAD_NUM_SIZE; i++) {
        //  m_ecgDataBuff[i].clear();
        m_data12Lead[i].clear();
        m_ecg12DataBuff[i].clear();
        pace_data12[i].clear();

    }
    counterLineCascade=0;

    m_ecgDataBuff.clear();
    m_countECG = 0;
    MaxY_ecg = 1;
    MinY_ecg = 160;
    // m_countECG12Lead = 0;

    //Spo2
    m_spo2DataBuff.clear();
    m_dataSpO2.clear();
    m_countSpO2 = 0;

    //Resp
    m_respDataBuff.clear();
    m_dataResp.clear();
    m_countResp = 0;

    //Ibp
    m_ibp1DataBuff.clear();
    m_ibp2DataBuff.clear();
    //    m_ibp3DataBuff.clear();
    //    m_ibp4DataBuff.clear();
    m_DataIbp1.clear();
    m_DataIbp2.clear();
    m_countIbp1 = 0;
    m_countIbp2 = 0;

    //Gas
    m_gasDataBuff.clear ();
    m_DataGas.clear ();
    m_countGas = 0;


}
