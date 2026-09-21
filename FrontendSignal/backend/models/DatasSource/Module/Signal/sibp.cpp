#include "wsignal.h"

void WSignal::getIbp1Result(QVector<quint8> data)
{
    if(m_running){
        _bufferSizeIBP = m_ibp1DataBuff.size ();
        if (_bufferSizeIBP > 1000) {
            // qDebug("Signal: => IbpDataBuff OverFlow");
            m_ibp1DataBuff.clear();
        }

        m_ibp1DataBuff.append(data);
    }
}
void WSignal::signalEraserlineIBP1(QVector<quint8>dara,int cellWidth,double chartHeight,int countSignal,int m_downSampleNumberIbp)
{
    if (++m_countIbp1 > cellWidth) {
        m_countIbp1 = 2;

    } else if (m_DataIbp1.length() < cellWidth) {
        AddPointIBP1(m_countIbp1);

        AddPointIBP1(++m_countIbp1);
    } else {
        m_countIbp1++;
    }

    auto resultFindBestPoint = findBestIBP1(dara, m_downSampleNumberIbp);

    m_DataIbp1[m_countIbp1 - 2].setY(YScalingIbp1(resultFindBestPoint.first));
    m_DataIbp1[m_countIbp1 - 1].setY(YScalingIbp1(resultFindBestPoint.second));



}

void WSignal::AddPointIBP1(int x)
{
    if (_curentPage == CURRENT_PAGE_BIGNUMERIC) {
        m_DataIbp1.append(QPointF(x + _cellWidth + 20, 0));
    } else {
        m_DataIbp1.append(QPointF(x, 0));
    }

}

std::pair<qreal, qreal> WSignal::findBestIBP1(QVector<quint8> arry, int DownSampleNumber)
{
    int m_numPositiveSlope = 0;
    int m_numNegativeSlope = 0;
    qreal min = IMPOSSIBLE_MAX;
    qreal max = IMPOSSIBLE_MIN;
    qreal firstData;
    qreal secendData;

    for (quint8 i = 0; i < DownSampleNumber; i++) {
        if (max <= arry[i]) {
            max = arry[i];
            m_numPositiveSlope++;
        }
        if (min >= arry[i]) {
            min = arry[i];
            m_numNegativeSlope++;
        }
    }

    if (m_numPositiveSlope > m_numNegativeSlope) {
        firstData = min;
        secendData = max;
    } else
    {
        firstData = max;
        secendData = min;
    }
    return std::make_pair(firstData,secendData);

}

//int WSignal::rowYIbp()
//{
//    int row = _chartHeight / 4; //properties["countSignal"].toInt());
//    //qDebug()<<"row: "<<row;

//    switch (_curentPage) {
//    case CURRENT_PAGE_NORMAL:

//        return row * 3 + 10;
//        break;
//    case CURRENT_PAGE_FULPARAMETER:
//        return row * 3 + 10;
//        break;
//    case CURRENT_PAGE_BIGNUMERIC:
//        return (row * 3) + 10;
//        break;
//    case CURRENT_PAGE_ECGFULLSCREEN:
//        return row;
//        break;
//    }
//    return 0;

//}




void WSignal::sweepCallbackIbp(int value)
{

    switch (value) {
    case IBP_SWEEP_3:
        m_downSampleNumberIbp = 32;
        break;
    case IBP_SWEEP_6:
        m_downSampleNumberIbp = 16;
        break;
    case IBP_SWEEP_12_5:
        m_downSampleNumberIbp = 8;
        break;
    case IBP_SWEEP_25:
        m_downSampleNumberIbp = 4;
        break;
    }
    resetSignal ();
}








bool WSignal::updateIBP1(QVector<quint8> m_Ibp1DataBuff,int m_downSampleNumberIbp1)
{
    bool flag =
            m_Ibp1DataBuff.size() >= (m_downSampleNumberIbp1) &&
            _cellWidth &&
            _curentPage != CURRENT_PAGE_ECGFULLSCREEN &&
            _chartHeight >= 0 &&
            _countSignal >= 0 ;

    if (flag) {

        int cellWidth =_cellWidth-1;
        double chartHeight = _chartHeight;
        int countSignal = _countSignal;


        signalEraserlineIBP1(m_Ibp1DataBuff,cellWidth,chartHeight,countSignal,m_downSampleNumberIbp1);



        auto value =  processEraserLine(m_DataIbp1,m_countIbp1);

        //        if(xySeries7){
        //            xySeries7->replace(value.first);
        //        }else {
        //            qWarning() << "pointer nullptr ";
        //        }
        //        if(xySeries8){
        //            xySeries8->replace(value.second);
        //        }else {
        //            qWarning() << "pointer nullptr ";
        //        }
        emit dataReadyIbp(value.first, value.second);

        if(m_ibp1DataBuff.size() > m_downSampleNumberIbp1*10) return true;



    }
    return false;

}


float WSignal::YScalingIbp1(float Y)
{
    float boxHeight = static_cast<float>(_boxHeightIbp1);
    float scaledY   = boxHeight * (Y / 255.0f);

    if( _curentPage == CURRENT_PAGE_FULPARAMETER ){
        return (1 * boxHeight) + scaledY;
    }else {
        return (0 * boxHeight) + scaledY;
    }


}
