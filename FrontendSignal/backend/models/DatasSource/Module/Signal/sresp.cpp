#include "wsignal.h"
void WSignal::getRespResult(QVector<quint8> data)
{
    if(m_running){
        _bufferSizeResp = m_respDataBuff.size ();
        if (_bufferSizeResp > 1000) {
            //  qDebug("Signal: => RespDataBuff OverFlow");
            m_respDataBuff.clear();
        }

        m_respDataBuff.append (data);
    }

}
bool WSignal::updateResp(QVector<quint8> m_respDataBuff,int m_downSampleNumberResp)
{
    bool flag =
            m_respDataBuff.size()>=(m_downSampleNumberResp) &&
            _cellWidth &&
            _curentPage != CURRENT_PAGE_ECGFULLSCREEN &&
            _chartHeight >= 0 &&
            _countSignal >= 0 ;

    if (flag) {

        int cellWidth =_cellWidth-1;
        double chartHeight = _chartHeight;
        int countSignal = _countSignal;

        signalEraserline(m_respDataBuff,cellWidth,chartHeight,countSignal);



        auto value =  processEraserLine(m_dataResp,m_countResp);

        //        if(xySeries5){
        //            xySeries5->replace(value.first);
        //        }else {
        //            qWarning() << "pointer nullptr ";
        //        }
        //        if(xySeries6){
        //            xySeries6->replace(value.second);
        //        }else {
        //            qWarning() << "pointer nullptr ";
        //        }

        emit dataReadyResp(value.first, value.second);


        if(m_respDataBuff.size() > m_downSampleNumberResp*10) return true;

    }
    return false;

}
void WSignal::gainCallbackResp(int value)
{
    _gainResp = value;
}
int WSignal::YScalingResp(float Y)
{
    float boxHeight = static_cast<float>(_boxHeightResp);
    float scaledY   = boxHeight * (Y / 255.0f);

    switch (_curentPage) {
    case CURRENT_PAGE_NORMAL:

        return (_boxHeightIbp1) + scaledY;
        break;
    case CURRENT_PAGE_FULPARAMETER:
        return (_boxHeightIbp1 + _boxHeightIbp2) + scaledY;
        break;
    case CURRENT_PAGE_BIGNUMERIC:
        return ((4 * boxHeight)-95) + scaledY;
        break;
    case CURRENT_PAGE_ECGFULLSCREEN:
        return 0;
        break;
    }
    return 0;

//    if(Y > MaxY_Resp){
//        MaxY_Resp = Y;
//    }
//    int row = TotalHeight / CountRow;
//    int rowCenter = 0;//row/2-(MaxY/4);//row/5-(100);
//    int rowNumber = row*1;

//    // qDebug()<<TotalHeight;
//    switch (_curentPage) {
//    case CURRENT_PAGE_NORMAL:
//        switch (_gainResp) {
//        case RESP_GAIN_0_25:
//        case RESP_GAIN_0_5:
//        case RESP_GAIN_1:
//        case RESP_GAIN_2:
//            _demo == true ? rowCenter = 50: rowCenter = 0;
//            break;

//        case RESP_GAIN_4:
//            _demo == true ? rowCenter = 0: rowCenter = 0;
//            break;
//        }
//        rowNumber = row*1;
//        return rowNumber+rowCenter+(Y*0.8);
//        break;
//    case CURRENT_PAGE_FULPARAMETER:
//        switch (_gainResp) {
//        case RESP_GAIN_0_25:
//        case RESP_GAIN_0_5:
//        case RESP_GAIN_1:
//        case RESP_GAIN_2:
//            _demo == true ? rowCenter = 20: rowCenter = -70;
//            break;

//        case RESP_GAIN_4:
//            _demo == true ? rowCenter = -70: rowCenter = -70;
//            break;
//        }

//        rowNumber = row*1;

//        return rowNumber+rowCenter+Y;


//        break;
//    case CURRENT_PAGE_BIGNUMERIC:
//        switch (_gainResp) {
//        case RESP_GAIN_0_25:
//        case RESP_GAIN_0_5:
//        case RESP_GAIN_1:
//        case RESP_GAIN_2:
//            _demo == true ? rowCenter = 160: rowCenter = 120;
//            break;

//        case RESP_GAIN_4:
//            _demo == true ? rowCenter = 120: rowCenter = 120;
//            break;
//        }

//        rowNumber = row*2+rowCenter;
//        return rowNumber+Y;


//        break;
//    case CURRENT_PAGE_ECGFULLSCREEN:
//        return 0;
//        break;
//    default:
//        break;
//    }

}

void WSignal::signalEraserline(QVector<quint8>dara,int cellWidth,double chartHeight,int countSignal)
{

    if(++m_countResp > cellWidth) {
        m_countResp = 2;

    } else if(m_dataResp.length() < cellWidth ) {
        AddPointResp(m_countResp);

        AddPointResp(++m_countResp);
    }else {
        m_countResp++;
    }

auto resultFindBestPoint = findBestGas (dara, m_downSampleNumberResp);

    m_dataResp[m_countResp - 2].setY(YScalingResp(resultFindBestPoint.first));
    m_dataResp[m_countResp - 1].setY(YScalingResp(resultFindBestPoint.second));

}

void WSignal::AddPointResp(int x)
{
    if(_curentPage == CURRENT_PAGE_BIGNUMERIC){
        m_dataResp.append(QPointF(x+_cellWidth+20,0));
    }else {
        m_dataResp.append(QPointF(x,0));
    }

}

std::pair<qreal, qreal> WSignal::findBestResp(QVector<quint8> arry, int DownSampleNumber)
{
    int m_numPositiveSlope = 0;
    int m_numNegativeSlope = 0;
    qreal min = IMPOSSIBLE_MAX;
    qreal max = IMPOSSIBLE_MIN;
    qreal firstData;
    qreal secendData;
    for(quint8 i=0;i< DownSampleNumber;i++){
        if(max <= arry[i]){
            max = arry[i];
            m_numPositiveSlope++;
        }
        if (min >= arry[i]) {
            min = arry[i];
            m_numNegativeSlope++;
        }
    }

    if(m_numPositiveSlope > m_numNegativeSlope)
    {
        firstData = min;
        secendData = max;
    }
    else //if(m_numNegativeSlope > m_numPositiveSlope)
    {
        firstData = max;
        secendData = min;
    }

    return std::make_pair(firstData,secendData);

}

void WSignal::sweepCallbackResp(int value)
{
    switch (value) {
    case RESP_SWEEP_3:
        m_downSampleNumberResp = 16;
        break;
    case RESP_SWEEP_6:
        m_downSampleNumberResp = 8;
        break;
    case RESP_SWEEP_12_5:
        m_downSampleNumberResp = 4;
        break;
    case RESP_SWEEP_25:
        m_downSampleNumberResp = 2;
        break;
    }

    resetSignal ();

}




//int WSignal::rowYResp()
//{
//    int row = _chartHeight / 4;//properties["countSignal"].toInt());
//    //qDebug()<<"row: "<<row;

//    switch (_curentPage) {
//    case CURRENT_PAGE_NORMAL:

//        return row*2+10;
//        break;
//    case CURRENT_PAGE_FULPARAMETER:
//        return row*2+10;
//        break;
//    case CURRENT_PAGE_BIGNUMERIC:
//        return row*1;
//        break;
//    case CURRENT_PAGE_ECGFULLSCREEN:
//        return row;
//        break;
//    }
//    return 0;

//}

