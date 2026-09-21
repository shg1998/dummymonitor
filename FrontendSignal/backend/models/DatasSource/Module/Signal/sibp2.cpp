#include "wsignal.h"

void WSignal::getIbp2Result(QVector<quint8> data)
{
    if(m_running){
        _bufferSizeIBP2 = m_ibp2DataBuff.size ();
        if (_bufferSizeIBP2 > 1000) {
            // qDebug("Signal: => IbpDataBuff OverFlow");
            m_ibp2DataBuff.clear();
        }

        m_ibp2DataBuff.append(data);
    }
}
void WSignal::signalEraserlineIBP2(QVector<quint8>dara,int cellWidth,double chartHeight,int countSignal,int m_downSampleNumberIbp2)
{
    if (++m_countIbp2 > cellWidth) {
        m_countIbp2 = 2;
    } else if (m_DataIbp2.length() < cellWidth) {
        AddPointIBP2(m_countIbp2);

        AddPointIBP2(++m_countIbp2);
    } else {
        m_countIbp2++;
    }

    auto resultFindBestPoint = findBestIBP2(dara, m_downSampleNumberIbp2);

    m_DataIbp2[m_countIbp2 - 2].setY(YScalingIbp2(resultFindBestPoint.first));
    m_DataIbp2[m_countIbp2 - 1].setY(YScalingIbp2(resultFindBestPoint.second));



}
void WSignal::AddPointIBP2(int x)
{
    if (_curentPage == CURRENT_PAGE_FULPARAMETER)
    {
        //        m_DataIbp2.append(QPointF(x + _cellWidth + 25, 0));
        //    }
        //    else {
        m_DataIbp2.append(QPointF(x, 0));
    }

}
std::pair<qreal, qreal> WSignal::findBestIBP2(QVector<quint8> arry, int DownSampleNumber)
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
//int WSignal::rowYIbp2()
//{
//    int row = _chartHeight / 4; //properties["countSignal"].toInt());
//    //qDebug()<<"row: "<<row;

//    switch (_curentPage) {
//    case CURRENT_PAGE_NORMAL:

//        return row * 3 + 10;
//        break;
//    case CURRENT_PAGE_FULPARAMETER:
//        return row*2+10;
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
void WSignal::sweepCallbackIbp2(int value)
{

    switch (value) {
    case IBP_SWEEP_3:
        m_downSampleNumberIbp2 = 32;
        break;
    case IBP_SWEEP_6:
        m_downSampleNumberIbp2 = 16;
        break;
    case IBP_SWEEP_12_5:
        m_downSampleNumberIbp2 = 8;
        break;
    case IBP_SWEEP_25:
        m_downSampleNumberIbp2 = 4;
        break;
    }
    resetSignal ();
}
bool WSignal::updateIBP2(QVector<quint8> m_Ibp2DataBuff,int m_downSampleNumberIbp2)
{
    bool flag =
            m_Ibp2DataBuff.size() >= (m_downSampleNumberIbp2) &&
            _cellWidth &&
            _curentPage == CURRENT_PAGE_FULPARAMETER &&
            _chartHeight >= 0 &&
            _countSignal >= 0 ;

    if (flag) {

        int cellWidth =_cellWidth-1;
        double chartHeight = _chartHeight;
        int countSignal = _countSignal;


        signalEraserlineIBP2(m_Ibp2DataBuff,cellWidth,chartHeight,countSignal,m_downSampleNumberIbp2);



        auto value =  processEraserLine(m_DataIbp2,m_countIbp2);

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
        emit dataReadyIbp2(value.first, value.second);

        if(m_ibp2DataBuff.size() > m_downSampleNumberIbp2*10) return true;



    }
    return false;

}


float WSignal::YScalingIbp2(float Y)
{
    float boxHeight = static_cast<float>(_boxHeightIbp2);
    float scaledY   = boxHeight * (Y / 255.0f);

    return (0 * boxHeight) + scaledY;
}
