#include "spo2.h"
#include "Algorithms/IBP/IBP_Anal.h"

Spo2::Spo2(QObject *parent) : QObject(parent)
{

    PLETHSignalAverage = 0;
    SPO2SignalBack = 0;
    timestampCounter=0;
}
/* receive from server. */
void Spo2::getRainbowData(RepRainbow value)
{
    if(deviceconfig.Demo == true){
        RepSpO2Result mySpO2Signal;
        mySpO2Signal.setSignalData(value.signalData());
        Q_EMIT sendOutSpo2SignalData(mySpO2Signal);

        RepSpO2ParamResult mySpo2Param;

        mySpo2Param.setSpo2(value.spo2());
        mySpo2Param.setPr(value.pr ());
        mySpo2Param.setPi(value.pi ());
        mySpo2Param.setPvi(value.pvi ());

        Q_EMIT sendOutSpo2ParamData(mySpo2Param);
    }
    else {

        if(!value.signalData().empty()){


            getSpo2SignalData(value.signalData().at(0),value.signalData().at(1));

        }
        //  qDebug()<<value.pvi();

        //  if(value.spo2() != 0){
        Spo2Param.SPO2 = masimoRound_10(value.spo2(),100,10,1);
        // }
        // if(value.pr() != 0){
        Spo2Param.PR = masimoRound_10(value.pr(),240,1,0);
        // }
        // if(value.pi() != 0){
        Spo2Param.PI = masimoRound_10(value.pi(),20,1000,3);
        // }
        // if(value.pvi() != 0){
        Spo2Param.PVI = masimoRound_10(value.pvi(),100,10,1);
        //}
        // if(value.sensorType() != 0){
        Spo2Param.SENSORTYPE = (SPO2_SENSORTYPE)value.sensorType();
        //}
        //if(value.sensorFailure() != 0){
        Spo2Param.SENSORFAILURE = (SPO2_SENSORFAILURE)value.sensorFailure();
        //}

        RepSpO2ParamResult mySpo2Param;

        mySpo2Param.setSpo2(Spo2Param.SPO2);
        mySpo2Param.setPr(Spo2Param.PR);
        mySpo2Param.setPi(Spo2Param.PI);
        mySpo2Param.setPvi(Spo2Param.PVI);
        mySpo2Param.setSensorType(Spo2Param.SENSORTYPE);
        mySpo2Param.setSensorFailure(Spo2Param.SENSORFAILURE);
        mySpo2Param.setTimestamp(QDateTime::currentMSecsSinceEpoch());

        Q_EMIT sendOutSpo2ParamData(mySpo2Param);
    }
}

void Spo2::getIDeviceSettingData(RepDeviceSetting value)
{
    deviceconfig.Demo = value.demo();




}

void Spo2::getSpo2SignalData(uint8_t w1,uint8_t w2)
{


    Q_EMIT sendOutSpo2SignalData(deCodeSpo2Signal(w1,w2));


}

float Spo2::masimoRound_10(quint16 Input, quint16 Limit, quint16 Divide, quint8 DigitPoint)
{
    float  data1;
    float  data2;

    if(Divide<=0)
    {
        return 0;
    }

    if(Input<=(Limit*Divide))
    {
        data2=(float)(Input-(Input/Divide)*Divide);

        data2/=Divide;
        switch(DigitPoint)
        {
        case 1: // round in 1 point
            if(data2 >= 0.5)
            {
                Input/=Divide;
                Input*=Divide;
                Input+=Divide;
            }
            break;
        case 2: // round in 2 point
            data2*=100;
            data2=data2-(int)(data2/10+0.000001)*10;
            data2/=10;
            if(data2 >= 0.5)
            {
                Input/=(Divide/10);
                Input*=(Divide/10);
                Input+=(Divide/10);
            }
            break;
        case 3: // round in 3 point
            //              data2*=1000;
            //              data2=data2-(Int)(data2/10+0.000001)*10;
            //              data2/=10;
            //              if(data2 >= 0.5)
            //              {
            //                Input/=(Divide/100);
            //                Input*=(Divide/100);
            //                Input+=(Divide/100);
            //              }

            //              data2=(Float)(Input-(Input/Divide)*Divide);
            //              data2/=Divide;
            //
            data2*=100;
            data2=data2-(int)(data2/10+0.000001)*10;
            data2/=10;
            if(data2 >= 0.5)
            {
                Input/=(Divide/10);
                Input*=(Divide/10);
                Input+=(Divide/10);
            }
            break;
        }

        data1=(float)Input/Divide;
        if(data1>Limit)
        {
            data1=-1;//(float)INVALID_NUMBER;
        }
    }
    else
    {
        data1=-1;//(float)BLANK_NUMBER;
    }
    return data1;
}

RepSpO2Result Spo2::deCodeSpo2Signal(quint8 w1,quint8 w2)
{



    QVector<quint8>  PlethData;


    quint8 u1=0;
    quint8 SigData;

    u1 = 127-((Char)w1);
    //qDebug()<<u1;
    //qDebug()<<w2;
    // SpO2 Beat Detect
    if((w1 & 0x01)==0x01)    // MSX
    {
       // SSpo2SoftPro.RT[Modul_Num].IsBeat^=True;
    }

    if(u1 > 253)
    {
        u1 = 253;
    }
    else if(u1 < 1)
    {
        u1 = 1;
    }

    switch (PLETHSignalAverage++) {
    case 0:
        SigData = (((SPO2SignalBack*5)+(u1*3))>>3);
        if(SigData > 253)
        {
            SigData = 253;
        }
        else if(SigData < 1)
        {
            SigData = 1;
        }
        PlethData.append(SigData);
        PlethData.append(u1);

        break;
    case 1:
        SigData = (((SPO2SignalBack*3)+(u1*5))>>3);
        if(SigData > 253)
        {
            SigData = 253;
        }
        else if(SigData < 1)
        {
            SigData = 1;
        }
        PlethData.append(SigData);


        break;
    case 2:
        SigData = (((SPO2SignalBack*6)+(u1*2))>>3);
        if(SigData > 253)
        {
            SigData = 253;
        }
        else if(SigData < 1)
        {
            SigData = 1;
        }
        PlethData.append(SigData);

        SigData = ((SPO2SignalBack+(u1*7))>>3);
        if(SigData > 253)
        {
            SigData = 253;
        }
        else if(SigData < 1)
        {
            SigData = 1;
        }
        PlethData.append(SigData);


        break;
    case 3:
        SigData = ((SPO2SignalBack+u1)>>1);
        if(SigData > 253)
        {
            SigData = 253;
        }
        else if(SigData < 1)
        {
            SigData = 1;
        }
        PlethData.append(SigData);

        break;
    case 4:
        SigData = (((SPO2SignalBack*7)+u1)>>3);
        if(SigData > 253)
        {
            SigData = 253;
        }
        else if(SigData < 1)
        {
            SigData = 1;
        }
        PlethData.append(SigData);

        SigData = (((SPO2SignalBack*2)+(u1*6))>>3);
        if(SigData > 253)
        {
            SigData = 253;
        }
        else if(SigData < 1)
        {
            SigData = 1;
        }
        PlethData.append(SigData);

        PLETHSignalAverage=0;
        break;
    default:
        PLETHSignalAverage=0;

    }
    SPO2SignalBack = u1;

    if(timestampCounter>= 1000){
        timestampCounter=0;
    }

    RepSpO2Result mySpO2Signal;
    mySpO2Signal.setSignalData(PlethData);
    mySpO2Signal.setTimestamp (timestampCounter++);
    //qDebug()<<mySpO2Signal.signalData ();
   // qDebug()<<mySpO2Signal.timestamp ();
    //    file.append(PlethData);
    //     contfile++;
    //     if(contfile == 200){
    //          qDebug() << " *********************************************************";
    //         writetoFile(file);
    //         exit(0);
    //     }

    return mySpO2Signal;

}

void Spo2::writetoFile(const QVector<quint8> &data)
{
    QFile file("/root/Spo2Demo.txt");
    // Trying to open in WriteOnly and Text mode
    if(!file.open(QFile::WriteOnly |
                  QFile::Text))
    {
        // showStatusMessage("Could not open file for writing",MSGINFO);
        return;
    }else {
        //showStatusMessage("writetoFile",MSGINFO);
    }

    // To write text, we use operator<<(),
    // which is overloaded to take
    // a QTextStream on the left
    // and data types (including QString) on the right

    QTextStream out(&file);
    for(int i=0;i<data.size ();++i)
        out << data[i]<<"\n";
    file.flush();
    file.close();


    //tofile
    //      contfile++;
    //      if(contfile==2000){
    //           qDebug() << " *********************************************************";
    //          writetoFile(file);
    //          exit(0);
    //      }


}


