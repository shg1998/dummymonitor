#include "wsignal.h"
void WSignal::getSpo2Result(QVector<quint8> data)
{
    if(m_running){
        _bufferSizeSpo2 = m_spo2DataBuff.size ();
        if (_bufferSizeSpo2 > 1000) {
            //  qDebug("Signal: => Spo2DataBuff OverFlow");
            m_spo2DataBuff.clear();
        }
        m_spo2DataBuff.append (data);
    }

}


void WSignal::sweepCallbackSpo2(int value)
{
    _sweepSpo2 = value;
    resetSignal();

}
bool WSignal::updateSpo2(QVector<quint8> m_spo2DataBuff,int m_downSampleNumberSpo2)
{

    bool flag =
            m_spo2DataBuff.size()>=(m_downSampleNumberSpo2) &&
            _cellWidth &&
            _curentPage != CURRENT_PAGE_ECGFULLSCREEN &&
            _chartHeight >= 0 &&
            _countSignal >= 0 ;

    if (flag) {
        int cellWidth = _cellWidth;
        int curentPage = _curentPage;
        double chartHeight = _chartHeight;
        int countSignal = _countSignal;
        int downSampleNumber = m_downSampleNumberSpo2;



        if(_sweepSpo2 == SPO2_SWEEP_12_5){
            signalEraserlineSpo2_Sweep12_5 (m_spo2DataBuff,cellWidth*2,curentPage,chartHeight,countSignal,downSampleNumber);
        }
        else if(_sweepSpo2 == SPO2_SWEEP_25) {
            if(curentPage == CURRENT_PAGE_BIGNUMERIC){

                signalEraserlineSpo2 (m_spo2DataBuff,cellWidth-1,curentPage,chartHeight,countSignal,downSampleNumber);
            }else {
                signalEraserlineSpo2 (m_spo2DataBuff,cellWidth,curentPage,chartHeight,countSignal,downSampleNumber);
            }

        }





        auto value =  processEraserLine(m_dataSpO2,m_countSpO2);


        emit dataReadySpo2(value.first, value.second);


        if(m_spo2DataBuff.size() > m_downSampleNumberSpo2*10) return true;


    }
    return false;

}
int WSignal::YScalingSpo2(float Y, int TotalHeight, int CountRow)
{
    //    if(Y > MaxY){
    //        MaxY = Y;
    //    }
    int row = TotalHeight / CountRow;
    int rowCenter = 0;//row/2-(MaxY/4);//row/5-(100);
    int rowNumber = row*2;

    switch (_curentPage) {
    case CURRENT_PAGE_NORMAL:
        rowCenter = -20;
        rowNumber = row*2;
        return rowNumber+rowCenter+(Y/2);
        break;
    case CURRENT_PAGE_FULPARAMETER:
        if(false){//_demo){
            rowCenter = 20;
            rowNumber = row*2;
            return rowNumber+rowCenter+(Y/2);

        }else {
            rowCenter = 20;
            rowNumber = row*2;
            return rowNumber+rowCenter+(Y/2);
        }

        break;
    case CURRENT_PAGE_BIGNUMERIC:
        rowCenter = 0;
        rowNumber = row*0;
        return rowNumber+rowCenter+(Y/2);
        break;
    case CURRENT_PAGE_ECGFULLSCREEN:
        return 0;
        break;
    default:
        break;
    }

}

void WSignal::signalEraserlineSpo2(QVector<quint8>dara,int cellWidth,int currentPage,double chartHeight,int countSignal,int m_downSampleNumber)
{
    m_countSpO2+=1;
    if(m_countSpO2 >= cellWidth) {


        m_countSpO2 = 2;

    } else if(m_dataSpO2.length() < cellWidth ) {
        addPointSpo2(m_countSpO2,currentPage);
        m_countSpO2+=1;
        addPointSpo2(m_countSpO2,currentPage);
    }else {
        m_countSpO2+=1;
    }


    //    m_dataSpO2[m_countSpO2 - 2].setY(YScalingSpo2(dara[0],chartHeight,countSignal));
    //    m_dataSpO2[m_countSpO2 - 1].setY(YScalingSpo2(dara[1],chartHeight,countSignal));


    if (m_dataSpO2.size() > m_countSpO2 - 1 && m_countSpO2 >= 2) {
        // qDebug()<<m_countSpO2;
        //  qDebug()<<cellWidth;
        Q_ASSERT(m_countSpO2 <= cellWidth+2 && "m_countSpO2 exceeded the maximum limit!");
        m_dataSpO2[m_countSpO2 - 2].setY(YScalingSpo2(dara[0],chartHeight,countSignal));
        m_dataSpO2[m_countSpO2 - 1].setY(YScalingSpo2(dara[1],chartHeight,countSignal));
    }else {
        qDebug("Error Spo2");
    }



}

void WSignal::signalEraserlineSpo2_Sweep12_5(QVector<quint8>dara,int cellWidth,int currentPage,double chartHeight,int countSignal,int m_downSampleNumber)
{

    m_countSpO2+=1;
    if(m_countSpO2 > (cellWidth)) {
        if(m_countSpO2 < (cellWidth)+1){
            // qDebug()<<m_dataSpO2.last().y();
            m_dataSpO2.last().setY(m_dataSpO2[(cellWidth)-2].y());
            // qDebug()<<m_dataSpO2.last().y();
        }

        m_countSpO2 = 2;

    } else if(m_dataSpO2.length() < cellWidth ) {
        addPointSpo2(m_countSpO2/2,currentPage);

        m_countSpO2+=1;
        addPointSpo2(m_countSpO2/2,currentPage);
    }else {
        m_countSpO2+=1;
    }


    //  m_dataSpO2[m_countSpO2 - 1].setY(YScalingSpo2(dara[0],chartHeight,countSignal));
    // m_dataSpO2[m_countSpO2 - 2].setY(YScalingSpo2(dara[1],chartHeight,countSignal));
    if (m_dataSpO2.size() > m_countSpO2 - 1 && m_countSpO2 >= 2) {
        //  qDebug()<<m_countSpO2;
        // qDebug()<<cellWidth;
        Q_ASSERT(m_countSpO2 <= cellWidth+2 && "m_countSpO2 exceeded the maximum limit!");


        m_dataSpO2[m_countSpO2 - 2].setY(YScalingSpo2(dara[0],chartHeight,countSignal));
        m_dataSpO2[m_countSpO2 - 1].setY(YScalingSpo2(dara[1],chartHeight,countSignal));
    }else {
        qDebug("Error Spo2");
    }
    // qDebug("fSpo2 12");



}

void WSignal::addPointSpo2(int x, int CurrentPage)
{
    if(CurrentPage == CURRENT_PAGE_BIGNUMERIC){
        m_dataSpO2.append(QPointF(x+10,0));
    }else {
        m_dataSpO2.append(QPointF(x,0));
    }

}

std::pair<qreal, qreal> WSignal::findBestSpo2(QVector<quint8> arry, int SampleNumber)
{
    qDebug("spo2 find");
    int m_numPositiveSlope = 0;
    int m_numNegativeSlope = 0;
    qreal min = IMPOSSIBLE_MAX;
    qreal max = IMPOSSIBLE_MIN;
    qreal firstData;
    qreal secendData;

    for(quint8 i=0;i< SampleNumber;i++){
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

int WSignal::rowY_Spo2()
{

    int row = _chartHeight / 4;
    //qDebug()<<"row: "<<row;

    switch (_curentPage) {
    case CURRENT_PAGE_NORMAL:

        return row*1+10;
        break;
    case CURRENT_PAGE_FULPARAMETER:
        return row*1+10;
        break;
    case CURRENT_PAGE_BIGNUMERIC:
        return row*3+10;
        break;
    case CURRENT_PAGE_ECGFULLSCREEN:
        return row;
        break;
    }
    return 0;

}
