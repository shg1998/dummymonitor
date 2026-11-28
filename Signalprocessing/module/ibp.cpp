#include "ibp.h"
using namespace EnumIBP;

Ibp::Ibp(QObject *parent) : QObject(parent)
{
    ibpInitSetting(alvandIbp1);
    ibpInitSetting(alvandIbp2);
    ibpInitSetting(alvandIbp3);
    ibpInitSetting(alvandIbp4);

    alvandIbp1.ibpChannel = 1;
    alvandIbp2.ibpChannel = 2;
    alvandIbp3.ibpChannel = 3;
    alvandIbp4.ibpChannel = 4;

    //    fileScaledIBP.setFileName ("/home/FileScaledIBP/ScaledIBP_1.txt");
    //    fileScaledIBP.open(QFile::WriteOnly | QFile::Text);
}

//============================================================START
//DON'T CHANGE ANY THING IN FOLLOWING FUNCTIONS  "Aalizadeh"
void Ibp::getPatientSettingData(RepPatientSetting value)
{
    alvandIbp1.IBPPatientSetting = value ;
    alvandIbp2.IBPPatientSetting = value ;
    alvandIbp3.IBPPatientSetting = value ;
    alvandIbp4.IBPPatientSetting = value ;
}
void Ibp::getIDeviceSettingData(RepDeviceSetting value)
{
    alvandIbp1.IBPDeviceSetting = value ;
    alvandIbp2.IBPDeviceSetting = value ;
    alvandIbp3.IBPDeviceSetting = value ;
    alvandIbp4.IBPDeviceSetting = value ;
}
void Ibp::getIBP1Data(RepIbp value)
{
    alvandIbp1.IBPData = value ;

    mainIBP(alvandIbp1);

    alvandIbp1.IBPSignalResult.setTimestamp (value.timestamp ());
    Q_EMIT sendOutIBP1SignalData(alvandIbp1.IBPSignalResult);
    Q_EMIT sendOutIBP1ParamData (alvandIbp1.IBPParamResult);
    //qDebug()<<alvandIbp1.IBPParamResult.adjustHighScale ()<<alvandIbp1.IBPParamResult.adjustLowScale ();

    //    QTextStream out(&fileScaledIBP);
    //    for(int i=0;i<alvandIbp1.IBPSignalResult.ibpData ().size();i++)
    //    {
    //        out << alvandIbp1.IBPSignalResult.ibpData ().at (i)<<"\n";
    //    }
}

void Ibp::getIBP2Data(RepIbp value)
{
    alvandIbp2.IBPData = value ;

    mainIBP(alvandIbp2);

    alvandIbp2.IBPSignalResult.setTimestamp (value.timestamp ());
    Q_EMIT sendOutIBP2SignalData(alvandIbp2.IBPSignalResult);
    Q_EMIT sendOutIBP2ParamData (alvandIbp2.IBPParamResult);
}

void Ibp::getIBP3Data(RepIbp value)
{
    alvandIbp3.IBPData = value ;

    mainIBP(alvandIbp3);

    alvandIbp3.IBPSignalResult.setTimestamp (value.timestamp ());
    Q_EMIT sendOutIBP3SignalData(alvandIbp3.IBPSignalResult);
    Q_EMIT sendOutIBP3ParamData (alvandIbp3.IBPParamResult);
}

void Ibp::getIBP4Data(RepIbp value)
{
    alvandIbp4.IBPData = value ;

    mainIBP(alvandIbp4);

    alvandIbp4.IBPSignalResult.setTimestamp (value.timestamp ());
    Q_EMIT sendOutIBP4SignalData(alvandIbp4.IBPSignalResult);
    Q_EMIT sendOutIBP4ParamData (alvandIbp4.IBPParamResult);
}

void Ibp::getIBP1SettingData(RepIbpSetting value)
{
    alvandIbp1.IBPSetting = value ;

    qDebug()<<"\n\n"<<QDateTime::currentDateTime ().time ().toString ()<<"\n------------------";

    qDebug()<<IBP_LABEL_TYPE(value.label ());
    qDebug()<<IBP_SWEEP_TYPE(value.sweep ());
    qDebug()<<IBP_FILTER_TYPE(value.filter ());
    qDebug()<<IBP_UNIT_TYPE(value.unit ());
    qDebug()<<"calibValue:\t"<<value.calibValue ();
    qDebug()<<"highScale:\t"<<value.highScale ();
    qDebug()<<"lowScale:\t"<<value.lowScale ();
    qDebug()<<"sign:\t"<<value.sign ();
    qDebug()<<"ppvMeasurement:\t"<<value.ppvMeasurement ();
    qDebug()<<"alwaysAutoScale:\t"<<value.alwaysAutoScale ();
    qDebug()<<"grid:\t"<<value.grid ();
    qDebug()<<"calib:\t"<<value.calib ();
    qDebug()<<"zero:\t"<<value.zero ();
    qDebug()<<"adjustScale:\t"<<value.adjustScale ();
    qDebug()<<"calibCoeff:\t"<<value.calibCoeff ();
}

void Ibp::getIBP2SettingData(RepIbpSetting value)
{
    alvandIbp2.IBPSetting = value ;
}

void Ibp::getIBP3SettingData(RepIbpSetting value)
{
    alvandIbp3.IBPSetting = value ;
}

void Ibp::getIBP4SettingData(RepIbpSetting value)
{
    alvandIbp4.IBPSetting = value ;
}

//=============================================================END


void Ibp::mainIBP(Ibp_Analysis& Analysis_Ibp)
{
    if(Analysis_Ibp.IBPDeviceSetting.standby () || Analysis_Ibp.IBPPatientSetting.id ()<=0)
    {
        ibpInitSetting(Analysis_Ibp);
        return;
    }

    ibpExtractSetting(Analysis_Ibp) ;
    ibpExecuteAlg(Analysis_Ibp) ;
    ibpCollectResult(Analysis_Ibp) ;

    // Send Results
    //  Analysis_Ibp.IBPSignalResult.setTimestamp(QDateTime::currentMSecsSinceEpoch());
    Analysis_Ibp.IBPParamResult.setTimestamp (0);
}

void Ibp::ibpInitSetting(Ibp_Analysis& Analysis_Ibp)
{
    Analysis_Ibp.Init_Para();                                   //Init Ibp_Analysis class
    Analysis_Ibp.Data_Store.Data_16                 = 1;        //Always 1
    Analysis_Ibp.Data_Store.Filter                  = 0;        //from UI //0=22Hz //1=16Hz //2=8Hz
    Analysis_Ibp.Data_Store.Flag_PPVON              = 0;        //from UI //0=OFF  //1=ON
    Analysis_Ibp.Data_Store.Zero_Offset             = 32768;    //from Alg after ZERO
    Analysis_Ibp.Data_Store.Calib_Coeff             = 1;        //from Alg after CALIB
    Analysis_Ibp.Data_Store.Scale_High              = 120;      //from UI -50~300
    Analysis_Ibp.Data_Store.Scale_Low               = 50;       //from UI -50~300
    Analysis_Ibp.Data_Store.Scale_Value             = 100;      //from UI - USELESS! //SCALE_MID_SIG= (SCALE_HIGH_SIG+SCALE_LOW_SIG)/2
    Analysis_Ibp.Data_Store.Label                   = 0;        //from UI // 0 = IBP , 1 = ART , 2 = PAP , 3 = CVP , 4 = LAP , 5 = RAP , 6 = LVP , 7 = RVP , 8 = ICP
    Analysis_Ibp.Data_Store.Calib_Adjust_Pressure   = 100;      //from UI 49~300
    Analysis_Ibp.Data_Store.Flag_DisCathAlarm       = 1;        //Always enabled
    Analysis_Ibp.Data_Store.IsAlwaysAutoScale       = 0;        //from UI //0=OFF  //1=ON
    Analysis_Ibp.Data_Store.Cmnd                    = 0;        //from UI //bitwise OR(|) with one or more from: 0x01: zero , 0x02: calib , 0x04 : Auto_Scale

    Analysis_Ibp.Data_Store.Scaled_Signal           = 128;      //reset graphical signal
}

void Ibp::ibpExtractSetting(Ibp_Analysis& Analysis_Ibp)
{
    Analysis_Ibp.Data_Store.Data_16                = 1 ; //Always 1
    Analysis_Ibp.Data_Store.BeatSet                = 0;  //Always 0
    Analysis_Ibp.Data_Store.Filter                 = Analysis_Ibp.IBPSetting.filter();
    Analysis_Ibp.Data_Store.Flag_PPVON             = Analysis_Ibp.IBPSetting.ppvMeasurement();
    Analysis_Ibp.Data_Store.Calib_Coeff            = Analysis_Ibp.IBPSetting.calibCoeff();        //from Alg after CALIB
    Analysis_Ibp.Data_Store.Scale_High             = Analysis_Ibp.IBPSetting.highScale();
    Analysis_Ibp.Data_Store.Scale_Low              = Analysis_Ibp.IBPSetting.lowScale();
    Analysis_Ibp.Data_Store.Label                  = Analysis_Ibp.IBPSetting.label();
    Analysis_Ibp.Data_Store.Calib_Adjust_Pressure  = Analysis_Ibp.IBPSetting.calibValue();
    Analysis_Ibp.Data_Store.Flag_DisCathAlarm      = 1; // Always enabled
    //Analysis_Ibp.Data_Store.IsAlwaysAutoScale      = Analysis_Ibp.IBPSetting.alwaysAutoScale();           //new alwaysAutoScale method perform in UI: call "adjustscale" button every 5 seconds

    if(Analysis_Ibp.IBPDeviceSetting.demo()==true)
    {
        Analysis_Ibp.Data_Store.Zero_Offset=32767;
        Analysis_Ibp.Data_Store.Calib_Coeff=1;
    }

    //If demo mode is active or IBP_FLAG_NO_SENSOR three keys(zero,calib,adjust) will be inactive in UI, so we need no further rules here.
    if(Analysis_Ibp.IBPSetting.zero()==true && Analysis_Ibp.IBPParamResult.msgZero ()==IBP_ZERO_INIT)
    {
        Analysis_Ibp.Data_Store.Cmnd |=0x01 ;
        Analysis_Ibp.Data_Store.Zero_Message=0;
    }
    else if(Analysis_Ibp.IBPSetting.calib()==true && Analysis_Ibp.IBPParamResult.msgCalib ()==IBP_CALIB_INIT)
    {
        Analysis_Ibp.Data_Store.Cmnd |=0x02 ;
        Analysis_Ibp.Data_Store.Calib_Message=0;
    }
    else if(Analysis_Ibp.IBPSetting.adjustScale ()==true && Analysis_Ibp.IBPParamResult.msgAdjustScale ()==IBP_ADJUST_SCALE_INIT)
    {
        Analysis_Ibp.Data_Store.Cmnd |=0x04 ;
    }
}

void Ibp::ibpExecuteAlg(Ibp_Analysis& Analysis_Ibp)
{
    QVector<quint8> mydata;
    QVector<float> pressureData;

    const int sampleCount = Analysis_Ibp.IBPData.ibpData().size();

    mydata.reserve(sampleCount);
    pressureData.reserve(sampleCount);

    for(quint16 sampleCounter = 0;
        sampleCounter < Analysis_Ibp.IBPData.ibpData().size();
        sampleCounter++)
    {
        Analysis_Ibp.Data_Store.Raw_Signal =
                Analysis_Ibp.IBPData.ibpData().at(sampleCounter);

        Analysis_Ibp.Main();

        mydata.append(Analysis_Ibp.Data_Store.Scaled_Signal);
        pressureData.append(Analysis_Ibp.pressureSignalMmHg);
    }

    Analysis_Ibp.IBPSignalResult.setIbpData(mydata);
    //Raw words of the analog board (central)
    Analysis_Ibp.IBPSignalResult.setRawData(Analysis_Ibp.IBPData.ibpData());
    Analysis_Ibp.IBPSignalResult.setIbpPressureData(pressureData);
}

void Ibp::ibpCollectResult(Ibp_Analysis& Analysis_Ibp)
{
    // Check Flag
    Analysis_Ibp.IBPParamResult.setMsgFlag (IBP_FLAG_INIT);
    if((Analysis_Ibp.Data_Store.Flag&0x01)==0x01)
    {
        Analysis_Ibp.IBPParamResult.setMsgFlag (IBP_FLAG_NO_SENSOR);
    }
    else if((Analysis_Ibp.Data_Store.Flag&0x12)==0x12)
    {
        Analysis_Ibp.IBPParamResult.setMsgFlag (IBP_FLAG_ART_CATH_DISCONNECT);
    }
    else if((Analysis_Ibp.Data_Store.Flag&0x10)==0x10)
    {
        Analysis_Ibp.IBPParamResult.setMsgFlag (IBP_FLAG_STATIC_PRESSURE);
    }
    else if((Analysis_Ibp.Data_Store.Flag&0x04)==0x04)
    {
        Analysis_Ibp.IBPParamResult.setMsgFlag (IBP_FLAG_OUT_OF_SCALE);
    }
    else if((Analysis_Ibp.Data_Store.Flag&0x08)==0x08)
    {
        Analysis_Ibp.IBPParamResult.setMsgFlag (IBP_FLAG_SEARCH);
    }

    // Check Zero
    Analysis_Ibp.IBPParamResult.setMsgZero (IBP_ZERO_INIT);
    if((Analysis_Ibp.Data_Store.Zero_Message&0x20)==0x20)
    {
        Analysis_Ibp.IBPParamResult.setMsgZero (IBP_ZERO_IN_PROGRESS);
    }
    else if((Analysis_Ibp.Data_Store.Zero_Message&0x02)==0x02)
    {
        Analysis_Ibp.IBPParamResult.setMsgZero (IBP_ZERO_UNSTABLE_PRESSURE);
        Analysis_Ibp.Data_Store.Zero_Message=0;
    }
    else if((Analysis_Ibp.Data_Store.Zero_Message&0x04)==0x04)
    {
        Analysis_Ibp.IBPParamResult.setMsgZero (IBP_ZERO_OVER_RANGE);
        Analysis_Ibp.Data_Store.Zero_Message=0;
    }
    else if((Analysis_Ibp.Data_Store.Zero_Message&0x08)==0x08)
    {
        Analysis_Ibp.IBPParamResult.setMsgZero (IBP_ZERO_OK);
        Analysis_Ibp.Data_Store.Zero_Message=0;
        //Analysis_Ibp.Data_Store.Calib_Coeff =1; //Shalbaf
    }

    // Check Calib
    Analysis_Ibp.IBPParamResult.setMsgCalib (IBP_CALIB_INIT);
    if((Analysis_Ibp.Data_Store.Calib_Message&0x10)==0x10)
    {
        Analysis_Ibp.IBPParamResult.setMsgCalib (IBP_CALIB_IN_PROGRESS);
    }
    else if((Analysis_Ibp.Data_Store.Calib_Message&0x02)==0x02)
    {
        Analysis_Ibp.IBPParamResult.setMsgCalib (IBP_CALIB_UNSTABLE_PRESSURE);
        Analysis_Ibp.Data_Store.Calib_Message=0;
    }
    else if((Analysis_Ibp.Data_Store.Calib_Message&0x04)==0x04)
    {
        Analysis_Ibp.IBPParamResult.setMsgCalib (IBP_CALIB_OVER_RANGE);
        Analysis_Ibp.Data_Store.Calib_Message=0;
    }
    else if((Analysis_Ibp.Data_Store.Calib_Message&0x08)==0x08)
    {
        Analysis_Ibp.IBPParamResult.setMsgCalib (IBP_CALIB_OK);
        Analysis_Ibp.Data_Store.Calib_Message=0;
        Analysis_Ibp.IBPParamResult.setAdjustCalibCoeff(Analysis_Ibp.Data_Store.Calib_Coeff);
    }

    // Check Adjust Scale
    Analysis_Ibp.IBPParamResult.setMsgAdjustScale (IBP_ADJUST_SCALE_INIT) ;
    if(Analysis_Ibp.IBPSetting.adjustScale ()==true)
    {
        Analysis_Ibp.IBPParamResult.setMsgAdjustScale (IBP_ADJUST_SCALE_OK) ;
        Analysis_Ibp.IBPParamResult.setAdjustHighScale (Analysis_Ibp.Data_Store.Scale_High);
        Analysis_Ibp.IBPParamResult.setAdjustLowScale (Analysis_Ibp.Data_Store.Scale_Low);
    }

    // Collect UI parameters
    if(Analysis_Ibp.IBPParamResult.msgFlag()==IBP_FLAG_NO_SENSOR)
    {
        Analysis_Ibp.IBPParamResult.setSys(IBP_BLANK_NUMBER) ;
        Analysis_Ibp.IBPParamResult.setDia(IBP_BLANK_NUMBER);
        Analysis_Ibp.IBPParamResult.setMean(IBP_BLANK_NUMBER);
        Analysis_Ibp.IBPParamResult.setRtoR(IBP_BLANK_NUMBER);
        Analysis_Ibp.IBPParamResult.setPpv (IBP_BLANK_NUMBER);
        Analysis_Ibp.IBPParamResult.setBeatSet(0) ;
    }
    else
    {
        if(Analysis_Ibp.Data_Store.Systolic==352 || Analysis_Ibp.Data_Store.Systolic==-100)
        {
            Analysis_Ibp.IBPParamResult.setSys(IBP_BLANK_NUMBER) ;
        }
        else
        {
            Analysis_Ibp.IBPParamResult.setSys(Analysis_Ibp.Data_Store.Systolic) ;
        }

        if(Analysis_Ibp.Data_Store.Diastolic==352 || Analysis_Ibp.Data_Store.Diastolic==-100)
        {
            Analysis_Ibp.IBPParamResult.setDia(IBP_BLANK_NUMBER);
        }
        else
        {
            Analysis_Ibp.IBPParamResult.setDia(Analysis_Ibp.Data_Store.Diastolic);
        }

        if(Analysis_Ibp.Data_Store.Mean==352 || Analysis_Ibp.Data_Store.Mean==-100)
        {
            Analysis_Ibp.IBPParamResult.setMean(IBP_BLANK_NUMBER);
        }
        else
        {
            Analysis_Ibp.IBPParamResult.setMean(Analysis_Ibp.Data_Store.Mean);
        }

        if(Analysis_Ibp.Data_Store.RToR==-1)
        {
            Analysis_Ibp.IBPParamResult.setRtoR(IBP_INVALID_NUMBER);
        }
        else
        {
            Analysis_Ibp.IBPParamResult.setRtoR(Analysis_Ibp.Data_Store.RToR);
        }

        if(Analysis_Ibp.Data_Store.PPV_Methodpicco==-1)
        {
            Analysis_Ibp.IBPParamResult.setPpv (IBP_INVALID_NUMBER);
        }
        else
        {
            Analysis_Ibp.IBPParamResult.setPpv(Analysis_Ibp.Data_Store.PPV_Methodpicco);
        }

        Analysis_Ibp.IBPParamResult.setBeatSet(Analysis_Ibp.Data_Store.BeatSet) ;
    }
}


