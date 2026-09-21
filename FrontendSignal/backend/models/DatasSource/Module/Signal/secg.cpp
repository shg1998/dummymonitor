#include "wsignal.h"
void WSignal::getEcgResult(QVector<quint8> data,int lead,int gain,int sweep,bool paceDetect)
{
    if(m_running){
        _bufferSizeECG = m_ecgDataBuff.size ();
        if (_bufferSizeECG > 1000) {
            // qDebug("Signal: => EcgDataBuff OverFlow");
            m_ecgDataBuff.clear();
        }
        m_ecgDataBuff.append(data);
        if(_gain != gain) _gain = gain;
        if(_curentlead != lead){
            _curentlead = lead;
            resetSignal();
        }
        if(_paceDetect != paceDetect) _paceDetect = paceDetect;



        emit buffSize(_bufferSizeECG,_bufferSizeSpo2,_bufferSizeResp,_bufferSizeIBP,_bufferSizeIBP2,_bufferSizeGAS);
    }

}
void WSignal::sweepCallbackEcg(int value)
{
    switch (value) {
    case ECG_SWEEP_12_5:
        m_downSampleNumberEcg = 16;
        break;
    case ECG_SWEEP_25:
        m_downSampleNumberEcg = 8;
        break;
    case ECG_SWEEP_50:
        m_downSampleNumberEcg = 4;
        break;
    }

}
void WSignal::signalEraserline(QVector<quint8> mydata,int curentlead,int gain,int cellWidth,int currentPage,double chartHeight,int countSignal,int m_downSampleNumber)
{

    if (++m_countECG > cellWidth) {
        m_countECG = 2;

    } else if (m_data12Lead[curentlead].length() < cellWidth) {
        addPointEcg(m_countECG,curentlead,currentPage);

        //  m_countECG++;
        addPointEcg(++m_countECG,curentlead,currentPage);
    } else {
        m_countECG++;
    }




    // تعریف مقادیر removeXValues بیرون از تابع
    QSet<int> removeXValues = {
        m_countECG + _columnMargin,
        m_countECG + _columnMargin - 1
    };

    // استفاده از paceMove برای فیلتر کردن داده‌ها
    paceRemove(pace_data12[curentlead], removeXValues);

    auto resultFindBestPoint = findBest(mydata,m_downSampleNumber);

    if(resultFindBestPoint.first == 254 && _paceDetect){

        paceDetect(curentlead,m_countECG - 2);
    }else {
        //Warning ASSERT failure in QVector<T>
        m_data12Lead[curentlead][m_countECG - 2].setY(YScalingEcg(resultFindBestPoint.first, curentlead, currentPage, chartHeight, countSignal,gain));
    }

    if(resultFindBestPoint.second == 254 && _paceDetect){

        paceDetect(curentlead,m_countECG - 1);
    }else {

        m_data12Lead[curentlead][m_countECG - 1].setY(YScalingEcg(resultFindBestPoint.second, curentlead, currentPage, chartHeight, countSignal,gain));
    }



}

void WSignal::signalEraserlineCascade(QVector<quint8> mydata, int curentlead, int gain, int cellWidth, int currentPage, double chartHeight, int countSignal, int m_downSampleNumber)
{
    if (++m_countECG > cellWidth) {
        m_countECG = 2;

    } else if (m_data12Lead[0].length() < cellWidth ||
               m_data12Lead[1].length() < cellWidth
               ) {
        addPointEcg(m_countECG,curentlead,currentPage);
        addPointEcg(++m_countECG,curentlead,currentPage);
    } else if(m_data12Lead[0].length() == cellWidth && m_countECG < cellWidth) {
        m_countECG++;
    }





    // تعریف مقادیر removeXValues بیرون از تابع
    QSet<int> removeXValues = {
        m_countECG + _columnMargin,
        m_countECG + _columnMargin - 1
    };

    // استفاده از paceMove برای فیلتر کردن داده‌ها
    paceRemove(pace_data12[counterLineCascade], removeXValues);

    auto resultFindBestPoint = findBest(mydata,m_downSampleNumber);

    if(resultFindBestPoint.first == 254 && _paceDetect){

        paceDetect(counterLineCascade,m_countECG - 2);
    }else {
        //Warning ASSERT failure in QVector<T>
        m_data12Lead[counterLineCascade][m_countECG - 2].setY(YScalingEcg(resultFindBestPoint.first, curentlead, currentPage, chartHeight, countSignal+counterLineCascade,gain));
    }

    if(resultFindBestPoint.second == 254 && _paceDetect){

        paceDetect(counterLineCascade,m_countECG - 1);
    }else {

        m_data12Lead[counterLineCascade][m_countECG - 1].setY(YScalingEcg(resultFindBestPoint.second, curentlead, currentPage, chartHeight, countSignal+counterLineCascade,gain));
    }

    if (m_countECG == cellWidth) {

        counterLineCascade++;
        // qDebug()<<counterLineCascade;
        if(counterLineCascade == 2){
            counterLineCascade=0;
        }

    }

}



int WSignal::YScalingEcg(float Y, int NameSignal, int CurrentPage, int TotalHeight, int CountRow,int gain)
{
    // qDebug()<<"TotalHeight: "<<TotalHeight;
    // qDebug()<<"dpi: "<<properties["dpi"].toInt();
    // qDebug()<<"Y: "<<Y;

    if (Y > MaxY_ecg) {
        MaxY_ecg = Y;
    } else if (Y < MinY_ecg) {
        MinY_ecg = Y;
    }

    delta = MaxY_ecg - MinY_ecg; //176;//MaxY - MinY;

    // qDebug()<<"MaxY: "<<MaxY;
    // qDebug()<<"MinY: "<<MinY;
    //qDebug()<<"delta: "<<delta;
    // qDebug()<<"?: "<<One_mmV/delta;

    int row = TotalHeight / CountRow;
    int rowCenter = 0;
    int rowNumber;

    switch (CurrentPage) {
    case CURRENT_PAGE_NORMAL:
        //  qDebug()<<"row: "<<row;

        switch (gain) {
        case ECG_GAIN_0_25:
            _demo == true ? rowCenter = 100: rowCenter = 50;
            rowNumber = (row * 3) + rowCenter;
            //  qDebug()<<"Y: "<<Y;
            return Y * One_mmV + rowNumber;
            break;
        case ECG_GAIN_0_5:
            _demo == true ? rowCenter = 100: rowCenter = 50;
            rowNumber = (row * 3) + rowCenter;
            // qDebug()<<"Y: "<<Y;
            return Y * One_mmV + rowNumber;
            break;
        case ECG_GAIN_1:
            _demo == true ? rowCenter = 100: rowCenter = 50;
            rowNumber = (row * 3) + rowCenter;
            // qDebug()<<"Y: "<<Y;
            return Y * One_mmV + rowNumber;
            break;
        case ECG_GAIN_2:
            _demo == true ? rowCenter = 100: rowCenter = 50;
            rowNumber = (row * 3) + rowCenter;
            // qDebug()<<"Y: "<<Y;

            return Y * One_mmV + rowNumber;
            break;
        case ECG_GAIN_AUTO:
        case ECG_GAIN_4:
            _demo == true ? rowCenter = 50: rowCenter = 50;
            //            qDebug()<<"row: "<<row;
            //            qDebug()<<"delta: "<<delta;
            //            if(delta/2 > row){
            //                rowCenter = -50;
            //            }

            rowNumber = (row * 3) + rowCenter;
            //qDebug()<<"Y: "<<Y;

            return (Y * One_mmV) + rowNumber;
            // Y = ((4*One_mmV)/delta) > 0 ? Y*((4*One_mmV)/delta):Y;
            break;
        default:
            // Y = Y;
            break;
        }

        break;
    case CURRENT_PAGE_FULPARAMETER:

        switch (gain) {
        case ECG_GAIN_0_25:
            _demo == true ? rowCenter = 50: rowCenter = 0;
            rowNumber = (row * 3) + rowCenter;
            //  qDebug()<<"Y: "<<Y;
            return Y * One_mmV + rowNumber;
            break;
        case ECG_GAIN_0_5:
            _demo == true ? rowCenter = 50: rowCenter = 0;
            rowNumber = (row * 3) + rowCenter;
            // qDebug()<<"Y: "<<Y;
            return Y * One_mmV + rowNumber;
            break;
        case ECG_GAIN_1:
            _demo == true ? rowCenter = 50: rowCenter = 0;
            rowNumber = (row * 3) + rowCenter;
            // qDebug()<<"Y: "<<Y;
            return Y * One_mmV + rowNumber;
            break;

        case ECG_GAIN_2:
            _demo == true ? rowCenter = 50: rowCenter = 0;
            rowNumber = (row * 3) + rowCenter;
            return Y * One_mmV + rowNumber;
            break;
        case ECG_GAIN_AUTO:
        case ECG_GAIN_4:
            _demo == true ? rowCenter = 0: rowCenter = 0;
            rowNumber = (row * 3) + rowCenter;
            // qDebug()<<"Y: "<<Y;

            return (Y * One_mmV) + rowNumber;
            break;
        default:
            // Y = Y;
            break;
        }

        break;
    case CURRENT_PAGE_BIGNUMERIC:
        switch (gain) {
        case ECG_GAIN_0_25:
        case ECG_GAIN_0_5:
        case ECG_GAIN_1:
        case ECG_GAIN_2:
            _demo == true ? rowCenter = 200: rowCenter = 120;
            break;
        case ECG_GAIN_AUTO:
        case ECG_GAIN_4:
            _demo == true ? rowCenter = 120: rowCenter = 120;
        }

        rowNumber = row * 2 + rowCenter;
        return (Y * One_mmV) + rowNumber;
        break;
    case CURRENT_PAGE_ECGFULLSCREEN:
        row = TotalHeight / 6;
        rowCenter = row / 2 - (MaxY_ecg / 4);

        switch (NameSignal) {
        case ECG_LEAD_I:
        case ECG_LEAD_V1:
            rowNumber = row * 5;
            return rowNumber + rowCenter + Y / 2;
            break;
        case ECG_LEAD_II:
        case ECG_LEAD_V2:
            rowNumber = row * 4;
            return rowNumber + rowCenter + Y / 2;
            break;
        case ECG_LEAD_III:
        case ECG_LEAD_V3:
            rowNumber = row * 3;
            return rowNumber + rowCenter + Y / 2;
            break;
        case ECG_LEAD_aVR:
        case ECG_LEAD_V4:
            rowNumber = row * 2;
            return rowNumber + rowCenter + Y / 2;
            break;
        case ECG_LEAD_aVL:
        case ECG_LEAD_V5:
            rowNumber = row * 1;
            return rowNumber + rowCenter + Y / 2;
            break;
        case ECG_LEAD_aVF:
        case ECG_LEAD_V6:
            rowNumber = row * 0;
            return rowNumber + rowCenter + Y / 2;
            break;
        }
        break;
    }
}

void WSignal::addPointEcg(int x,int curentlead,int CurrentPage)
{
    if(CurrentPage == CURRENT_PAGE_NORMAL){
        m_data12Lead[0].append(QPointF(x+_columnMargin , 0));
        m_data12Lead[1].append(QPointF(x+_columnMargin , -10));

    }else {
        m_data12Lead[curentlead].append(QPointF(x+_columnMargin , 0));
    }


}
void WSignal::paceDetect(int i, int j)
{
    QPointF pace = m_data12Lead[i][j];

    // بررسی موقعیت j و انجام تغییرات لازم
    if (j < 1) {
        j = 1;
        m_data12Lead[i][j].setY(m_data12Lead[i].last().y());
    } else {
        m_data12Lead[i][j].setY(m_data12Lead[i][j - 1].y());
    }

    // ثبت مقدار جدید برای pace
    pace.setY(m_data12Lead[i][j - 1].y());

    // اضافه کردن pace به لیست pace_data12
    pace_data12[i].append(pace);
}

bool WSignal::updateECG(QVector<quint8> m_ecgDataBuff,int m_downSampleNumberEcg)
{
    bool flag =
            m_ecgDataBuff.size() >= (m_downSampleNumberEcg) &&
            _curentlead >= 0 &&
            _gain >= 0 &&
            _cellWidth > 0 &&
            _curentPage != CURRENT_PAGE_ECGFULLSCREEN &&
            _chartHeight > 0 &&
            _countSignal > 0 ;

    if (flag) {



        int curentlead = _curentlead;
        int gain = _gain;
        int cellWidth = _cellWidth;
        int curentPage = _curentPage;
        double chartHeight = _chartHeight;
        int countSignal = _countSignal;
        int downSampleNumber = m_downSampleNumberEcg;


        if (curentPage == CURRENT_PAGE_BIGNUMERIC) {
            _columnMargin = 10;
        }else {
            _columnMargin = 0;
        }

        QVector<QVector<QPointF>> mydataFirst,mydataSecond;
        mydataFirst.resize (ECG_LEAD_NUM_SIZE);
        mydataSecond.resize (ECG_LEAD_NUM_SIZE);

        if (curentPage == CURRENT_PAGE_NORMAL) {

            signalEraserlineCascade(m_ecgDataBuff,curentlead,gain,cellWidth,curentPage,chartHeight,countSignal,downSampleNumber);
            auto value =  processEraserLine(m_data12Lead[counterLineCascade],m_countECG);


            mydataFirst[counterLineCascade].append (value.first);
            mydataSecond[counterLineCascade].append (value.second);

            if (counterLineCascade == 0) {
                mydataFirst[1] = m_data12Lead[1];
            } else {
                mydataFirst[0] = m_data12Lead[0];
            }


        }else {
            signalEraserline(m_ecgDataBuff,curentlead,gain,cellWidth,curentPage,chartHeight,countSignal,downSampleNumber);
            // if (downSampleNumber == 4)//ECG_SWEEP_50
            //    signalEraserline(m_ecgDataBuff,curentlead,gain,cellWidth,curentPage,chartHeight,countSignal,downSampleNumber);
            auto value =  processEraserLine(m_data12Lead[curentlead],m_countECG);

            mydataFirst[curentlead].append (value.first);
            mydataSecond[curentlead].append (value.second);



        }


        emit dataReadyEcg(mydataFirst, mydataSecond,pace_data12);


        if(m_ecgDataBuff.size() > m_downSampleNumberEcg*10) return true;

    }
    return false;
}








