#include "wsignal.h"

void WSignal::getGasResult(QVector<quint8> data)
{
    if(m_running){
        _bufferSizeGAS = m_gasDataBuff.size ();
        if (_bufferSizeGAS > 1000) {
            // qDebug("Signal: => gasDataBuff OverFlow");
            m_gasDataBuff.clear();
        }

        m_gasDataBuff.append(data);
    }
}
bool WSignal::updateGas(QVector<quint8> m_GasDataBuff, int m_downSampleNumberGas)
{
    bool flag =
            m_GasDataBuff.size()>=(m_downSampleNumberGas) &&
            _cellWidth &&
            _curentPage != CURRENT_PAGE_ECGFULLSCREEN &&
            _chartHeight >= 0 &&
            _countSignal >= 0 ;

    if (flag) {

        int cellWidth =_cellWidth-1;
        double chartHeight = _chartHeight;
        int countSignal = _countSignal;

        signalEraserlineGas(m_GasDataBuff,cellWidth,chartHeight,countSignal,m_downSampleNumberGas);



        auto value =  processEraserLine(m_DataGas,m_countGas);


        emit dataReadyGas(value.first, value.second);


      //  if(m_GasDataBuff.size() > m_downSampleNumberGas*10) return true;

    }
    return false;
}

int WSignal::YScalingGas(float Y)
{

    float boxHeight = static_cast<float>(_boxHeightGas);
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

//    if(Y > MaxY_gas){
//        MaxY_gas = Y;
//    }
//    int row = TotalHeight / CountRow;
//    int rowCenter = 0;//row/2-(MaxY/4);//row/5-(100);
//    int rowNumber = row*1;

//    // qDebug()<<TotalHeight;
//    switch (_curentPage) {
//    case CURRENT_PAGE_NORMAL:
//        //        switch (_gainResp) {
//        //        case RESP_GAIN_0_25:
//        //        case RESP_GAIN_0_5:
//        //        case RESP_GAIN_1:
//        //        case RESP_GAIN_2:
//        //            _demo == true ? rowCenter = 50: rowCenter = 0;
//        //            break;

//        //        case RESP_GAIN_4:
//        //            _demo == true ? rowCenter = 0: rowCenter = 0;
//        //            break;
//        //        }
//        rowCenter = 0;
//        rowNumber = row*1;
//        return rowNumber+rowCenter+(Y*0.8);
//        break;
//    case CURRENT_PAGE_FULPARAMETER:
//        //        switch (_gainResp) {
//        //        case RESP_GAIN_0_25:
//        //        case RESP_GAIN_0_5:
//        //        case RESP_GAIN_1:
//        //        case RESP_GAIN_2:
//        //            _demo == true ? rowCenter = 20: rowCenter = -70;
//        //            break;

//        //        case RESP_GAIN_4:
//        //            _demo == true ? rowCenter = -70: rowCenter = -70;
//        //            break;
//        //        }
//        rowCenter = 20;
//        rowNumber = row*1;

//        return rowNumber+rowCenter+Y;


//        break;
//    case CURRENT_PAGE_BIGNUMERIC:
//        //        switch (_gainResp) {
//        //        case RESP_GAIN_0_25:
//        //        case RESP_GAIN_0_5:
//        //        case RESP_GAIN_1:
//        //        case RESP_GAIN_2:
//        //            _demo == true ? rowCenter = 160: rowCenter = 120;
//        //            break;

//        //        case RESP_GAIN_4:
//        //            _demo == true ? rowCenter = 120: rowCenter = 120;
//        //            break;
//        //        }
//        rowCenter = 160;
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

void WSignal::signalEraserlineGas(QVector<quint8> dara, int cellWidth, double chartHeight, int countSignal,int m_downSampleNumberGas)
{
    if(++m_countGas > cellWidth) {
        m_countGas = 2;

    } else if(m_DataGas.length() < cellWidth ) {
        AddPointGas(m_countGas);

        AddPointGas(++m_countGas);
    }else {
        m_countGas++;
    }

    auto resultFindBestPoint = findBestGas (dara, m_downSampleNumberGas);

    m_DataGas[m_countGas - 2].setY(YScalingGas(resultFindBestPoint.first));
    m_DataGas[m_countGas - 1].setY(YScalingGas(resultFindBestPoint.second));


}

void WSignal::AddPointGas(int x)
{
    if(_curentPage == CURRENT_PAGE_BIGNUMERIC){
        m_DataGas.append(QPointF(x+_cellWidth+25,0));
    }else {
        m_DataGas.append(QPointF(x,0));
    }
}

std::pair<qreal, qreal> WSignal::findBestGas(QVector<quint8> arry, int DownSampleNumber)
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
    else
    {
        firstData = max;
        secendData = min;
    }

    return std::make_pair(firstData,secendData);
}

//int WSignal::rowYGas()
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
void WSignal::sweepCallbackGas(int value)
{
    switch (value) {
    case GAS_SWEEP_3:
        m_downSampleNumberGas = 64;
        break;
    case GAS_SWEEP_6:
        m_downSampleNumberGas = 32;
        break;
    case GAS_SWEEP_12_5:
        m_downSampleNumberGas = 16;
        break;
    case GAS_SWEEP_25:
        m_downSampleNumberGas = 8;
        break;
    }
    resetSignal ();
}
