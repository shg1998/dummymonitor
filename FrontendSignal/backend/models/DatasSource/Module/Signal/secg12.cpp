#include "wsignal.h"
void WSignal::getEcg12LeadResult(QVector<QVector<quint8> > data, int gain, int sweep, bool paceDetect)
{
    if(m_running){
        _bufferSizeECG = m_ecg12DataBuff[ECG_LEAD_I].size();
        if (_bufferSizeECG > 1000) {
            // qDebug("Signal: => EcgDataBuff OverFlow");
            for (qint16 i = 0; i < ECG_LEAD_NUM_SIZE; i++) {
                m_ecg12DataBuff[i].clear();
            }

        }
        if (!data.at(ECG_LEAD_I).isEmpty ()) {
            m_ecg12DataBuff[ECG_LEAD_I].append(data.at(ECG_LEAD_I));
            m_ecg12DataBuff[ECG_LEAD_II].append(data.at(ECG_LEAD_II));
            m_ecg12DataBuff[ECG_LEAD_V1].append(data.at(ECG_LEAD_V1));

            m_ecg12DataBuff[ECG_LEAD_III].append(data.at(ECG_LEAD_III));
            m_ecg12DataBuff[ECG_LEAD_aVR].append(data.at(ECG_LEAD_aVR));
            m_ecg12DataBuff[ECG_LEAD_aVL].append(data.at(ECG_LEAD_aVL));
            m_ecg12DataBuff[ECG_LEAD_aVF].append(data.at(ECG_LEAD_aVF));
        }
        if (!data.at(ECG_LEAD_V2).isEmpty ()) {
            m_ecg12DataBuff[ECG_LEAD_V2].append(data.at(ECG_LEAD_V2));
            m_ecg12DataBuff[ECG_LEAD_V3].append(data.at(ECG_LEAD_V3));
            m_ecg12DataBuff[ECG_LEAD_V4].append(data.at(ECG_LEAD_V4));
            m_ecg12DataBuff[ECG_LEAD_V5].append(data.at(ECG_LEAD_V5));
            m_ecg12DataBuff[ECG_LEAD_V6].append(data.at(ECG_LEAD_V6));
        }

        if(_gain != gain) _gain = gain;
        if(_paceDetect != paceDetect) _paceDetect = paceDetect;

        emit buffSize(_bufferSizeECG,_bufferSizeSpo2,_bufferSizeResp,_bufferSizeIBP,_bufferSizeIBP2,_bufferSizeGAS);
    }
}

bool WSignal::updateECG12(QVector<QVector<quint8> > m_ecgDataBuff, int m_downSampleNumberEcg)
{
    bool flag =
            m_ecgDataBuff[ECG_LEAD_I].size() >= (m_downSampleNumberEcg) &&
            m_ecgDataBuff[ECG_LEAD_V2].size() >= (m_downSampleNumberEcg) &&
            _curentlead >= 0 &&
            _gain >= 0 &&
            _sweepEcg >= 0 &&
            _cellWidth >= 0 &&
            _curentPage == CURRENT_PAGE_ECGFULLSCREEN &&
            _chartHeight >= 0 &&
            _countSignal >= 0;

    if (flag) {
        _columnMargin = 40;
        int gain = _gain;
        double chartHeight = _chartHeight;
        int countSignal = _countSignal;
        int downSampleNumber = m_downSampleNumberEcg;
        int cellWidth = round((_cellWidth/2) - _columnMargin);


        signalEraserline12Lead(m_ecgDataBuff,gain,cellWidth,chartHeight,countSignal,downSampleNumber);
       // if (downSampleNumber == 4)//ECG_SWEEP_50
        //    signalEraserline12Lead(m_ecgDataBuff,gain,cellWidth,chartHeight,countSignal,downSampleNumber);

        QVector<QVector<QPointF>> mydataFirst,mydataSecond;
        mydataFirst.resize (ECG_LEAD_NUM_SIZE);
        mydataSecond.resize (ECG_LEAD_NUM_SIZE);
        for (qint16 i=0;i<ECG_LEAD_NUM_SIZE ;i++) {
            auto value =  processEraserLine(m_data12Lead[i],m_countECG);
            mydataFirst[i].append (value.first);
            mydataSecond[i].append (value.second);
        }

        emit dataReadyEcg12(mydataFirst, mydataSecond,pace_data12);

        if(m_ecgDataBuff[ECG_LEAD_I].size() > m_downSampleNumberEcg*10) return true;

    }
    return false;
}
void WSignal::signalEraserline12Lead(QVector<QVector<quint8>> dara, int gain, int cellWidth, double chartHeight, int countSignal, int m_downSampleNumber)
{
    auto manageECGCount = [&]() {
        if (++m_countECG > cellWidth) {
            m_countECG = 2;
        } else if (m_data12Lead[ECG_LEAD_I].length() < cellWidth) {
            addPoint12Lead(m_countECG, cellWidth + _columnMargin);
            addPoint12Lead(++m_countECG, cellWidth + _columnMargin);
        } else {
            m_countECG++;
        }
    };

    manageECGCount();

    auto removePaceData = [&](QVector<QPointF>& paceLead) {
        QSet<int> removeXValues = { m_countECG + _columnMargin,
                                    m_countECG + _columnMargin - 1,
                                    m_countECG + cellWidth + (_columnMargin*2),
                                    m_countECG + cellWidth + (_columnMargin*2) - 1
                                  };
        paceRemove(paceLead, removeXValues);
    };

    for (int lead = ECG_LEAD_I; lead < ECG_LEAD_NUM_SIZE; ++lead) {
        removePaceData(pace_data12[lead]);
    }

    auto m_bestPoint12Lead = findBest(dara, m_downSampleNumber);


    auto setYForLeads = [&](int index, int offset) {
        for (int lead = ECG_LEAD_I; lead < ECG_LEAD_NUM_SIZE; ++lead) {
            m_data12Lead[lead][index].setY(
                        YScalingEcg(m_bestPoint12Lead[lead][offset], lead,
                                    CURRENT_PAGE_ECGFULLSCREEN, chartHeight,
                                    countSignal, gain)
                        );
        }
    };

    auto detectPaceForLeads = [&](int offset, int index) {
        for (int lead = ECG_LEAD_I; lead < ECG_LEAD_NUM_SIZE; ++lead) {
            if (m_bestPoint12Lead[lead][offset] == 254) {
                paceDetect(lead, index);
            }
        }
    };

    setYForLeads(m_countECG - 2, 0);
    if (_paceDetect) {
        detectPaceForLeads(0, m_countECG - 2);
        setYForLeads(m_countECG - 1, 1);
        detectPaceForLeads(1, m_countECG - 1);
    } else {
        setYForLeads(m_countECG - 1, 1);
    }
}

void WSignal::addPoint12Lead(int x,int cellWidth)
{
    for (int lead = ECG_LEAD_I; lead < ECG_LEAD_NUM_SIZE; ++lead) {

        if (lead == ECG_LEAD_V1 || lead == ECG_LEAD_V2 || lead == ECG_LEAD_V3 || lead == ECG_LEAD_V4 || lead == ECG_LEAD_V5 || lead == ECG_LEAD_V6) {
            m_data12Lead[lead].append(QPointF(x + cellWidth + _columnMargin, 0));
        } else {
            m_data12Lead[lead].append(QPointF(x + _columnMargin, 0));
        }
    }
}

