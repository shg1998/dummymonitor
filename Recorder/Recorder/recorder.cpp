#include "recorder.h"
#include <Recorder/rd2_recorder.h>
#include <QDebug>
//#include "wiringPi.h"
#include "Global.h"
#include <string.h>
#include <QString>
#include <QFile>
//#include"dialog.h"
//#include"dialog.h"
//#include "qextserialport.h"
//#include"qextserialenumerator.h"
#include<QtSerialPort/QSerialPort>
#include<QtSerialPort/QtSerialPort>
#include<QtSerialPort/QSerialPortInfo>
#include <QThread>
#include <qdateconvertor.h>
#include "PortGUI.h"
#include "Font.hpp"
#include "PublicFont.h"
extern U8 putMeminFile2();
/************************************************************************************//*!**
* @fn    Recorder::Recorder()
* @berif ...k
*
* @par
* ...
*
* @author        koroush eskandary
* @version       1.0
* @date          ...n
*
* @param[in]     ...         ...
* @param[out]    ...         ...
*
* @return        None
*
******************************************************************************************/

Recorder::Recorder()
{
    //#if(RECORDER_DEVICE==BOARD)
    //  file.setFileName("/sys/class/gpio/pioB26/value");
    //   file.open(QIODevice::ReadOnly);
    //   file1.setFileName("/sys/class/gpio/pioB16/value");
    //   file1.open(QIODevice::ReadOnly);
    //#endif
    initData();
    connect(&_delay, SIGNAL(timeout()), this, SLOT(delay_timeout()));
    connect(&Timer_Draw_real, SIGNAL(timeout()), this, SLOT(Timer_Draw_real_timeout()));
    connect(&Timer_Data_Log_real, SIGNAL(timeout()),  this,SLOT(Timer_Data_Log_real_timeout()));
    connect(&_RhythmDelay, SIGNAL(timeout()),  this,SLOT(RhythmDelay_timeout()));
    connect(&send_group_Timer, SIGNAL(timeout()),  this,SLOT(send_group_Timer_timeout()));
       connect(&send_group_change, SIGNAL(timeout()),  this,SLOT(send_group_change_timeout()));
    connect(&measurment_delay, SIGNAL(timeout()),  this,SLOT(measurment_delay_timeout()));
    connect(&_delay_without_header, SIGNAL(timeout()),  this,SLOT(_delay_without_header_timeout()));
    connect(&_delay_for_reset, SIGNAL(timeout()),  this,SLOT(_delay_for_reset_timeout()));
    connect(&Timer_checklead, SIGNAL(timeout()),  this,SLOT(Timer_checklead_timeout()));
    connect(&_delay_realse_recorder, SIGNAL(timeout()),  this,SLOT(_delay_realse_recorder_timeout()));
    connect(&_delay_manual, SIGNAL(timeout()),  this,SLOT(_delay_manual_timeout()));
    connect(&_delay_record_measurment, SIGNAL(timeout()),  this,SLOT(_delay_record_measurment_timeout()));
     connect(&_delay_line_feed, SIGNAL(timeout()),  this,SLOT(_delay_line_feed_timeout()));
            connect(&send_msg_end, SIGNAL(timeout()),  this,SLOT(send_msg_end_timeout()));
                 connect(&send_msg_end_measur, SIGNAL(timeout()),  this,SLOT(send_msg_end_measur_timeout()));
    //#if (RECORDER_DEVICE==BOARD)

    //    PortSettings settings = {BAUD115200, DATA_8, PAR_NONE, STOP_1, FLOW_OFF,10};
    //    Port = new QextSerialPort("ttyS2", settings, QextSerialPort::EventDriven);
    //#elif (RECORDER_DEVICE==PC)
    //    PortSettings settings = {BAUD115200, DATA_8, PAR_NONE, STOP_1, FLOW_HARDWARE,10};
    //    Port = new QextSerialPort("ttyUSB0", settings, QextSerialPort::EventDriven);
    //#endif

    _PortRecorder.setBaudRate(QSerialPort::Baud230400);
    _PortRecorder.setDataBits(QSerialPort::Data8);
    _PortRecorder.setParity(QSerialPort::NoParity);
    _PortRecorder.setStopBits(QSerialPort::OneStop);
    _PortRecorder.setFlowControl(QSerialPort::HardwareControl);
    #if defined(Q_PROCESSOR_ARM)
        _PortRecorder.setPortName("/dev/ttyAMA2");;//elector
    #else
        _PortRecorder.setPortName("ttyRecorder");//computer
    #endif

    if(_PortRecorder.open(QIODevice::ReadWrite))
    {
        qDebug()<< "RECport open" ;
    }
    else
    {
        qDebug()<< "RECport not open";
    }
    //_sleeper.msleep(100);
    //   #if (RECORDER_DEVICE==BOARD)

    rec_msg.clear();
    #if defined(Q_PROCESSOR_ARM)
    QProcess1.execute("/bin/sh -c \"raspi-gpio set 25 op\"");
    QProcess1.execute("/bin/sh -c \"raspi-gpio set 25 dh\"");

    QProcess1.execute("/bin/sh -c \"raspi-gpio set 25 dl\"");
#else
    QString tem=NULL;
              QByteArray tem1=NULL;
             tem.append(RD_Reset(post));
               tem1.append(QByteArray::fromHex(tem.toLatin1()));
              _PortRecorder.write(tem1,tem1.length()) ;
#endif

    //   QProcess1.execute("/bin/sh -c \"echo 0 > /sys/class/gpio/pioB16/value\"");
    //   _delay_realse_recorder.start(200);
    //   #elif (RECORDER_DEVICE==PC)
    connect(&_PortRecorder, SIGNAL(readyRead()), this, SLOT(ReadyReadStatus()));
    //wiringPiSetup();
    // wiringPiSetupGpio();
    //#endif
    // Write To File


}
void  Recorder::_delay_realse_recorder_timeout()
{
    _delay_realse_recorder.stop();
    //connect(_PortRecorder, SIGNAL(readyRead()), SLOT(ReadyReadStatus()));
}
void Recorder::send_msg_end_timeout()
{
    send_msg_end.stop();
   sendisend();
}
void Recorder::send_msg_end_measur_timeout()
{
    send_msg_end_measur.stop();
    sendisend();
}
void Recorder::_delay_record_measurment_timeout()
{
    _delay_record_measurment.stop();
 //sendisend();
}
void Recorder::_delay_line_feed_timeout()
{

    _delay_line_feed.stop();
  line_feed();
}
void Recorder::_delay_manual_timeout()
{
     Timer_Data_Log_real.start();
    _delay_manual.stop();
}
void Recorder::delay_timeout()
{

    _delay.stop();


    if(Automode==true)
    {
        if(Data.RecSetting.UserSettingInfo.Header==STATUS_ON)
        {
            Timer_Data_Log_real.start();

            send_group_Timer.start(rec_time_draw*1200+6000);

            Timer_Draw_real.setInterval(rec_time_draw*1000+(space_length)*2.7);
            Timer_Draw_real.start();
            Timer_checklead.setInterval((rec_time_draw*1000+(space_length)*2.7)/3);
            Timer_checklead.start();

            start_recording=1;
            //sendisRecTrace();
        }
        else
        {
            log_start=true;
            Timer_Draw_real.setInterval(rec_time_draw*1000+(space_length)*2.7);
            send_group_Timer.start(rec_time_draw*1200+2000);
            Timer_Draw_real.start();


            start_recording=1;
            //sendisRecTrace();
            _delay_without_header.start();
        }

    }
    else
    {
        if(Data.RecSetting.UserSettingInfo.Header==STATUS_ON)manual();
        else {

            _delay_without_header.start();
            manual();
            start_recording=1;
            //sendisRecTrace();
        }
    }


}
void Recorder::space_speed12()
{
    QString tem=NULL;

    //#if (RECORDER_DEVICE==BOARD)
    //   file.open(QIODevice::ReadOnly);
    //#endif

    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
    //    tem.append(RD_SelectCharacter("0"));
    //    tem.append(RD_VoltageWarningThreshold("10.5"));
    //    tem.append(RD_VoltageErrorThreshold("10"));
    // tem.append(RD_ClearPage());
    tem.append(RD_TimeUnits_TimeAxisScale_SampleThrouput(SECONDS,"12.5","2400"));
    tem.append(RD_SetTrace("5",true,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("4",true,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("3",true,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("2",true,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("1",true,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("0",true,"0",THIN,"1","400"));
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));

    tem.append(RD_StartRecording(REPORT));
    //tem.append(INDEX_1mV_DATA);
    data_rec.append(QByteArray::fromHex(tem.toLatin1()));

    tem.clear();
    for(quint16 i=0;i<700;i++)//fasele az trace
    {
        tem.append(29);
        tem.append(24);
        tem.append(64);
        tem.append(QChar (0));
        tem.append(64);
        tem.append(QChar (0));
        tem.append(64);
        tem.append(QChar (0));
        tem.append(64);
        tem.append(QChar (0));
        tem.append(64);
        tem.append(QChar (0));
        tem.append(64);
        tem.append(QChar (0));
        tem.append(64);
        tem.append(QChar (0));
        tem.append(64);
        tem.append(QChar (0));
        tem.append(64);
        tem.append(QChar (0));
        tem.append(64);
        tem.append(QChar (0));
        tem.append(64);
        tem.append(QChar (0));
        tem.append(64);
        tem.append(QChar (0));
    }

    data_rec.append(tem.toLatin1());
    // data_rec.append(space_Qbyte(10));
    size=size+data_rec.size();
    Timer_Data_Log_real.start();

}
void Recorder::measurment_delay_timeout()
{
    measurment_delay.stop();
   // measurment_status=false;
    //QProcess1.execute("/bin/sh -c \"echo 1 > /sys/class/gpio/pioB16/value\"");
    //QProcess1.execute("/bin/sh -c \"echo 0 > /sys/class/gpio/pioB16/value\"");
    // file.open(QIODevice::ReadOnly);
    data_rec.clear();
    con=0;
    size=0;
    _PortRecorder.clear(QSerialPort::AllDirections);
    rec_msg.clear();
#if defined(Q_PROCESSOR_ARM)

QProcess1.execute("/bin/sh -c \"raspi-gpio set 25 dh\"");

QProcess1.execute("/bin/sh -c \"raspi-gpio set 25 dl\"");
#else
QString tem=NULL;
          QByteArray tem1=NULL;
         tem.append(RD_Reset(post));
           tem1.append(QByteArray::fromHex(tem.toLatin1()));
          _PortRecorder.write(tem1,tem1.length()) ;
#endif
    data_rec.append(print_measurement());
    size+=data_rec.size();
    Timer_Data_Log_real.start();


    if(measurment_status_delay==detail)
    {
       _delay_record_measurment.start(20000);
    }
    else
    {
     _delay_record_measurment.start(10000);
    }
    mesurment_flag=1;
}
void Recorder::_delay_without_header_timeout()
{
    _delay_without_header.stop();
    if(Automode==false)Timer_Data_Log_real.start();
    else
    {
        Timer_Data_Log_real.start();


        send_group_Timer.start(rec_time_draw*1200+2000);




        start_recording=1;
        //sendisRecTrace();
    }
}
void Recorder::send_group_change_timeout()
{

 quint32 time=0;

      change_group++;
 send_group_change.stop();
    if(choose_mode=="AUTO 3"||choose_mode=="AUTO 3+1"||choose_mode=="AUTO 3+2"||choose_mode=="AUTO 3+3")
    {

        if(change_group==1 )
        {
            if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)time=(RecTime+2)*1700;
       else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)time=(RecTime+1)*1750;
       else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)time=(RecTime+0.5)*2300;
       else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)time=(RecTime)*2500;
              send_group_change.start(time);
            SendGroup(3,2);

        }
        else if(change_group==2 )
        {
            if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)time=(RecTime+2)*1700;
       else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)time=(RecTime+1)*1750;
       else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)time=(RecTime+0.5)*2300;
       else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)time=(RecTime)*2500;
              send_group_change.start(time);
            SendGroup(3,3);
        }
        else if(change_group==3 )
        {
            if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)time=((RecTime+2)*1700)+3000;
       else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)time=((RecTime+1)*1750)+2000;
       else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)time=((RecTime+0.5)*2300)+1000;
       else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)time=((RecTime)*2500)+500;
              send_group_change.start(time);
            SendGroup(3,4);

        }
        else if(change_group==4 )
        {
            SendGroup(3,1);
            change_group=0;
            send_group_change.stop();
         //    send_msg_end.start(5000);
        }
    }
    else if(choose_mode=="AUTO 6"||choose_mode=="AUTO 6+3"||choose_mode=="AUTO 6+2"||choose_mode=="AUTO 6+1")
    {
        if(change_group==1 )
        {
            if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)time=((RecTime+2)*1700)+3000;
       else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)time=((RecTime+2)*1750)+2000;
       else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)time=((RecTime+2)*2300)+1000;
       else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)time=((RecTime+2)*2500)+500;
              send_group_change.start(time);
            SendGroup(6,2);

        }
        else if(change_group==2 )
        {
            SendGroup(6,1);
            change_group=0;
            send_group_change.stop();
           //  send_msg_end.start(5000);
        }
    }
 else if(choose_mode=="AUTO 12")
    {
         SendGroup(12,1);
        change_group=0;
        send_group_change.stop();
       //  send_msg_end.start(5000);
    }


}
void Recorder::send_group_Timer_timeout()
{



    send_group_state++;

    if(choose_mode=="AUTO 3"||choose_mode=="AUTO 3+1"||choose_mode=="AUTO 3+2"||choose_mode=="AUTO 3+3")
    {


         if(send_group_state==4 )
        {

            send_group_state=0;
            send_group_Timer.stop();

        }
    }
    else if(choose_mode=="AUTO 6"||choose_mode=="AUTO 6+3"||choose_mode=="AUTO 6+2"||choose_mode=="AUTO 6+1")
    {

        if(send_group_state==2 )
        {

            send_group_state=0;
            send_group_Timer.stop();

        }
    }
 else if(choose_mode=="AUTO 12")
    {
        send_group_state=0;
        send_group_Timer.stop();

    }


}

void Recorder::RhythmDelay_timeout()
{

    //    qint8 lb=0;
    //    qint8 hb=0;
    //    qint16 data_buff=0;
    //    if(state_lead==0) Pluse_OFFSET=I_OFFSET_6;
    //    else if(state_lead==1) Pluse_OFFSET=II_OFFSET_6;
    //    else if(state_lead==2) Pluse_OFFSET=III_OFFSET_6;
    //    else if(state_lead==3) Pluse_OFFSET=AVR_OFFSET_6;
    //    else if(state_lead==4) Pluse_OFFSET=AVL_OFFSET_6;
    //    else if(state_lead==5) Pluse_OFFSET=AVF_OFFSET_6;

    //    for(quint32 x=0;x<buffer_rhythm.size();x++)
    //    {


    //        // buffer_rhythm_by_lead[state_lead].append(buffer_rhythm[x]);
    //        data_buff=buffer_rhythm[x];
    //        data_buff=(data_buff+Pluse_OFFSET.toInt());
    //        hb=data_buff >>8;
    //        hb=hb & 0x00FF;
    //        buffer_rhythm_by_lead[state_lead].append(hb);
    //        lb=data_buff & 0x00FF;
    //        buffer_rhythm_by_lead[state_lead].append(lb);




    //    }
    //    buffer_rhythm.clear();
    //    state_lead++;
    //    if(state_lead>5)
    //    {
    //        QByteArray temp=0;
    //        QByteArray databuf=0;
    //        quint32 buffer_size=65535;
    //        _RhythmDelay.stop();
    //        state_lead=0;
    //        log_start=false;
    ////           qDebug()<<"WWWWWWWWWWWWWW";

    ////           qDebug()<<buffer_rhythm_by_lead[0].size();
    ////           qDebug()<<buffer_rhythm_by_lead[1].size();
    ////           qDebug()<<buffer_rhythm_by_lead[2].size();
    ////           qDebug()<<buffer_rhythm_by_lead[3].size();
    ////           qDebug()<<buffer_rhythm_by_lead[4].size();
    ////           qDebug()<<buffer_rhythm_by_lead[5].size();
    ////          qDebug()<<"eeeeeeeeeeeeeeeee";
    //        for (quint8 i= 0; i< 6; i++)
    //        {
    //            if(buffer_rhythm_by_lead[i].size()<buffer_size)
    //            {
    //                buffer_size=buffer_rhythm_by_lead[i].size();
    //            }
    //        }
    //        //qDebug()<<buffer_size;

    //        for(quint32 i=0;i<buffer_size;i=i+2)
    //        {


    //            databuf.append(buffer_rhythm_by_lead[0].at(i));
    //            databuf.append(buffer_rhythm_by_lead[0].at(i+1));
    //            databuf.append(buffer_rhythm_by_lead[1].at(i));
    //            databuf.append(buffer_rhythm_by_lead[1].at(i+1));
    //            databuf.append(buffer_rhythm_by_lead[2].at(i));
    //            databuf.append(buffer_rhythm_by_lead[2].at(i+1));
    //            databuf.append(buffer_rhythm_by_lead[3].at(i));
    //            databuf.append(buffer_rhythm_by_lead[3].at(i+1));
    //            databuf.append(buffer_rhythm_by_lead[4].at(i));
    //            databuf.append(buffer_rhythm_by_lead[4].at(i+1));
    //            databuf.append(buffer_rhythm_by_lead[5].at(i));
    //            databuf.append(buffer_rhythm_by_lead[5].at(i+1));

    //            temp.append(RD_FormatTraceData(databuf,0,0));
    //            databuf.clear();


    //        }
    //        data_rec.append(temp);
    //        size=size+temp.size();
    //        temp.clear();
    //        space_Qstring(20,false);
    //        Timer_Data_Log_real.start();
    //        //send_group_Timer.start();
    //    }
    QByteArray temp=0;
    QByteArray databuf=0;
    qint8 lb=0;
    qint8 hb=0;
    qint16 data_buff=0;
    qint32 data_buff_size=0;

    _RhythmDelay.stop();
    log_start=false;

    if(rec_speed=="6.25"&&choose_mode=="RHYTHM_1"&&( TimeRhythm==30|| TimeRhythm==60|| TimeRhythm==90))
    {
        data_buff_size=buffer_rhythm[0].size();
        data_buff_size=data_buff_size/4;
        Pluse_OFFSET=I_OFFSET;
        for(quint32 i=0;i<data_buff_size;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[0].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[0].append(lb);

        }


        Pluse_OFFSET=II_OFFSET;
        for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[1].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[1].append(lb);

        }


        Pluse_OFFSET=III_OFFSET;
        for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[2].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[2].append(lb);

        }


        Pluse_OFFSET=AVR_OFFSET;
        for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[3].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[3].append(lb);

        }
        for(quint32 i=0;i<data_buff_size*2;i=i+2)
        {
            databuf.append(buffer_rhythm_by_lead[0].at(i));
            databuf.append(buffer_rhythm_by_lead[0].at(i+1));
            databuf.append(buffer_rhythm_by_lead[1].at(i));
            databuf.append(buffer_rhythm_by_lead[1].at(i+1));
            databuf.append(buffer_rhythm_by_lead[2].at(i));
            databuf.append(buffer_rhythm_by_lead[2].at(i+1));
            databuf.append(buffer_rhythm_by_lead[3].at(i));
            databuf.append(buffer_rhythm_by_lead[3].at(i+1));
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);



            temp.append(RD_FormatTraceData(databuf,0,0));
            databuf.clear();

        }
    }
   else if((rec_speed=="6.25"&&choose_mode=="RHYTHM_1"&&( TimeRhythm==120|| TimeRhythm==150|| TimeRhythm==180))||(rec_speed=="12.5"&&choose_mode=="RHYTHM_1"&&( TimeRhythm==30|| TimeRhythm==60|| TimeRhythm==90)))
    {
        data_buff_size=buffer_rhythm[0].size();
        data_buff_size=data_buff_size/6;
        Pluse_OFFSET=I_OFFSET;
        for(quint32 i=0;i<data_buff_size;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[0].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[0].append(lb);

        }


        Pluse_OFFSET=II_OFFSET;
        for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[1].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[1].append(lb);

        }


        Pluse_OFFSET=III_OFFSET;
        for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[2].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[2].append(lb);

        }


        Pluse_OFFSET=AVR_OFFSET;
        for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[3].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[3].append(lb);

        }
        Pluse_OFFSET=AVL_OFFSET;
        for(quint32 i=data_buff_size*4;i<data_buff_size*5;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[4].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[4].append(lb);

        }

        Pluse_OFFSET=AVF_OFFSET;
        for(quint32 i=data_buff_size*5;i<data_buff_size*6;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[5].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[5].append(lb);

        }
        for(quint32 i=0;i<data_buff_size*2;i=i+2)
        {
            databuf.append(buffer_rhythm_by_lead[0].at(i));
            databuf.append(buffer_rhythm_by_lead[0].at(i+1));
            databuf.append(buffer_rhythm_by_lead[1].at(i));
            databuf.append(buffer_rhythm_by_lead[1].at(i+1));
            databuf.append(buffer_rhythm_by_lead[2].at(i));
            databuf.append(buffer_rhythm_by_lead[2].at(i+1));
            databuf.append(buffer_rhythm_by_lead[3].at(i));
            databuf.append(buffer_rhythm_by_lead[3].at(i+1));
            databuf.append(buffer_rhythm_by_lead[4].at(i));
            databuf.append(buffer_rhythm_by_lead[4].at(i+1));
            databuf.append(buffer_rhythm_by_lead[5].at(i));
            databuf.append(buffer_rhythm_by_lead[5].at(i+1));
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);



            temp.append(RD_FormatTraceData(databuf,0,0));
            databuf.clear();

        }
    }



    else if((rec_speed=="6.25"||rec_speed=="12.5")&&choose_mode=="RHYTHM_2"&&( TimeRhythm==30|| TimeRhythm==60|| TimeRhythm==90))
     {
         data_buff_size=buffer_rhythm[0].size();
         data_buff_size=data_buff_size/4;
         Pluse_OFFSET=I_OFFSET;
         for(quint32 i=0;i<data_buff_size;i++)
         {
             data_buff=buffer_rhythm[0][i];
             data_buff=(data_buff+Pluse_OFFSET.toInt());
             hb=data_buff >>8;
             hb=hb & 0x00FF;
             buffer_rhythm_by_lead[0].append(hb);
             lb=data_buff & 0x00FF;
             buffer_rhythm_by_lead[0].append(lb);

         }


         Pluse_OFFSET=II_OFFSET;
         for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
         {
             data_buff=buffer_rhythm[0][i];
             data_buff=(data_buff+Pluse_OFFSET.toInt());
             hb=data_buff >>8;
             hb=hb & 0x00FF;
             buffer_rhythm_by_lead[1].append(hb);
             lb=data_buff & 0x00FF;
             buffer_rhythm_by_lead[1].append(lb);

         }


         Pluse_OFFSET=III_OFFSET;
         for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
         {
             data_buff=buffer_rhythm[0][i];
             data_buff=(data_buff+Pluse_OFFSET.toInt());
             hb=data_buff >>8;
             hb=hb & 0x00FF;
             buffer_rhythm_by_lead[2].append(hb);
             lb=data_buff & 0x00FF;
             buffer_rhythm_by_lead[2].append(lb);

         }


         Pluse_OFFSET=AVR_OFFSET;
         for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
         {
             data_buff=buffer_rhythm[0][i];
             data_buff=(data_buff+Pluse_OFFSET.toInt());
             hb=data_buff >>8;
             hb=hb & 0x00FF;
             buffer_rhythm_by_lead[3].append(hb);
             lb=data_buff & 0x00FF;
             buffer_rhythm_by_lead[3].append(lb);

         }
         Pluse_OFFSET=AVL_OFFSET;
         for(quint32 i=0;i<data_buff_size;i++)
         {
             data_buff=buffer_rhythm[1][i];
             data_buff=(data_buff+Pluse_OFFSET.toInt());
             hb=data_buff >>8;
             hb=hb & 0x00FF;
             buffer_rhythm_by_lead[4].append(hb);
             lb=data_buff & 0x00FF;
             buffer_rhythm_by_lead[4].append(lb);

         }

         Pluse_OFFSET=AVF_OFFSET;
         for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
         {
             data_buff=buffer_rhythm[1][i];
             data_buff=(data_buff+Pluse_OFFSET.toInt());
             hb=data_buff >>8;
             hb=hb & 0x00FF;
             buffer_rhythm_by_lead[5].append(hb);
             lb=data_buff & 0x00FF;
             buffer_rhythm_by_lead[5].append(lb);

         }
         Pluse_OFFSET=V1_OFFSET;
         for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
         {
             data_buff=buffer_rhythm[1][i];
             data_buff=(data_buff+Pluse_OFFSET.toInt());
             hb=data_buff >>8;
             hb=hb & 0x00FF;
             buffer_rhythm_by_lead[6].append(hb);
             lb=data_buff & 0x00FF;
             buffer_rhythm_by_lead[6].append(lb);

         }

         Pluse_OFFSET=V2_OFFSET;
         for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
         {
             data_buff=buffer_rhythm[1][i];
             data_buff=(data_buff+Pluse_OFFSET.toInt());
             hb=data_buff >>8;
             hb=hb & 0x00FF;
             buffer_rhythm_by_lead[7].append(hb);
             lb=data_buff & 0x00FF;
             buffer_rhythm_by_lead[7].append(lb);

         }
         for(quint32 i=0;i<data_buff_size*2;i=i+2)
         {
             databuf.append(buffer_rhythm_by_lead[0].at(i));
             databuf.append(buffer_rhythm_by_lead[0].at(i+1));
             databuf.append(buffer_rhythm_by_lead[1].at(i));
             databuf.append(buffer_rhythm_by_lead[1].at(i+1));
             databuf.append(buffer_rhythm_by_lead[2].at(i));
             databuf.append(buffer_rhythm_by_lead[2].at(i+1));
             databuf.append(buffer_rhythm_by_lead[3].at(i));
             databuf.append(buffer_rhythm_by_lead[3].at(i+1));
             databuf.append(buffer_rhythm_by_lead[4].at(i));
             databuf.append(buffer_rhythm_by_lead[4].at(i+1));
             databuf.append(buffer_rhythm_by_lead[5].at(i));
             databuf.append(buffer_rhythm_by_lead[5].at(i+1));
             databuf.append(buffer_rhythm_by_lead[6].at(i));
             databuf.append(buffer_rhythm_by_lead[6].at(i+1));
             databuf.append(buffer_rhythm_by_lead[7].at(i));
             databuf.append(buffer_rhythm_by_lead[7].at(i+1));
             databuf.append(0xc0);
             databuf.append(64);
             databuf.append(0xc0);
             databuf.append(64);
             databuf.append(0xc0);
             databuf.append(64);
             databuf.append(0xc0);
             databuf.append(64);



             temp.append(RD_FormatTraceData(databuf,0,0));
             databuf.clear();

         }
     }

  else if(((rec_speed=="6.25"||rec_speed=="12.5")&&choose_mode=="RHYTHM_2"&&( TimeRhythm==120|| TimeRhythm==150|| TimeRhythm==180))||((rec_speed=="25.0"||rec_speed=="50.0")&&choose_mode=="RHYTHM_2"))
    {
        data_buff_size=buffer_rhythm[0].size();
        data_buff_size=data_buff_size/6;
        Pluse_OFFSET=I_OFFSET;
        for(quint32 i=0;i<data_buff_size;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[0].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[0].append(lb);

        }


        Pluse_OFFSET=II_OFFSET;
        for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[1].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[1].append(lb);

        }


        Pluse_OFFSET=III_OFFSET;
        for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[2].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[2].append(lb);

        }


        Pluse_OFFSET=AVR_OFFSET;
        for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[3].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[3].append(lb);

        }
        Pluse_OFFSET=AVL_OFFSET;
        for(quint32 i=data_buff_size*4;i<data_buff_size*5;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[4].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[4].append(lb);

        }

        Pluse_OFFSET=AVF_OFFSET;
        for(quint32 i=data_buff_size*5;i<data_buff_size*6;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[5].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[5].append(lb);

        }
        Pluse_OFFSET=V1_OFFSET;
        for(quint32 i=0;i<data_buff_size;i++)
        {
            data_buff=buffer_rhythm[1][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[6].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[6].append(lb);

        }

        Pluse_OFFSET=V2_OFFSET;
        for(quint32 i=data_buff_size*1;i<data_buff_size*2;i++)
        {
            data_buff=buffer_rhythm[1][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[7].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[7].append(lb);

        }
        Pluse_OFFSET=V3_OFFSET;
        for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
        {
            data_buff=buffer_rhythm[1][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[8].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[8].append(lb);

        }
        Pluse_OFFSET=V4_OFFSET;
        for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
        {
            data_buff=buffer_rhythm[1][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[9].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[9].append(lb);

        }
        Pluse_OFFSET=V5_OFFSET;
        for(quint32 i=data_buff_size*4;i<data_buff_size*5;i++)
        {
            data_buff=buffer_rhythm[1][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[10].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[10].append(lb);

        }
        Pluse_OFFSET=V6_OFFSET;
        for(quint32 i=data_buff_size*5;i<data_buff_size*6;i++)
        {
            data_buff=buffer_rhythm[1][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[11].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[11].append(lb);

        }
        for(quint32 i=0;i<data_buff_size*2;i=i+2)
        {
            databuf.append(buffer_rhythm_by_lead[0].at(i));
            databuf.append(buffer_rhythm_by_lead[0].at(i+1));
            databuf.append(buffer_rhythm_by_lead[1].at(i));
            databuf.append(buffer_rhythm_by_lead[1].at(i+1));
            databuf.append(buffer_rhythm_by_lead[2].at(i));
            databuf.append(buffer_rhythm_by_lead[2].at(i+1));
            databuf.append(buffer_rhythm_by_lead[3].at(i));
            databuf.append(buffer_rhythm_by_lead[3].at(i+1));
            databuf.append(buffer_rhythm_by_lead[4].at(i));
            databuf.append(buffer_rhythm_by_lead[4].at(i+1));
            databuf.append(buffer_rhythm_by_lead[5].at(i));
            databuf.append(buffer_rhythm_by_lead[5].at(i+1));
            databuf.append(buffer_rhythm_by_lead[6].at(i));
            databuf.append(buffer_rhythm_by_lead[6].at(i+1));
            databuf.append(buffer_rhythm_by_lead[7].at(i));
            databuf.append(buffer_rhythm_by_lead[7].at(i+1));
            databuf.append(buffer_rhythm_by_lead[8].at(i));
            databuf.append(buffer_rhythm_by_lead[8].at(i+1));
            databuf.append(buffer_rhythm_by_lead[9].at(i));
            databuf.append(buffer_rhythm_by_lead[9].at(i+1));
            databuf.append(buffer_rhythm_by_lead[10].at(i));
            databuf.append(buffer_rhythm_by_lead[10].at(i+1));
            databuf.append(buffer_rhythm_by_lead[11].at(i));
            databuf.append(buffer_rhythm_by_lead[11].at(i+1));



            temp.append(RD_FormatTraceData(databuf,0,0));
            databuf.clear();

        }
    }

    else if(choose_mode=="RHYTHM_3")
      {
          data_buff_size=buffer_rhythm[0].size();
          data_buff_size=data_buff_size/4;
          Pluse_OFFSET=I_OFFSET;
          for(quint32 i=0;i<data_buff_size;i++)
          {
              data_buff=buffer_rhythm[0][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[0].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[0].append(lb);

          }


          Pluse_OFFSET=II_OFFSET;
          for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
          {
              data_buff=buffer_rhythm[0][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[1].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[1].append(lb);

          }


          Pluse_OFFSET=III_OFFSET;
          for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
          {
              data_buff=buffer_rhythm[0][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[2].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[2].append(lb);

          }


          Pluse_OFFSET=AVR_OFFSET;
          for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
          {
              data_buff=buffer_rhythm[0][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[3].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[3].append(lb);

          }
          Pluse_OFFSET=AVL_OFFSET;
          for(quint32 i=0;i<data_buff_size;i++)
          {
              data_buff=buffer_rhythm[1][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[4].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[4].append(lb);

          }

          Pluse_OFFSET=AVF_OFFSET;
          for(quint32 i=data_buff_size*1;i<data_buff_size*2;i++)
          {
              data_buff=buffer_rhythm[1][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[5].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[5].append(lb);

          }
          Pluse_OFFSET=V1_OFFSET;
          for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
          {
              data_buff=buffer_rhythm[1][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[6].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[6].append(lb);

          }

          Pluse_OFFSET=V2_OFFSET;
          for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
          {
              data_buff=buffer_rhythm[1][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[7].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[7].append(lb);

          }
          Pluse_OFFSET=V3_OFFSET;
          for(quint32 i=0;i<data_buff_size;i++)
          {
              data_buff=buffer_rhythm[2][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[8].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[8].append(lb);

          }
          Pluse_OFFSET=V4_OFFSET;
          for(quint32 i=data_buff_size*1;i<data_buff_size*2;i++)
          {
              data_buff=buffer_rhythm[2][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[9].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[9].append(lb);

          }
          Pluse_OFFSET=V5_OFFSET;
          for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
          {
              data_buff=buffer_rhythm[2][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[10].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[10].append(lb);

          }
          Pluse_OFFSET=V6_OFFSET;
          for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
          {
              data_buff=buffer_rhythm[2][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[11].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[11].append(lb);

          }
          for(quint32 i=0;i<data_buff_size*2;i=i+2)
          {
              databuf.append(buffer_rhythm_by_lead[0].at(i));
              databuf.append(buffer_rhythm_by_lead[0].at(i+1));
              databuf.append(buffer_rhythm_by_lead[1].at(i));
              databuf.append(buffer_rhythm_by_lead[1].at(i+1));
              databuf.append(buffer_rhythm_by_lead[2].at(i));
              databuf.append(buffer_rhythm_by_lead[2].at(i+1));
              databuf.append(buffer_rhythm_by_lead[3].at(i));
              databuf.append(buffer_rhythm_by_lead[3].at(i+1));
              databuf.append(buffer_rhythm_by_lead[4].at(i));
              databuf.append(buffer_rhythm_by_lead[4].at(i+1));
              databuf.append(buffer_rhythm_by_lead[5].at(i));
              databuf.append(buffer_rhythm_by_lead[5].at(i+1));
              databuf.append(buffer_rhythm_by_lead[6].at(i));
              databuf.append(buffer_rhythm_by_lead[6].at(i+1));
              databuf.append(buffer_rhythm_by_lead[7].at(i));
              databuf.append(buffer_rhythm_by_lead[7].at(i+1));
              databuf.append(buffer_rhythm_by_lead[8].at(i));
              databuf.append(buffer_rhythm_by_lead[8].at(i+1));
              databuf.append(buffer_rhythm_by_lead[9].at(i));
              databuf.append(buffer_rhythm_by_lead[9].at(i+1));
              databuf.append(buffer_rhythm_by_lead[10].at(i));
              databuf.append(buffer_rhythm_by_lead[10].at(i+1));
              databuf.append(buffer_rhythm_by_lead[11].at(i));
              databuf.append(buffer_rhythm_by_lead[11].at(i+1));



              temp.append(RD_FormatTraceData(databuf,0,0));
              databuf.clear();

          }
      }
else if((rec_speed=="12.5"&&choose_mode=="RHYTHM_1"&&( TimeRhythm==120|| TimeRhythm==150|| TimeRhythm==180))||(rec_speed=="25.0"&&choose_mode=="RHYTHM_1"&&( TimeRhythm==30|| TimeRhythm==60)))
    {
        data_buff_size=buffer_rhythm[0].size();
        data_buff_size=data_buff_size/8;
        Pluse_OFFSET=I_OFFSET;
        for(quint32 i=0;i<data_buff_size;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[0].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[0].append(lb);

        }


        Pluse_OFFSET=II_OFFSET;
        for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[1].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[1].append(lb);

        }


        Pluse_OFFSET=III_OFFSET;
        for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[2].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[2].append(lb);

        }


        Pluse_OFFSET=AVR_OFFSET;
        for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[3].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[3].append(lb);

        }
        Pluse_OFFSET=AVL_OFFSET;
        for(quint32 i=data_buff_size*4;i<data_buff_size*5;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[4].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[4].append(lb);

        }

        Pluse_OFFSET=AVF_OFFSET;
        for(quint32 i=data_buff_size*5;i<data_buff_size*6;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[5].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[5].append(lb);

        }
        Pluse_OFFSET=V1_OFFSET;
        for(quint32 i=data_buff_size*6;i<data_buff_size*7;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[6].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[6].append(lb);

        }

        Pluse_OFFSET=V2_OFFSET;
        for(quint32 i=data_buff_size*7;i<data_buff_size*8;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[7].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[7].append(lb);

        }
        for(quint32 i=0;i<data_buff_size*2;i=i+2)
        {
            databuf.append(buffer_rhythm_by_lead[0].at(i));
            databuf.append(buffer_rhythm_by_lead[0].at(i+1));
            databuf.append(buffer_rhythm_by_lead[1].at(i));
            databuf.append(buffer_rhythm_by_lead[1].at(i+1));
            databuf.append(buffer_rhythm_by_lead[2].at(i));
            databuf.append(buffer_rhythm_by_lead[2].at(i+1));
            databuf.append(buffer_rhythm_by_lead[3].at(i));
            databuf.append(buffer_rhythm_by_lead[3].at(i+1));
            databuf.append(buffer_rhythm_by_lead[4].at(i));
            databuf.append(buffer_rhythm_by_lead[4].at(i+1));
            databuf.append(buffer_rhythm_by_lead[5].at(i));
            databuf.append(buffer_rhythm_by_lead[5].at(i+1));
            databuf.append(buffer_rhythm_by_lead[6].at(i));
            databuf.append(buffer_rhythm_by_lead[6].at(i+1));
            databuf.append(buffer_rhythm_by_lead[7].at(i));
            databuf.append(buffer_rhythm_by_lead[7].at(i+1));
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);



            temp.append(RD_FormatTraceData(databuf,0,0));
            databuf.clear();

        }
    }
    else if((rec_speed=="50.0"&&choose_mode=="RHYTHM_1")||(rec_speed=="25.0"&&choose_mode=="RHYTHM_1"&&( TimeRhythm==90|| TimeRhythm==120|| TimeRhythm==150|| TimeRhythm==180)))
        {
            data_buff_size=buffer_rhythm[0].size();
            data_buff_size=data_buff_size/12;
            Pluse_OFFSET=I_OFFSET;
            for(quint32 i=0;i<data_buff_size;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[0].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[0].append(lb);

            }


            Pluse_OFFSET=II_OFFSET;
            for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[1].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[1].append(lb);

            }


            Pluse_OFFSET=III_OFFSET;
            for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[2].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[2].append(lb);

            }


            Pluse_OFFSET=AVR_OFFSET;
            for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[3].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[3].append(lb);

            }
            Pluse_OFFSET=AVL_OFFSET;
            for(quint32 i=data_buff_size*4;i<data_buff_size*5;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[4].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[4].append(lb);

            }

            Pluse_OFFSET=AVF_OFFSET;
            for(quint32 i=data_buff_size*5;i<data_buff_size*6;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[5].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[5].append(lb);

            }
            Pluse_OFFSET=V1_OFFSET;
            for(quint32 i=data_buff_size*6;i<data_buff_size*7;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[6].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[6].append(lb);

            }

            Pluse_OFFSET=V2_OFFSET;
            for(quint32 i=data_buff_size*7;i<data_buff_size*8;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[7].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[7].append(lb);

            }
            Pluse_OFFSET=V3_OFFSET;
            for(quint32 i=data_buff_size*8;i<data_buff_size*9;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[8].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[8].append(lb);

            }
            Pluse_OFFSET=V4_OFFSET;
            for(quint32 i=data_buff_size*9;i<data_buff_size*10;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[9].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[9].append(lb);

            }
            Pluse_OFFSET=V5_OFFSET;
            for(quint32 i=data_buff_size*10;i<data_buff_size*11;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[10].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[10].append(lb);

            }
            Pluse_OFFSET=V6_OFFSET;
            for(quint32 i=data_buff_size*11;i<data_buff_size*12;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[11].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[11].append(lb);

            }
            for(quint32 i=0;i<data_buff_size*2;i=i+2)
            {
                databuf.append(buffer_rhythm_by_lead[0].at(i));
                databuf.append(buffer_rhythm_by_lead[0].at(i+1));
                databuf.append(buffer_rhythm_by_lead[1].at(i));
                databuf.append(buffer_rhythm_by_lead[1].at(i+1));
                databuf.append(buffer_rhythm_by_lead[2].at(i));
                databuf.append(buffer_rhythm_by_lead[2].at(i+1));
                databuf.append(buffer_rhythm_by_lead[3].at(i));
                databuf.append(buffer_rhythm_by_lead[3].at(i+1));
                databuf.append(buffer_rhythm_by_lead[4].at(i));
                databuf.append(buffer_rhythm_by_lead[4].at(i+1));
                databuf.append(buffer_rhythm_by_lead[5].at(i));
                databuf.append(buffer_rhythm_by_lead[5].at(i+1));
                databuf.append(buffer_rhythm_by_lead[6].at(i));
                databuf.append(buffer_rhythm_by_lead[6].at(i+1));
                databuf.append(buffer_rhythm_by_lead[7].at(i));
                databuf.append(buffer_rhythm_by_lead[7].at(i+1));
                databuf.append(buffer_rhythm_by_lead[8].at(i));
                databuf.append(buffer_rhythm_by_lead[8].at(i+1));
                databuf.append(buffer_rhythm_by_lead[9].at(i));
                databuf.append(buffer_rhythm_by_lead[9].at(i+1));
                databuf.append(buffer_rhythm_by_lead[10].at(i));
                databuf.append(buffer_rhythm_by_lead[10].at(i+1));
                databuf.append(buffer_rhythm_by_lead[11].at(i));
                databuf.append(buffer_rhythm_by_lead[11].at(i+1));



                temp.append(RD_FormatTraceData(databuf,0,0));
                databuf.clear();

            }
        }
//    Pluse_OFFSET=I_OFFSET;
//    for(quint32 i=0;i<data_buff_size;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[0].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[0].append(lb);

//    }


//    Pluse_OFFSET=II_OFFSET;
//    for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[1].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[1].append(lb);

//    }


//    Pluse_OFFSET=III_OFFSET;
//    for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[2].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[2].append(lb);

//    }


//    Pluse_OFFSET=AVR_OFFSET;
//    for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[3].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[3].append(lb);

//    }


//    Pluse_OFFSET=AVL_OFFSET;
//    for(quint32 i=data_buff_size*4;i<data_buff_size*5;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[4].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[4].append(lb);

//    }

//    Pluse_OFFSET=AVF_OFFSET;
//    for(quint32 i=data_buff_size*5;i<data_buff_size*6;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[5].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[5].append(lb);

//    }

//    Pluse_OFFSET=V1_OFFSET;
//    for(quint32 i=data_buff_size*6;i<data_buff_size*7;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[6].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[6].append(lb);

//    }

//    Pluse_OFFSET=V2_OFFSET;
//    for(quint32 i=data_buff_size*7;i<data_buff_size*8;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[7].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[7].append(lb);

//    }

//    Pluse_OFFSET=V3_OFFSET;
//    for(quint32 i=data_buff_size*8;i<data_buff_size*9;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[8].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[8].append(lb);

//    }

//    Pluse_OFFSET=V4_OFFSET;
//    for(quint32 i=data_buff_size*9;i<data_buff_size*10;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[9].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[9].append(lb);

//    }
//    Pluse_OFFSET=V5_OFFSET;
//    for(quint32 i=data_buff_size*10;i<data_buff_size*11;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[10].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[10].append(lb);

//    }
//    Pluse_OFFSET=V6_OFFSET;
//    for(quint32 i=data_buff_size*11;i<data_buff_size*12;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[11].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[11].append(lb);

//    }
//    for(quint32 i=0;i<data_buff_size*2;i=i+2)
//    {
//        databuf.append(buffer_rhythm_by_lead[0].at(i));
//        databuf.append(buffer_rhythm_by_lead[0].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[1].at(i));
//        databuf.append(buffer_rhythm_by_lead[1].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[2].at(i));
//        databuf.append(buffer_rhythm_by_lead[2].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[3].at(i));
//        databuf.append(buffer_rhythm_by_lead[3].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[4].at(i));
//        databuf.append(buffer_rhythm_by_lead[4].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[5].at(i));
//        databuf.append(buffer_rhythm_by_lead[5].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[6].at(i));
//        databuf.append(buffer_rhythm_by_lead[6].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[7].at(i));
//        databuf.append(buffer_rhythm_by_lead[7].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[8].at(i));
//        databuf.append(buffer_rhythm_by_lead[8].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[9].at(i));
//        databuf.append(buffer_rhythm_by_lead[9].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[10].at(i));
//        databuf.append(buffer_rhythm_by_lead[10].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[11].at(i));
//        databuf.append(buffer_rhythm_by_lead[11].at(i+1));



//        temp.append(RD_FormatTraceData(databuf,0,0));
//        databuf.clear();

//    }

    data_rec.append(temp);
    size=size+temp.size();
    temp.clear();
    //space_Qstring(10,false);
    //space_speed12();
    buffer_rhythm[0].clear();
      buffer_rhythm[1].clear();
        buffer_rhythm[2].clear();
    Timer_Data_Log_real.start();
    //send_group_Timer.start();
}

void Recorder::Timer_Data_Log_real_timeout()
{
    QByteArray buff=0;

    QString str=NULL;
Timer_Data_Log_real.setInterval(60);

    if(RythmLead[0].size()>1000 && Automode==false)
    {
        start_recording=1;
        //sendisRecTrace();

    }


    if(data_rec.size()>con  )
    {
        delay_fo_end=0;

        //#if (RECORDER_DEVICE==BOARD)

        //       file.seek(0);

        //               str.append(file.readAll());

        //               if(str=="0\n")
        //               {

        //                   for(quint16 i=0;i<400 && con<data_rec.size();i++)
        //                   {
        //                       buff.append(data_rec[con]);
        //                       con++;
        //                      // size--;

        //                   }

        //                   _PortRecorder.write(buff,buff.length()) ;

        //               }
        //#elif (RECORDER_DEVICE==PC)
       // QTextStream out1(&_FileDataIn);
        for(quint16 i=0;i<6000 && con<data_rec.size();i++)
        {
            buff.append(data_rec[con]);

           // for(quint32 i=0; i<buff.size(); i++)
           // {
             //  out1<<data_rec[con];
              // out1<<',';
          // }
            con++;
            //size--;

        }


        _PortRecorder.write(buff,buff.length());

        //#endif
        // file.seek(0);

        //  str.append(file.readAll());

        //  if(str=="0\n")
        // {



        // }


        // file.close();
    }
    else
    {
        if( delay_fo_end==10)
        {
            delay_fo_end=0;

        if(REC_State!=REC_ISEND)
        {
            // Timer_Data_Log_real.stop();
            if(Data.RecSetting.RecStatus==REC_STATUS_TEST){space_Qstring(2,false); }
           else space_Qstring(17,false);
          QByteArray Immediate=  QByteArray::fromHex(RD_END_Recording(IMMEDIATE).toLatin1());
         data_rec.append(Immediate);
            size=size+Immediate.size();
           // space_speed12();
            space_Qstring(1,false);
            REC_State=REC_ISEND;
            return;
        }
        // #if (RECORDER_DEVICE==BOARD)
        //file.close();
        // #endif
        Timer_Data_Log_real.stop();

        //if(_OutData.CountRec!=0)_OutData.CountRec=con-counter_recorder;
        con=0;
        size=0;
        buffer_rhythm[0].clear();
        buffer_rhythm[1].clear();
        buffer_rhythm[2].clear();

        //sendisend();
        //#if (RECORDER_DEVICE==BOARD)
        //  QFile file("/sys/class/gpio/pioB26/value");

        //  file.close();
        //#endif

        Timer_Draw_real.stop();

        if(mesurment_flag==1)
        {
            mesurment_flag=0;
            if(MEAS_DETAILS == Data.RecSetting.UserSettingInfo.Measurment)
            {
               send_msg_end_measur.start(15000);
            }
            else
            {
             send_msg_end_measur.start(8000);
            }
        }

    }

    else
    {
    delay_fo_end++;
    }
    }
}

void Recorder::Timer_Draw_real_timeout()
{

    Group_LEAD_draw++;
    space=0;
    for(quint8 i=0;i<ECG_LEAD_NUM_SIZE;i++)
    {

        index_sync[i]=SYNC_OFFSET;
    }
    //space_Qstring(6,false);
    //  if(Data.RecSetting.PrintModinfo.RecState==REC_STATE_SYNC && Automode==true)  log_start=true;
    if(Group_LEAD_draw==2)
    {


        if(choose_mode=="AUTO 3+1")
        {
            Annotation(3,2,1);

        }
        else if(choose_mode=="AUTO 3+2")
        {
            Annotation(3,2,2);

        }
        else if(choose_mode=="AUTO 3+3")
        {
            Annotation(3,2,3);

        }
        else if(choose_mode=="AUTO 3" )
        {
            Annotation(3,2,0);

        }
        else if(choose_mode=="AUTO 6")
        {
            //log_start=false;
            Annotation(6,2,0);

          //  log_start=true;

        }
        else if(choose_mode=="AUTO 6+3"||choose_mode=="AUTO 6+2"||choose_mode=="AUTO 6+1")
        {
          //  log_start=false;
            if(choose_mode=="AUTO 6+3")Annotation(6,2,3);
            if(choose_mode=="AUTO 6+2")Annotation(6,2,2);
            if(choose_mode=="AUTO 6+1")Annotation(6,2,1);
            //log_start=true;

        }
        else if(choose_mode=="AUTO 12")
        {
            //           log_start=false;
            //           Annotation(6,2,0);

            //           log_start=true;
             //space_Qstring(45,false);
            Timer_Draw_real.stop();
            log_start=false;

        }

        else if(choose_mode=="AUTO 1+1")
        {
            Annotation(1,2,1);

        }

        Timer_Draw_real.start();

    }
    else if(Group_LEAD_draw==3)
    {
        if(choose_mode=="AUTO 3+1")
        {
            Annotation(3,3,1);

        }
        else if(choose_mode=="AUTO 3+2")
        {
            Annotation(3,3,2);

        }
        else if(choose_mode=="AUTO 3+3")
        {
            Annotation(3,3,3);

        }
        else if(choose_mode=="AUTO 3")
        {
            Annotation(3,3,0);


        }
        else if(choose_mode=="AUTO 6" ||choose_mode=="AUTO 6+3" ||choose_mode=="AUTO 6+2"||choose_mode=="AUTO 6+1" )
        {
            // data_rec.append(space_Qbyte(10));
            // sendisend();
             //space_Qstring(45,false);
            Timer_Draw_real.stop();
            log_start=false;
        }
        else if(choose_mode=="AUTO 1+1")
        {
            Annotation(1,3,1);
            Timer_Draw_real.start();

        }

    }
    else if(Group_LEAD_draw==4)
    {
        if(choose_mode=="AUTO 3+1")
        {
            Annotation(3,4,1);

        }
        else if(choose_mode=="AUTO 3+2")
        {
            Annotation(3,4,2);

        }
        else if(choose_mode=="AUTO 3+3")
        {
            Annotation(3,4,3);

        }
        else if(choose_mode=="AUTO 3")
        {
            Annotation(3,4,0);

        }
        else if(choose_mode=="AUTO 1+1")
        {
            Annotation(1,4,1);

        }
        Timer_Draw_real.start();
    }
    else if(Group_LEAD_draw==5)
    {
        if(choose_mode!="AUTO 1+1")
        {
             //space_Qstring(45,false);
            Timer_Draw_real.stop();
            log_start=false;
            // data_rec.append(space_Qbyte(10));
            //sendisend();
        }
        else
        {
            Annotation(1,5,1);
            Timer_Draw_real.start();

        }
    }
    else if(Group_LEAD_draw==6)
    {
        Annotation(1,6,1);
        Timer_Draw_real.start();
    }
    else if(Group_LEAD_draw==7)
    {
        Annotation(1,7,1);
        Timer_Draw_real.start();
    }
    else if(Group_LEAD_draw==8)
    {
        Annotation(1,8,1);
        Timer_Draw_real.start();
    }
    else if(Group_LEAD_draw==9)
    {
        Annotation(1,9,1);
        Timer_Draw_real.start();
    }
    else if(Group_LEAD_draw==10)
    {
        Annotation(1,10,1);
        Timer_Draw_real.start();
    }
    else if(Group_LEAD_draw==11)
    {
        Annotation(1,11,1);
        Timer_Draw_real.start();
    }
    else if(Group_LEAD_draw==12)
    {
        Annotation(1,12,1);
        Timer_Draw_real.start();
    }
    else if(Group_LEAD_draw==13)
    {
        Timer_Draw_real.stop();
        log_start=false;
        //  data_rec.append(space_Qbyte(10));
        //sendisend();
    }
    //Timer_checklead.setInterval((rec_time_draw*1000+(space_length)*2.7)/2);
    //Timer_checklead.start();
}


void Recorder::ReadyReadStatus()
{

    bool rec_error=false;
    //REC_HARDWARE_CHECK=false;
    //
    //if(rec_msg.size() >=20|| rec_msg[0]!='S') rec_msg.clear();

//    for(quint16 i=0;i<100;i++)
//    {
   // if(_PortRecorder.size()<4)return;
        rec_msg.append(_PortRecorder.readAll());
//    }

    if(rec_msg.isEmpty()==false)
    {
        // _OutData.HardwareError=false;
        if (rec_msg.count(QRegExp("SPR0ST1")))
        {
            _OutData.PaperOut=false;
            rec_msg.clear();


        }
        else if (rec_msg.count(QRegExp("SPR1ST2")))
        {
            _OutData.PaperOut=true;
            rec_error=true;
            rec_msg.clear();
            sendisend();

        }

        if (rec_msg.count(QRegExp("SDR0ST1")))
        {
            _OutData.OpenDoor=false;
            rec_msg.clear();
            Door_Error_status=true;
        }
        else if (rec_msg.count(QRegExp("SDR1ST2")))
        {
            _OutData.OpenDoor=true;
            rec_error=true;
            rec_msg.clear();
            sendisend();
    if(Door_Error_status==true)
    {

    Door_Error_status=false;
#if defined(Q_PROCESSOR_ARM)

QProcess1.execute("/bin/sh -c \"raspi-gpio set 25 dh\"");

QProcess1.execute("/bin/sh -c \"raspi-gpio set 25 dl\"");
#else
QString tem=NULL;
          QByteArray tem1=NULL;
         tem.append(RD_Reset(post));
           tem1.append(QByteArray::fromHex(tem.toLatin1()));
          _PortRecorder.write(tem1,tem1.length()) ;
#endif
}
        }

        if (rec_msg.count(QRegExp("STE0ST1")))
        {
            _OutData.HighTemp=false;
            rec_msg.clear();
        }
        else if (rec_msg.count(QRegExp("STE1ST2")))
        {
            _OutData.HighTemp=true;
            rec_error=true;
            rec_msg.clear();
            //sendisend();

        }

        if (rec_msg.count(QRegExp("SVH0ST1")))
        {
            _OutData.HighVoltage=false;
            rec_msg.clear();
        }
        else if (rec_msg.count(QRegExp("SVH1ST2")))
        {
            _OutData.HighVoltage=true;
            rec_error=true;
            rec_msg.clear();
            //sendisend();

        }

        if (rec_msg.count(QRegExp("SVL0ST1")))
        {
            _OutData.LowVoltage=false;
            rec_msg.clear();
        }
        else if (rec_msg.count(QRegExp("SVL1ST2")))
        {
            _OutData.LowVoltage=true;
            rec_error=true;
            rec_msg.clear();
            //sendisend();

        }
        if (rec_msg.count(QRegExp("STD")))
        {
            rec_msg.clear();
            if(stop_key_rec==0 &&measurment_status && Automode &&(choose_mode!="RHYTHM_1"&&choose_mode!="RHYTHM_2"&&choose_mode!="RHYTHM_3"))
            {
               // buff.clear();
                measurment_delay.start(200);

                //space_Qstring(45,false);
            }
            else if(measurment_delay.isActive()==0)
            {
                //sendisend();

#if defined(Q_PROCESSOR_ARM)

QProcess1.execute("/bin/sh -c \"raspi-gpio set 25 dh\"");

QProcess1.execute("/bin/sh -c \"raspi-gpio set 25 dl\"");
#else
QString tem=NULL;
          QByteArray tem1=NULL;
         tem.append(RD_Reset(post));
           tem1.append(QByteArray::fromHex(tem.toLatin1()));
          _PortRecorder.write(tem1,tem1.length()) ;
#endif
            }
        }
//        if (rec_msg.count(QRegExp("STDE")))
//        {
//            if(measurment_status && Automode)
//            {
//               // buff.clear();
//                //measurment_delay.start(100);
//                //space_Qstring(45,false);
//            }
//        }
        //        if (rec_msg.count(QRegExp("SRE1ST1")))
        //        {
        //            _OutData.RecorderReady=false;
        //        }
        //        else if (rec_msg.count(QRegExp("SRE0ST2")))
        //        {
        //            _OutData.RecorderReady=true;
        //        }


        if((REC_State==RECORDING ||REC_State==REC_ISSTART) &&  rec_error==true)
        {
            //    Timer_Data_Log_real.stop();
            // writetoFile(data_rec);
            Timer_Draw_real.stop();
            Timer_Data_Log_real.stop();
            log_start=false;
            con=0;
            size=0;
            stop_key_rec=1;
            data_rec.clear();
            // space_Qstring(45,false);
            _delay.stop();


            //send_group_Timer.stop();
            //ZF
            // tem.append();
            _PortRecorder.clear(QSerialPort::AllDirections );
            _PortRecorder.clear(QSerialPort::AllDirections );

            //    data_rec.append(QByteArray::fromHex(RD_StopRecording(IMMEDIATE).toLatin1()));
            //     size=size+data_rec.size();
            REC_State=REC_ISEND;
#if defined(Q_PROCESSOR_ARM)

            QProcess1.execute("/bin/sh -c \"raspi-gpio set 25 dh\"");

            QProcess1.execute("/bin/sh -c \"raspi-gpio set 25 dl\"");
            _PortRecorder.clear(QSerialPort::AllDirections );
#else
            QString tem=NULL;
            QByteArray tem1=NULL;
            tem.append(RD_Reset(post));
            tem1.append(QByteArray::fromHex(tem.toLatin1()));
            _PortRecorder.write(tem1,tem1.length()) ;
#endif
          _delay_line_feed.start(2000);


            send_group_Timer.stop();
send_group_change.stop();


            if(choose_mode=="AUTO 3"||choose_mode=="AUTO 3+1"||choose_mode=="AUTO 3+2"||choose_mode=="AUTO 3+3"||choose_mode=="MANUAL 3"||choose_mode=="MANUAL 3+1")
            {



                SendGroup(3,1);

            }
            else if(choose_mode=="AUTO 6+3"||choose_mode=="AUTO 6+2"||choose_mode=="AUTO 6+1"||choose_mode=="AUTO 6"||choose_mode=="MANUAL 6")
            {


                SendGroup(6,1);



            }
            else if(choose_mode=="AUTO 1+1"||choose_mode=="MANUAL 1+1")
            {

                SendGroup(1,1);
            }
            else if(choose_mode=="AUTO 12"||choose_mode=="MANUAL 12")
            {

                SendGroup(12,1);
            }
            sendisend();
        }

        if ((rec_msg.count(QRegExp("FRD"))||rec_msg.count(QRegExp("FPT"))) && rec_version.isEmpty())
        {
            QString Rec_ver=NULL;
            for(quint8 i=2;i<rec_msg.size() && rec_msg[i]!='\n';i++)
            {
                Rec_ver[i-2]= rec_msg[i];
            }
            rec_version.clear();
            rec_version.append(Rec_ver);
            _OutData.RecSoftVersion.clear();
            _OutData.RecSoftVersion=Rec_ver;
             emit sendData(_OutData);
            _OutData.HardwareError=false;
        }
        sendData();
         rec_msg.clear();
    }
    else if(rec_version.isEmpty())
    {
        //_OutData.HardwareError=true;
        sendData();
    }
}
void Recorder::manual()
{
        if(first!=1 && (choose_mode=="MANUAL 6"||choose_mode=="MANUAL 3"))
        {
            Timer_Data_Log_real.stop();

            con=0;
            size=0;
            data_rec.clear();
           // space_Qstring(45,false);
            _delay.stop();


            send_group_Timer.stop();
            //ZF
           // tem.append();
_PortRecorder.clear(QSerialPort::AllDirections );
          //  data_rec.append(QByteArray::fromHex(RD_StopRecording(IMMEDIATE).toLatin1()));
           // size=size+data_rec.size();
            // space=0;
//_delay_manual.start(500);

        }
else
        {


    if(first!=1  )//&& get_setting==1
       {
            //last_data1=RythmLead[RythmLead_index++];

          // last_data2= RythmLead[RythmLead_index++];
            Timer_Data_Log_real.stop();
            ////log_start=false;
            if(size_with_header!=0)
            {
   // size_with_header=size_with_header;
            size=size-size_with_header;
           con= con-size_with_header;

            }
//           else
//            {
//                if(choose_mode=="MANUAL 3+1")
//                {
//                size=size-153;
//               con= con-153;
//                }
//                else if(choose_mode=="MANUAL 3+2")
//                {
//                    size=size-153;
//                   con= con-153;
//                }
//                else if(choose_mode=="MANUAL 3+3")
//                {
//                    size=size-155;
//                   con= con-155;
//                }
//                else if(choose_mode=="MANUAL 6+1")
//                {
//                    size=size-299;
//                   con= con-299;
//                }
//                else if(choose_mode=="MANUAL 6+2")
//                {
//                    size=size-301;
//                   con= con-301;
//                }
//                else if(choose_mode=="MANUAL 6+3")
//                {
//                    size=size-301;
//                   con= con-301;
//                }

//                else if(choose_mode=="MANUAL 1+1")
//                {
//                    size=size-78;
//                   con= con-78;
//                }
//            }

           con =con - _PortRecorder.bytesToWrite();
             _PortRecorder.clear(QSerialPort::AllDirections );
            con_start=size;
            con_start=con_start-con;
            con_start=con_start/26;
            con_start=con_start*2;
            if(con_start%2!=0)con_start--;

    RythmLead_index=RythmLead_index-con_start;
    if(size_with_header!=0){RythmLead_index=RythmLead_index;size_with_header=0;}

    //if(RythmLead_index%2!=0)RythmLead_index--;
//size= _PortRecorder.readBufferSize() ;
            data_rec.clear();
           con=0;
          size=0;


        //   size=_PortRecorder.bytesToWrite();
 // size=  _PortRecorder.readBufferSize() ;

                //   data_rec.append(QByteArray::fromHex(RD_StopRecording(IMMEDIATE).toLatin1()));
                    //  size=size+data_rec.size();

       }

}

    //    if(REC_State==RECORDING)
    //    {
    //        log_start=false;
    //        Timer_Data_Log_real.stop();
    //        data_rec.clear();
    //        size=0;

    //    }
    space=0;
    //    for(quint8 i=0;i<ECG_LEAD_NUM_SIZE;i++)
    //    {

    //        index_sync[i]=0;
    //    }
    switch(Data.RecSetting.CurGroupLead)
    {
    case AUTO_12_GROUP:   Group_LEAD_draw=1;Annotation(12,0,0);break;
    case AUTO_6_GROUP_1:   Group_LEAD_draw=1;if(choose_mode=="MANUAL 6")Annotation(6,1,0);else if(choose_mode=="MANUAL 6+1")Annotation(6,1,1);else if(choose_mode=="MANUAL 6+2")Annotation(6,1,2);else if(choose_mode=="MANUAL 6+3")Annotation(6,1,3);break;
    case AUTO_6_GROUP_2:   Group_LEAD_draw=2;if(choose_mode=="MANUAL 6")Annotation(6,2,0);else if(choose_mode=="MANUAL 6+1")Annotation(6,2,1);else if(choose_mode=="MANUAL 6+2")Annotation(6,2,2);else if(choose_mode=="MANUAL 6+3")Annotation(6,2,3);break;
    case AUTO_3_GROUP_1:   Group_LEAD_draw=1;if(choose_mode=="MANUAL 3")Annotation(3,1,0);else if(choose_mode=="MANUAL 3+1")Annotation(3,1,1);else if(choose_mode=="MANUAL 3+2")Annotation(3,1,2);else if(choose_mode=="MANUAL 3+3")Annotation(3,1,3);break;
    case AUTO_3_GROUP_2:   Group_LEAD_draw=2;if(choose_mode=="MANUAL 3")Annotation(3,2,0);else if(choose_mode=="MANUAL 3+1")Annotation(3,2,1);else if(choose_mode=="MANUAL 3+2")Annotation(3,2,2);else if(choose_mode=="MANUAL 3+3")Annotation(3,2,3);break;
    case AUTO_3_GROUP_3:   Group_LEAD_draw=3;if(choose_mode=="MANUAL 3")Annotation(3,3,0);else if(choose_mode=="MANUAL 3+1")Annotation(3,3,1);else if(choose_mode=="MANUAL 3+2")Annotation(3,3,2);else if(choose_mode=="MANUAL 3+3")Annotation(3,3,3);break;
    case AUTO_3_GROUP_4:   Group_LEAD_draw=4;if(choose_mode=="MANUAL 3")Annotation(3,4,0);else if(choose_mode=="MANUAL 3+1")Annotation(3,4,1);else if(choose_mode=="MANUAL 3+2")Annotation(3,4,2);else if(choose_mode=="MANUAL 3+3")Annotation(3,4,3);break;
    case AUTO_1_GROUP_1:   Group_LEAD_draw=1;Annotation(1,1,1);break;
    case AUTO_1_GROUP_2:   Group_LEAD_draw=2;Annotation(1,2,1);break;
    case AUTO_1_GROUP_3:   Group_LEAD_draw=3;Annotation(1,3,1);break;
    case AUTO_1_GROUP_4:   Group_LEAD_draw=4;Annotation(1,4,1);break;
    case AUTO_1_GROUP_5:   Group_LEAD_draw=5;Annotation(1,5,1);break;
    case AUTO_1_GROUP_6:   Group_LEAD_draw=6;Annotation(1,6,1);break;
    case AUTO_1_GROUP_7:   Group_LEAD_draw=7;Annotation(1,7,1);break;
    case AUTO_1_GROUP_8:   Group_LEAD_draw=8;Annotation(1,8,1);break;
    case AUTO_1_GROUP_9:   Group_LEAD_draw=9;Annotation(1,9,1);break;
    case AUTO_1_GROUP_10:  Group_LEAD_draw=10;Annotation(1,10,1);break;
    case AUTO_1_GROUP_11:  Group_LEAD_draw=11;Annotation(1,11,1);break;
    case AUTO_1_GROUP_12:  Group_LEAD_draw=12;Annotation(1,12,1);break;
    default:               Group_LEAD_draw=1;Annotation(6,1,0);break;
    };
    //        if(REC_State==RECORDING)
    //        {
    //            Timer_Data_Log_real.start();
    //            log_start=true;

    //        }
    if(first!=1 )//&& get_setting==1
      {
       //    log_start=true;
           Timer_Data_Log_real.setInterval(200);
     Timer_Data_Log_real.start();
       }
    if (REC_State==REC_ISSTART)
    {
        REC_State=RECORDING;
        log_start=true;
        if(Data.RecSetting.UserSettingInfo.Header==STATUS_ON)Timer_Data_Log_real.start();
        // send_group_Timer.start(rec_time_draw*1000+3000);
    }


}
void Recorder::RHYTHM_Review()
{
    //    //rhythm(Data);
    //    qint8 lb=0;
    //    qint8 hb=0;
    //    qint16 data_buff=0;
    //    quint32 segment=Data.ReviewLeadsBuff[ECG_LEAD_NUM_SIZE-1].size()/6;
    //    QVector<ECG_DATA_TYPE> Buff[6];
    //    for(quint8 number_lead=0;number_lead<6;number_lead++)
    //    {
    //        if(number_lead==0) Pluse_OFFSET=I_OFFSET_6;
    //        else if(number_lead==1) Pluse_OFFSET=II_OFFSET_6;
    //        else if(number_lead==2) Pluse_OFFSET=III_OFFSET_6;
    //        else if(number_lead==3) Pluse_OFFSET=AVR_OFFSET_6;
    //        else if(number_lead==4) Pluse_OFFSET=AVL_OFFSET_6;
    //        else if(number_lead==5) Pluse_OFFSET=AVF_OFFSET_6;

    //        for(quint32 i=0;i<segment;i++)
    //        {
    //            // Buff[number_lead].at(i)=Data.ReviewLeadsBuff[ECG_LEAD_NUM_SIZE-1].at((number_lead*segment)+i);




    //            data_buff=Data.ReviewLeadsBuff[ECG_LEAD_NUM_SIZE-1].at((number_lead*segment)+i);
    //            data_buff=(data_buff+Pluse_OFFSET.toInt());
    //            hb=data_buff >>8;
    //            hb=hb & 0x00FF;
    //            buffer_rhythm_by_lead[number_lead].append(hb);
    //            lb=data_buff & 0x00FF;
    //            buffer_rhythm_by_lead[number_lead].append(lb);


    //        }
    //    }
    //    // buffer_rhythm_by_lead[state_lead].append(buffer_rhythm[x]);







    //    QByteArray temp=0;
    //    QByteArray databuf=0;
    //    quint32 buffer_size=65535;
    //    for (quint8 i= 0; i< 6; i++)
    //    {
    //        if(buffer_rhythm_by_lead[i].size()<buffer_size)
    //        {
    //            buffer_size=buffer_rhythm_by_lead[i].size();
    //        }
    //    }
    //    //qDebug()<<buffer_size;

    //    for(quint32 i=0;i<buffer_size;i=i+2)
    //    {


    //        databuf.append(buffer_rhythm_by_lead[0].at(i));
    //        databuf.append(buffer_rhythm_by_lead[0].at(i+1));
    //        databuf.append(buffer_rhythm_by_lead[1].at(i));
    //        databuf.append(buffer_rhythm_by_lead[1].at(i+1));
    //        databuf.append(buffer_rhythm_by_lead[2].at(i));
    //        databuf.append(buffer_rhythm_by_lead[2].at(i+1));
    //        databuf.append(buffer_rhythm_by_lead[3].at(i));
    //        databuf.append(buffer_rhythm_by_lead[3].at(i+1));
    //        databuf.append(buffer_rhythm_by_lead[4].at(i));
    //        databuf.append(buffer_rhythm_by_lead[4].at(i+1));
    //        databuf.append(buffer_rhythm_by_lead[5].at(i));
    //        databuf.append(buffer_rhythm_by_lead[5].at(i+1));

    //        temp.append(RD_FormatTraceData(databuf,0,0));
    //        databuf.clear();


    //    }
    //    data_rec.append(temp);
    //    size=size+temp.size();
    //    temp.clear();
    //    space_Qstring(15,false);
    //    Timer_Data_Log_real.start();
    //    //send_group_Timer.start();
    QByteArray temp=0;
    QByteArray databuf=0;
    qint8 lb=0;
    qint8 hb=0;
    qint16 data_buff=0;
    qint32 data_buff_size=0;
    QVector<qint16> buffer[ECG_LEAD_NUM_SIZE];
    bool pos_neg=false;
    float tempFloat=0;

    for(char i=0;i<ECG_LEAD_NUM_SIZE;i++)
    {
        buffer[i].clear();
        for(quint32  x=0;x<Data.ReviewLeadsBuff[i].size();x++)
        {
            tempFloat=Data.ReviewLeadsBuff[i].at(x);
            if(tempFloat==0XFFFF)
            {
                if(pos_neg==false)
                {
                    buffer[i].append(valid_data[i]+20);
                    pos_neg=true;
                }
                else
                {
                    buffer[i].append(valid_data[i]-20);
                    pos_neg=false;
                }
            }
            else
            {
                buffer[i].append((int)tempFloat);
                valid_data[i]=(int)tempFloat;
            }
        }
    }
    log_start=false;
    buffer_rhythm[0].clear();
    buffer_rhythm[1].clear();
    buffer_rhythm[2].clear();
    if(choose_mode=="RHYTHM_3")
    {
    for(quint32 i=0;i<buffer[ECG_LEAD_NUM_SIZE-3].size();i++)
    {
       buffer_rhythm[0].append(buffer[ ECG_LEAD_NUM_SIZE-3].at(i));
         buffer_rhythm[1].append(buffer[ ECG_LEAD_NUM_SIZE-2].at(i));
          buffer_rhythm[2].append(buffer[ ECG_LEAD_NUM_SIZE-1].at(i));
    }
    }
            if(choose_mode=="RHYTHM_2")
            {
            for(quint32 i=0;i<buffer[ECG_LEAD_NUM_SIZE-3].size();i++)
            {
               buffer_rhythm[0].append(buffer[ ECG_LEAD_NUM_SIZE-3].at(i));
                 buffer_rhythm[1].append(buffer[ ECG_LEAD_NUM_SIZE-2].at(i));

            }
            }
               if(choose_mode=="RHYTHM_1")
               {
               for(quint32 i=0;i<buffer[ECG_LEAD_NUM_SIZE-3].size();i++)
               {
                  buffer_rhythm[0].append(buffer[ ECG_LEAD_NUM_SIZE-3].at(i));

               }
               }
    if(rec_speed=="6.25"&&choose_mode=="RHYTHM_1"&&( TimeRhythm==30|| TimeRhythm==60|| TimeRhythm==90))
    {
        data_buff_size=buffer_rhythm[0].size();
        data_buff_size=data_buff_size/4;
        Pluse_OFFSET=I_OFFSET;
        for(quint32 i=0;i<data_buff_size;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[0].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[0].append(lb);

        }


        Pluse_OFFSET=II_OFFSET;
        for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[1].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[1].append(lb);

        }


        Pluse_OFFSET=III_OFFSET;
        for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[2].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[2].append(lb);

        }


        Pluse_OFFSET=AVR_OFFSET;
        for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[3].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[3].append(lb);

        }
        for(quint32 i=0;i<data_buff_size*2;i=i+2)
        {
            databuf.append(buffer_rhythm_by_lead[0].at(i));
            databuf.append(buffer_rhythm_by_lead[0].at(i+1));
            databuf.append(buffer_rhythm_by_lead[1].at(i));
            databuf.append(buffer_rhythm_by_lead[1].at(i+1));
            databuf.append(buffer_rhythm_by_lead[2].at(i));
            databuf.append(buffer_rhythm_by_lead[2].at(i+1));
            databuf.append(buffer_rhythm_by_lead[3].at(i));
            databuf.append(buffer_rhythm_by_lead[3].at(i+1));
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);



            temp.append(RD_FormatTraceData(databuf,0,0));
            databuf.clear();

        }
    }
   else if((rec_speed=="6.25"&&choose_mode=="RHYTHM_1"&&( TimeRhythm==120|| TimeRhythm==150|| TimeRhythm==180))||(rec_speed=="12.5"&&choose_mode=="RHYTHM_1"&&( TimeRhythm==30|| TimeRhythm==60|| TimeRhythm==90)))
    {
        data_buff_size=buffer_rhythm[0].size();
        data_buff_size=data_buff_size/6;
        Pluse_OFFSET=I_OFFSET;
        for(quint32 i=0;i<data_buff_size;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[0].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[0].append(lb);

        }


        Pluse_OFFSET=II_OFFSET;
        for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[1].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[1].append(lb);

        }


        Pluse_OFFSET=III_OFFSET;
        for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[2].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[2].append(lb);

        }


        Pluse_OFFSET=AVR_OFFSET;
        for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[3].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[3].append(lb);

        }
        Pluse_OFFSET=AVL_OFFSET;
        for(quint32 i=data_buff_size*4;i<data_buff_size*5;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[4].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[4].append(lb);

        }

        Pluse_OFFSET=AVF_OFFSET;
        for(quint32 i=data_buff_size*5;i<data_buff_size*6;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[5].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[5].append(lb);

        }
        for(quint32 i=0;i<data_buff_size*2;i=i+2)
        {
            databuf.append(buffer_rhythm_by_lead[0].at(i));
            databuf.append(buffer_rhythm_by_lead[0].at(i+1));
            databuf.append(buffer_rhythm_by_lead[1].at(i));
            databuf.append(buffer_rhythm_by_lead[1].at(i+1));
            databuf.append(buffer_rhythm_by_lead[2].at(i));
            databuf.append(buffer_rhythm_by_lead[2].at(i+1));
            databuf.append(buffer_rhythm_by_lead[3].at(i));
            databuf.append(buffer_rhythm_by_lead[3].at(i+1));
            databuf.append(buffer_rhythm_by_lead[4].at(i));
            databuf.append(buffer_rhythm_by_lead[4].at(i+1));
            databuf.append(buffer_rhythm_by_lead[5].at(i));
            databuf.append(buffer_rhythm_by_lead[5].at(i+1));
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);



            temp.append(RD_FormatTraceData(databuf,0,0));
            databuf.clear();

        }
    }



    else if((rec_speed=="6.25"||rec_speed=="12.5")&&choose_mode=="RHYTHM_2"&&( TimeRhythm==30|| TimeRhythm==60|| TimeRhythm==90))
     {
         data_buff_size=buffer_rhythm[0].size();
         data_buff_size=data_buff_size/4;
         Pluse_OFFSET=I_OFFSET;
         for(quint32 i=0;i<data_buff_size;i++)
         {
             data_buff=buffer_rhythm[0][i];
             data_buff=(data_buff+Pluse_OFFSET.toInt());
             hb=data_buff >>8;
             hb=hb & 0x00FF;
             buffer_rhythm_by_lead[0].append(hb);
             lb=data_buff & 0x00FF;
             buffer_rhythm_by_lead[0].append(lb);

         }


         Pluse_OFFSET=II_OFFSET;
         for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
         {
             data_buff=buffer_rhythm[0][i];
             data_buff=(data_buff+Pluse_OFFSET.toInt());
             hb=data_buff >>8;
             hb=hb & 0x00FF;
             buffer_rhythm_by_lead[1].append(hb);
             lb=data_buff & 0x00FF;
             buffer_rhythm_by_lead[1].append(lb);

         }


         Pluse_OFFSET=III_OFFSET;
         for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
         {
             data_buff=buffer_rhythm[0][i];
             data_buff=(data_buff+Pluse_OFFSET.toInt());
             hb=data_buff >>8;
             hb=hb & 0x00FF;
             buffer_rhythm_by_lead[2].append(hb);
             lb=data_buff & 0x00FF;
             buffer_rhythm_by_lead[2].append(lb);

         }


         Pluse_OFFSET=AVR_OFFSET;
         for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
         {
             data_buff=buffer_rhythm[0][i];
             data_buff=(data_buff+Pluse_OFFSET.toInt());
             hb=data_buff >>8;
             hb=hb & 0x00FF;
             buffer_rhythm_by_lead[3].append(hb);
             lb=data_buff & 0x00FF;
             buffer_rhythm_by_lead[3].append(lb);

         }
         Pluse_OFFSET=AVL_OFFSET;
         for(quint32 i=0;i<data_buff_size;i++)
         {
             data_buff=buffer_rhythm[1][i];
             data_buff=(data_buff+Pluse_OFFSET.toInt());
             hb=data_buff >>8;
             hb=hb & 0x00FF;
             buffer_rhythm_by_lead[4].append(hb);
             lb=data_buff & 0x00FF;
             buffer_rhythm_by_lead[4].append(lb);

         }

         Pluse_OFFSET=AVF_OFFSET;
         for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
         {
             data_buff=buffer_rhythm[1][i];
             data_buff=(data_buff+Pluse_OFFSET.toInt());
             hb=data_buff >>8;
             hb=hb & 0x00FF;
             buffer_rhythm_by_lead[5].append(hb);
             lb=data_buff & 0x00FF;
             buffer_rhythm_by_lead[5].append(lb);

         }
         Pluse_OFFSET=V1_OFFSET;
         for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
         {
             data_buff=buffer_rhythm[1][i];
             data_buff=(data_buff+Pluse_OFFSET.toInt());
             hb=data_buff >>8;
             hb=hb & 0x00FF;
             buffer_rhythm_by_lead[6].append(hb);
             lb=data_buff & 0x00FF;
             buffer_rhythm_by_lead[6].append(lb);

         }

         Pluse_OFFSET=V2_OFFSET;
         for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
         {
             data_buff=buffer_rhythm[1][i];
             data_buff=(data_buff+Pluse_OFFSET.toInt());
             hb=data_buff >>8;
             hb=hb & 0x00FF;
             buffer_rhythm_by_lead[7].append(hb);
             lb=data_buff & 0x00FF;
             buffer_rhythm_by_lead[7].append(lb);

         }
         for(quint32 i=0;i<data_buff_size*2;i=i+2)
         {
             databuf.append(buffer_rhythm_by_lead[0].at(i));
             databuf.append(buffer_rhythm_by_lead[0].at(i+1));
             databuf.append(buffer_rhythm_by_lead[1].at(i));
             databuf.append(buffer_rhythm_by_lead[1].at(i+1));
             databuf.append(buffer_rhythm_by_lead[2].at(i));
             databuf.append(buffer_rhythm_by_lead[2].at(i+1));
             databuf.append(buffer_rhythm_by_lead[3].at(i));
             databuf.append(buffer_rhythm_by_lead[3].at(i+1));
             databuf.append(buffer_rhythm_by_lead[4].at(i));
             databuf.append(buffer_rhythm_by_lead[4].at(i+1));
             databuf.append(buffer_rhythm_by_lead[5].at(i));
             databuf.append(buffer_rhythm_by_lead[5].at(i+1));
             databuf.append(buffer_rhythm_by_lead[6].at(i));
             databuf.append(buffer_rhythm_by_lead[6].at(i+1));
             databuf.append(buffer_rhythm_by_lead[7].at(i));
             databuf.append(buffer_rhythm_by_lead[7].at(i+1));
             databuf.append(0xc0);
             databuf.append(64);
             databuf.append(0xc0);
             databuf.append(64);
             databuf.append(0xc0);
             databuf.append(64);
             databuf.append(0xc0);
             databuf.append(64);



             temp.append(RD_FormatTraceData(databuf,0,0));
             databuf.clear();

         }
     }

  else if(((rec_speed=="6.25"||rec_speed=="12.5")&&choose_mode=="RHYTHM_2"&&( TimeRhythm==120|| TimeRhythm==150|| TimeRhythm==180))||((rec_speed=="25.0"||rec_speed=="50.0")&&choose_mode=="RHYTHM_2"))
    {
        data_buff_size=buffer_rhythm[0].size();
        data_buff_size=data_buff_size/6;
        Pluse_OFFSET=I_OFFSET;
        for(quint32 i=0;i<data_buff_size;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[0].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[0].append(lb);

        }


        Pluse_OFFSET=II_OFFSET;
        for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[1].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[1].append(lb);

        }


        Pluse_OFFSET=III_OFFSET;
        for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[2].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[2].append(lb);

        }


        Pluse_OFFSET=AVR_OFFSET;
        for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[3].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[3].append(lb);

        }
        Pluse_OFFSET=AVL_OFFSET;
        for(quint32 i=data_buff_size*4;i<data_buff_size*5;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[4].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[4].append(lb);

        }

        Pluse_OFFSET=AVF_OFFSET;
        for(quint32 i=data_buff_size*5;i<data_buff_size*6;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[5].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[5].append(lb);

        }
        Pluse_OFFSET=V1_OFFSET;
        for(quint32 i=0;i<data_buff_size;i++)
        {
            data_buff=buffer_rhythm[1][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[6].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[6].append(lb);

        }

        Pluse_OFFSET=V2_OFFSET;
        for(quint32 i=data_buff_size*1;i<data_buff_size*2;i++)
        {
            data_buff=buffer_rhythm[1][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[7].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[7].append(lb);

        }
        Pluse_OFFSET=V3_OFFSET;
        for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
        {
            data_buff=buffer_rhythm[1][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[8].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[8].append(lb);

        }
        Pluse_OFFSET=V4_OFFSET;
        for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
        {
            data_buff=buffer_rhythm[1][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[9].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[9].append(lb);

        }
        Pluse_OFFSET=V5_OFFSET;
        for(quint32 i=data_buff_size*4;i<data_buff_size*5;i++)
        {
            data_buff=buffer_rhythm[1][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[10].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[10].append(lb);

        }
        Pluse_OFFSET=V6_OFFSET;
        for(quint32 i=data_buff_size*5;i<data_buff_size*6;i++)
        {
            data_buff=buffer_rhythm[1][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[11].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[11].append(lb);

        }
        for(quint32 i=0;i<data_buff_size*2;i=i+2)
        {
            databuf.append(buffer_rhythm_by_lead[0].at(i));
            databuf.append(buffer_rhythm_by_lead[0].at(i+1));
            databuf.append(buffer_rhythm_by_lead[1].at(i));
            databuf.append(buffer_rhythm_by_lead[1].at(i+1));
            databuf.append(buffer_rhythm_by_lead[2].at(i));
            databuf.append(buffer_rhythm_by_lead[2].at(i+1));
            databuf.append(buffer_rhythm_by_lead[3].at(i));
            databuf.append(buffer_rhythm_by_lead[3].at(i+1));
            databuf.append(buffer_rhythm_by_lead[4].at(i));
            databuf.append(buffer_rhythm_by_lead[4].at(i+1));
            databuf.append(buffer_rhythm_by_lead[5].at(i));
            databuf.append(buffer_rhythm_by_lead[5].at(i+1));
            databuf.append(buffer_rhythm_by_lead[6].at(i));
            databuf.append(buffer_rhythm_by_lead[6].at(i+1));
            databuf.append(buffer_rhythm_by_lead[7].at(i));
            databuf.append(buffer_rhythm_by_lead[7].at(i+1));
            databuf.append(buffer_rhythm_by_lead[8].at(i));
            databuf.append(buffer_rhythm_by_lead[8].at(i+1));
            databuf.append(buffer_rhythm_by_lead[9].at(i));
            databuf.append(buffer_rhythm_by_lead[9].at(i+1));
            databuf.append(buffer_rhythm_by_lead[10].at(i));
            databuf.append(buffer_rhythm_by_lead[10].at(i+1));
            databuf.append(buffer_rhythm_by_lead[11].at(i));
            databuf.append(buffer_rhythm_by_lead[11].at(i+1));



            temp.append(RD_FormatTraceData(databuf,0,0));
            databuf.clear();

        }
    }

    else if(choose_mode=="RHYTHM_3")
      {
          data_buff_size=buffer_rhythm[0].size();
          data_buff_size=data_buff_size/4;
          Pluse_OFFSET=I_OFFSET;
          for(quint32 i=0;i<data_buff_size;i++)
          {
              data_buff=buffer_rhythm[0][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[0].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[0].append(lb);

          }


          Pluse_OFFSET=II_OFFSET;
          for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
          {
              data_buff=buffer_rhythm[0][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[1].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[1].append(lb);

          }


          Pluse_OFFSET=III_OFFSET;
          for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
          {
              data_buff=buffer_rhythm[0][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[2].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[2].append(lb);

          }


          Pluse_OFFSET=AVR_OFFSET;
          for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
          {
              data_buff=buffer_rhythm[0][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[3].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[3].append(lb);

          }
          Pluse_OFFSET=AVL_OFFSET;
          for(quint32 i=0;i<data_buff_size;i++)
          {
              data_buff=buffer_rhythm[1][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[4].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[4].append(lb);

          }

          Pluse_OFFSET=AVF_OFFSET;
          for(quint32 i=data_buff_size*1;i<data_buff_size*2;i++)
          {
              data_buff=buffer_rhythm[1][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[5].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[5].append(lb);

          }
          Pluse_OFFSET=V1_OFFSET;
          for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
          {
              data_buff=buffer_rhythm[1][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[6].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[6].append(lb);

          }

          Pluse_OFFSET=V2_OFFSET;
          for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
          {
              data_buff=buffer_rhythm[1][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[7].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[7].append(lb);

          }
          Pluse_OFFSET=V3_OFFSET;
          for(quint32 i=0;i<data_buff_size;i++)
          {
              data_buff=buffer_rhythm[2][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[8].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[8].append(lb);

          }
          Pluse_OFFSET=V4_OFFSET;
          for(quint32 i=data_buff_size*1;i<data_buff_size*2;i++)
          {
              data_buff=buffer_rhythm[2][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[9].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[9].append(lb);

          }
          Pluse_OFFSET=V5_OFFSET;
          for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
          {
              data_buff=buffer_rhythm[2][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[10].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[10].append(lb);

          }
          Pluse_OFFSET=V6_OFFSET;
          for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
          {
              data_buff=buffer_rhythm[2][i];
              data_buff=(data_buff+Pluse_OFFSET.toInt());
              hb=data_buff >>8;
              hb=hb & 0x00FF;
              buffer_rhythm_by_lead[11].append(hb);
              lb=data_buff & 0x00FF;
              buffer_rhythm_by_lead[11].append(lb);

          }
          for(quint32 i=0;i<data_buff_size*2;i=i+2)
          {
              databuf.append(buffer_rhythm_by_lead[0].at(i));
              databuf.append(buffer_rhythm_by_lead[0].at(i+1));
              databuf.append(buffer_rhythm_by_lead[1].at(i));
              databuf.append(buffer_rhythm_by_lead[1].at(i+1));
              databuf.append(buffer_rhythm_by_lead[2].at(i));
              databuf.append(buffer_rhythm_by_lead[2].at(i+1));
              databuf.append(buffer_rhythm_by_lead[3].at(i));
              databuf.append(buffer_rhythm_by_lead[3].at(i+1));
              databuf.append(buffer_rhythm_by_lead[4].at(i));
              databuf.append(buffer_rhythm_by_lead[4].at(i+1));
              databuf.append(buffer_rhythm_by_lead[5].at(i));
              databuf.append(buffer_rhythm_by_lead[5].at(i+1));
              databuf.append(buffer_rhythm_by_lead[6].at(i));
              databuf.append(buffer_rhythm_by_lead[6].at(i+1));
              databuf.append(buffer_rhythm_by_lead[7].at(i));
              databuf.append(buffer_rhythm_by_lead[7].at(i+1));
              databuf.append(buffer_rhythm_by_lead[8].at(i));
              databuf.append(buffer_rhythm_by_lead[8].at(i+1));
              databuf.append(buffer_rhythm_by_lead[9].at(i));
              databuf.append(buffer_rhythm_by_lead[9].at(i+1));
              databuf.append(buffer_rhythm_by_lead[10].at(i));
              databuf.append(buffer_rhythm_by_lead[10].at(i+1));
              databuf.append(buffer_rhythm_by_lead[11].at(i));
              databuf.append(buffer_rhythm_by_lead[11].at(i+1));



              temp.append(RD_FormatTraceData(databuf,0,0));
              databuf.clear();

          }
      }
else if((rec_speed=="12.5"&&choose_mode=="RHYTHM_1"&&( TimeRhythm==120|| TimeRhythm==150|| TimeRhythm==180))||(rec_speed=="25.0"&&choose_mode=="RHYTHM_1"&&( TimeRhythm==30|| TimeRhythm==60)))
    {
        data_buff_size=buffer_rhythm[0].size();
        data_buff_size=data_buff_size/8;
        Pluse_OFFSET=I_OFFSET;
        for(quint32 i=0;i<data_buff_size;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[0].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[0].append(lb);

        }


        Pluse_OFFSET=II_OFFSET;
        for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[1].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[1].append(lb);

        }


        Pluse_OFFSET=III_OFFSET;
        for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[2].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[2].append(lb);

        }


        Pluse_OFFSET=AVR_OFFSET;
        for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[3].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[3].append(lb);

        }
        Pluse_OFFSET=AVL_OFFSET;
        for(quint32 i=data_buff_size*4;i<data_buff_size*5;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[4].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[4].append(lb);

        }

        Pluse_OFFSET=AVF_OFFSET;
        for(quint32 i=data_buff_size*5;i<data_buff_size*6;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[5].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[5].append(lb);

        }
        Pluse_OFFSET=V1_OFFSET;
        for(quint32 i=data_buff_size*6;i<data_buff_size*7;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[6].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[6].append(lb);

        }

        Pluse_OFFSET=V2_OFFSET;
        for(quint32 i=data_buff_size*7;i<data_buff_size*8;i++)
        {
            data_buff=buffer_rhythm[0][i];
            data_buff=(data_buff+Pluse_OFFSET.toInt());
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            buffer_rhythm_by_lead[7].append(hb);
            lb=data_buff & 0x00FF;
            buffer_rhythm_by_lead[7].append(lb);

        }
        for(quint32 i=0;i<data_buff_size*2;i=i+2)
        {
            databuf.append(buffer_rhythm_by_lead[0].at(i));
            databuf.append(buffer_rhythm_by_lead[0].at(i+1));
            databuf.append(buffer_rhythm_by_lead[1].at(i));
            databuf.append(buffer_rhythm_by_lead[1].at(i+1));
            databuf.append(buffer_rhythm_by_lead[2].at(i));
            databuf.append(buffer_rhythm_by_lead[2].at(i+1));
            databuf.append(buffer_rhythm_by_lead[3].at(i));
            databuf.append(buffer_rhythm_by_lead[3].at(i+1));
            databuf.append(buffer_rhythm_by_lead[4].at(i));
            databuf.append(buffer_rhythm_by_lead[4].at(i+1));
            databuf.append(buffer_rhythm_by_lead[5].at(i));
            databuf.append(buffer_rhythm_by_lead[5].at(i+1));
            databuf.append(buffer_rhythm_by_lead[6].at(i));
            databuf.append(buffer_rhythm_by_lead[6].at(i+1));
            databuf.append(buffer_rhythm_by_lead[7].at(i));
            databuf.append(buffer_rhythm_by_lead[7].at(i+1));
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);
            databuf.append(0xc0);
            databuf.append(64);



            temp.append(RD_FormatTraceData(databuf,0,0));
            databuf.clear();

        }
    }
    else if((rec_speed=="50.0"&&choose_mode=="RHYTHM_1")||(rec_speed=="25.0"&&choose_mode=="RHYTHM_1"&&( TimeRhythm==90|| TimeRhythm==120|| TimeRhythm==150|| TimeRhythm==180)))
        {
            data_buff_size=buffer_rhythm[0].size();
            data_buff_size=data_buff_size/12;
            Pluse_OFFSET=I_OFFSET;
            for(quint32 i=0;i<data_buff_size;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[0].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[0].append(lb);

            }


            Pluse_OFFSET=II_OFFSET;
            for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[1].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[1].append(lb);

            }


            Pluse_OFFSET=III_OFFSET;
            for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[2].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[2].append(lb);

            }


            Pluse_OFFSET=AVR_OFFSET;
            for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[3].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[3].append(lb);

            }
            Pluse_OFFSET=AVL_OFFSET;
            for(quint32 i=data_buff_size*4;i<data_buff_size*5;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[4].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[4].append(lb);

            }

            Pluse_OFFSET=AVF_OFFSET;
            for(quint32 i=data_buff_size*5;i<data_buff_size*6;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[5].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[5].append(lb);

            }
            Pluse_OFFSET=V1_OFFSET;
            for(quint32 i=data_buff_size*6;i<data_buff_size*7;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[6].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[6].append(lb);

            }

            Pluse_OFFSET=V2_OFFSET;
            for(quint32 i=data_buff_size*7;i<data_buff_size*8;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[7].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[7].append(lb);

            }
            Pluse_OFFSET=V3_OFFSET;
            for(quint32 i=data_buff_size*8;i<data_buff_size*9;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[8].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[8].append(lb);

            }
            Pluse_OFFSET=V4_OFFSET;
            for(quint32 i=data_buff_size*9;i<data_buff_size*10;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[9].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[9].append(lb);

            }
            Pluse_OFFSET=V5_OFFSET;
            for(quint32 i=data_buff_size*10;i<data_buff_size*11;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[10].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[10].append(lb);

            }
            Pluse_OFFSET=V6_OFFSET;
            for(quint32 i=data_buff_size*11;i<data_buff_size*12;i++)
            {
                data_buff=buffer_rhythm[0][i];
                data_buff=(data_buff+Pluse_OFFSET.toInt());
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                buffer_rhythm_by_lead[11].append(hb);
                lb=data_buff & 0x00FF;
                buffer_rhythm_by_lead[11].append(lb);

            }
            for(quint32 i=0;i<data_buff_size*2;i=i+2)
            {
                databuf.append(buffer_rhythm_by_lead[0].at(i));
                databuf.append(buffer_rhythm_by_lead[0].at(i+1));
                databuf.append(buffer_rhythm_by_lead[1].at(i));
                databuf.append(buffer_rhythm_by_lead[1].at(i+1));
                databuf.append(buffer_rhythm_by_lead[2].at(i));
                databuf.append(buffer_rhythm_by_lead[2].at(i+1));
                databuf.append(buffer_rhythm_by_lead[3].at(i));
                databuf.append(buffer_rhythm_by_lead[3].at(i+1));
                databuf.append(buffer_rhythm_by_lead[4].at(i));
                databuf.append(buffer_rhythm_by_lead[4].at(i+1));
                databuf.append(buffer_rhythm_by_lead[5].at(i));
                databuf.append(buffer_rhythm_by_lead[5].at(i+1));
                databuf.append(buffer_rhythm_by_lead[6].at(i));
                databuf.append(buffer_rhythm_by_lead[6].at(i+1));
                databuf.append(buffer_rhythm_by_lead[7].at(i));
                databuf.append(buffer_rhythm_by_lead[7].at(i+1));
                databuf.append(buffer_rhythm_by_lead[8].at(i));
                databuf.append(buffer_rhythm_by_lead[8].at(i+1));
                databuf.append(buffer_rhythm_by_lead[9].at(i));
                databuf.append(buffer_rhythm_by_lead[9].at(i+1));
                databuf.append(buffer_rhythm_by_lead[10].at(i));
                databuf.append(buffer_rhythm_by_lead[10].at(i+1));
                databuf.append(buffer_rhythm_by_lead[11].at(i));
                databuf.append(buffer_rhythm_by_lead[11].at(i+1));



                temp.append(RD_FormatTraceData(databuf,0,0));
                databuf.clear();

            }
        }
//    Pluse_OFFSET=I_OFFSET;
//    for(quint32 i=0;i<data_buff_size;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[0].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[0].append(lb);

//    }


//    Pluse_OFFSET=II_OFFSET;
//    for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[1].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[1].append(lb);

//    }


//    Pluse_OFFSET=III_OFFSET;
//    for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[2].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[2].append(lb);

//    }


//    Pluse_OFFSET=AVR_OFFSET;
//    for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[3].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[3].append(lb);

//    }


//    Pluse_OFFSET=AVL_OFFSET;
//    for(quint32 i=data_buff_size*4;i<data_buff_size*5;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[4].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[4].append(lb);

//    }

//    Pluse_OFFSET=AVF_OFFSET;
//    for(quint32 i=data_buff_size*5;i<data_buff_size*6;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[5].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[5].append(lb);

//    }

//    Pluse_OFFSET=V1_OFFSET;
//    for(quint32 i=data_buff_size*6;i<data_buff_size*7;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[6].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[6].append(lb);

//    }

//    Pluse_OFFSET=V2_OFFSET;
//    for(quint32 i=data_buff_size*7;i<data_buff_size*8;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[7].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[7].append(lb);

//    }

//    Pluse_OFFSET=V3_OFFSET;
//    for(quint32 i=data_buff_size*8;i<data_buff_size*9;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[8].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[8].append(lb);

//    }

//    Pluse_OFFSET=V4_OFFSET;
//    for(quint32 i=data_buff_size*9;i<data_buff_size*10;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[9].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[9].append(lb);

//    }
//    Pluse_OFFSET=V5_OFFSET;
//    for(quint32 i=data_buff_size*10;i<data_buff_size*11;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[10].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[10].append(lb);

//    }
//    Pluse_OFFSET=V6_OFFSET;
//    for(quint32 i=data_buff_size*11;i<data_buff_size*12;i++)
//    {
//        data_buff=buffer_rhythm[i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[11].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[11].append(lb);

//    }
//    for(quint32 i=0;i<data_buff_size*2;i=i+2)
//    {
//        databuf.append(buffer_rhythm_by_lead[0].at(i));
//        databuf.append(buffer_rhythm_by_lead[0].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[1].at(i));
//        databuf.append(buffer_rhythm_by_lead[1].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[2].at(i));
//        databuf.append(buffer_rhythm_by_lead[2].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[3].at(i));
//        databuf.append(buffer_rhythm_by_lead[3].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[4].at(i));
//        databuf.append(buffer_rhythm_by_lead[4].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[5].at(i));
//        databuf.append(buffer_rhythm_by_lead[5].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[6].at(i));
//        databuf.append(buffer_rhythm_by_lead[6].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[7].at(i));
//        databuf.append(buffer_rhythm_by_lead[7].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[8].at(i));
//        databuf.append(buffer_rhythm_by_lead[8].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[9].at(i));
//        databuf.append(buffer_rhythm_by_lead[9].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[10].at(i));
//        databuf.append(buffer_rhythm_by_lead[10].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[11].at(i));
//        databuf.append(buffer_rhythm_by_lead[11].at(i+1));



//        temp.append(RD_FormatTraceData(databuf,0,0));
//        databuf.clear();

//    }

    data_rec.append(temp);
    size=size+temp.size();
    temp.clear();
    //space_Qstring(10,false);
    //space_speed12();
    buffer_rhythm[0].clear();
      buffer_rhythm[1].clear();
        buffer_rhythm[2].clear();
    Timer_Data_Log_real.start();
//    data_buff_size= buffer_rhythm[1].size();
//    data_buff_size=data_buff_size/6;


//    Pluse_OFFSET=I_OFFSET_6;
//    for(quint32 i=0;i<data_buff_size;i++)
//    {
//        data_buff= buffer_rhythm[1][i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[0].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[0].append(lb);

//    }


//    Pluse_OFFSET=II_OFFSET_6;
//    for(quint32 i=data_buff_size;i<data_buff_size*2;i++)
//    {
//        data_buff= buffer_rhythm[1][i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[1].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[1].append(lb);

//    }


//    Pluse_OFFSET=III_OFFSET_6;
//    for(quint32 i=data_buff_size*2;i<data_buff_size*3;i++)
//    {
//        data_buff= buffer_rhythm[1][i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[2].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[2].append(lb);

//    }


//    Pluse_OFFSET=AVR_OFFSET_6;
//    for(quint32 i=data_buff_size*3;i<data_buff_size*4;i++)
//    {
//        data_buff= buffer_rhythm[1][i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[3].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[3].append(lb);

//    }


//    Pluse_OFFSET=AVL_OFFSET_6;
//    for(quint32 i=data_buff_size*4;i<data_buff_size*5;i++)
//    {
//        data_buff= buffer_rhythm[1][i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[4].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[4].append(lb);

//    }

//    Pluse_OFFSET=AVF_OFFSET_6;
//    for(quint32 i=data_buff_size*5;i<data_buff_size*6;i++)
//    {
//        data_buff= buffer_rhythm[1][i];
//        data_buff=(data_buff+Pluse_OFFSET.toInt());
//        hb=data_buff >>8;
//        hb=hb & 0x00FF;
//        buffer_rhythm_by_lead[5].append(hb);
//        lb=data_buff & 0x00FF;
//        buffer_rhythm_by_lead[5].append(lb);

//    }







//    for(quint32 i=0;i<data_buff_size*2;i=i+2)
//    {
//        databuf.append(buffer_rhythm_by_lead[0].at(i));
//        databuf.append(buffer_rhythm_by_lead[0].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[1].at(i));
//        databuf.append(buffer_rhythm_by_lead[1].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[2].at(i));
//        databuf.append(buffer_rhythm_by_lead[2].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[3].at(i));
//        databuf.append(buffer_rhythm_by_lead[3].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[4].at(i));
//        databuf.append(buffer_rhythm_by_lead[4].at(i+1));
//        databuf.append(buffer_rhythm_by_lead[5].at(i));
//        databuf.append(buffer_rhythm_by_lead[5].at(i+1));

//        temp.append(RD_FormatTraceData(databuf,0,0));
//        databuf.clear();

//    }

//    data_rec.append(temp);
//    size=size+temp.size();
//    temp.clear();
//    //space_Qstring(10,false);
//    //space_speed12();
//     buffer_rhythm[1].clear();
//    Timer_Data_Log_real.start();
}


void Recorder::Review()
{


    QVector<qint16> buffer[ECG_LEAD_NUM_SIZE];
    QByteArray data_unic=0;
    QByteArray temp=0;
    QByteArray databuf=0;
    float tempFloat=0;
    qint8 lb=0;
    qint8 hb=0;
    qint16 data_buff=0;
    qint16 RythmLead_buff=0;
    bool pos_neg=false;

//    for(quint8 i=0;i<ECG_LEAD_NUM_SIZE;i++)
//    {

//        for(quint32 w=0;w<Data.ReviewLeadsBuff[i].size();w++)
//        {
//            if(Data.ReviewLeadsBuff[i].at(w)!=0XFFFF)
//            {
//                if(NegativePace[i]==true)
//                {
//                    Data.ReviewLeadsBuff[i][w] = (Data.ReviewLeadsBuff[i].at(w))+(2*Data.MinMaxSignal.MaxSignal[i]);
//                }
//                else
//                {
//                    Data.ReviewLeadsBuff[i][w] = (Data.ReviewLeadsBuff[i].at(w))-(Data.MinMaxSignal.MinSignal[i]);
//                }
//            }

//        }

//    }
    for(char i=0;i<ECG_LEAD_NUM_SIZE;i++)
    {
        buffer[i].clear();
        for(int x=0;x<Data.ReviewLeadsBuff[i].size();x++)
        {
            tempFloat=Data.ReviewLeadsBuff[i].at(x);
            if(tempFloat==0XFFFF)
            {
                if(pos_neg==false)
                {
                    buffer[i].append(valid_data[i]+20);
                    pos_neg=true;
                }
                else
                {
                    buffer[i].append(valid_data[i]-20);
                    pos_neg=false;
                }
            }
            else
            {
                buffer[i].append((int)tempFloat);
                valid_data[i]=(int)tempFloat;
            }
            //buffer[i].append((int)tempFloat);
        }
    }

    for(int x=0;x<buffer[0].size();x++)
    {

        for(char i=0;i<2;i++)
        {
            data_buff=buffer[i].at(x);
            if(i==0)
            {
                data_buff=(data_buff+I_OFFSET.toInt());//+dc_offset;
            }
            else
            {
                data_buff=(data_buff+II_OFFSET.toInt());

            }
            //data_buff=data_buff>>1;
            data_buff=data_buff & 0x3fff;
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            data_unic.append(hb);
            lb=data_buff & 0x00FF;
            data_unic.append(lb);


        }
        for(char i=8;i<12;i++)
        {
            data_buff=buffer[i].at(x);
            //data_buff=data_buff+dc_offset;
            //data_buff=data_buff>>1;
            if(i==8)
            {
                data_buff=(data_buff+III_OFFSET.toInt());//+dc_offset;
            }
            else if(i==9)
            {
                data_buff=(data_buff+AVR_OFFSET.toInt());//+dc_offset;
            }
            else if(i==10)
            {
                data_buff=(data_buff+AVL_OFFSET.toInt());//+dc_offset;
            }
            else if(i==11)
            {
                data_buff=(data_buff+AVF_OFFSET.toInt());//+dc_offset;
            }
            data_buff=data_buff & 0x3fff;
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            data_unic.append(hb);
            lb=data_buff & 0x00FF;
            data_unic.append(lb);

        }
        for(char i=2;i<8;i++)
        {
            data_buff=buffer[i].at(x);
            // data_buff=data_buff+dc_offset;
            //data_buff=data_buff>>1;
            if(i==2)
            {
                data_buff=(data_buff+V1_OFFSET.toInt());//-dc_offset;
            }
            else if(i==3)
            {
                data_buff=(data_buff+V2_OFFSET.toInt());//-dc_offset;
            }
            else if(i==4)
            {
                data_buff=(data_buff+V3_OFFSET.toInt());//-dc_offset;
            }
            else if(i==5)
            {
                data_buff=(data_buff+V4_OFFSET.toInt());//+dc_offset;
            }
            else if(i==6)
            {
                data_buff=(data_buff+V5_OFFSET.toInt());//+dc_offset;
            }
            else if(i==7)
            {
                data_buff=(data_buff+V6_OFFSET.toInt());//+dc_offset;
            }
            data_buff=data_buff & 0x3fff;
            hb=data_buff >>8;
            hb=hb & 0x00FF;
            data_unic.append(hb);
            lb=data_buff & 0x00FF;
            data_unic.append(lb);

        }

//        RythmLead_buff=buffer[ReferenceLead[0]].at(x);
//        RythmLead_buff=(RythmLead_buff+Pluse_OFFSET.toInt());
//        RythmLead_buff=RythmLead_buff & 0x3FFF;
//        hb=RythmLead_buff >>8;
//        hb=hb & 0x00FF;
//        RythmLead[0].append(hb);
//        lb=RythmLead_buff & 0x00FF;
//        RythmLead[0].append(lb);
//        RythmLead_buff=buffer[ReferenceLead[1]].at(x);
//        RythmLead_buff=(RythmLead_buff+Pluse1_OFFSET.toInt());
//        RythmLead_buff=RythmLead_buff & 0x3FFF;
//        hb=RythmLead_buff >>8;
//        hb=hb & 0x00FF;
//        RythmLead[1].append(hb);
//        lb=RythmLead_buff & 0x00FF;
//        RythmLead[1].append(lb);
//        RythmLead_buff=buffer[ReferenceLead[2]].at(x);
//        RythmLead_buff=(RythmLead_buff+Pluse2_OFFSET.toInt());
//        RythmLead_buff=RythmLead_buff & 0x3FFF;
//        hb=RythmLead_buff >>8;
//        hb=hb & 0x00FF;
//        RythmLead[2].append(hb);
//        lb=RythmLead_buff & 0x00FF;
//        RythmLead[2].append(lb);
//        databuf.clear();

    }
    space=0;

    if(choose_mode=="AUTO 3" ||choose_mode=="AUTO 3+1"||choose_mode=="AUTO 3+2" ||choose_mode=="AUTO 3+3")
    {
        for(int i=0;i<data_unic.size();i=i+24)
        {
            for(char x=0;x<24;x++)
            {

                databuf.append(data_unic[i+x]);


            }

            //temp.append(RD_FormatTraceData(databuf,0,0));
            for(space;space<space_length;space)

            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6,0));
              //  if(choose_mode=="AUTO 3" || choose_mode=="MANUAL 3+1"||choose_mode=="MANUAL 3") temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3,0));
               // else if(choose_mode=="AUTO 3+1" )temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4,0));
                space++;
            }

            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();
        }
        space=0;
    }
    else if(choose_mode=="AUTO 6" ||choose_mode=="AUTO 6+3"||choose_mode=="AUTO 6+2"||choose_mode=="AUTO 6+1")
    {

        for(int i=0;i<data_unic.size();i=i+24)
        {
            for(char x=0;x<24;x++)
            {

                databuf.append(data_unic[x+i]);

                // i++;
            }

            // temp.append(RD_FormatTraceData(databuf,0,0));
            if( space<space_length)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6,0));
                space++;
            }
            else
            {
                temp.append(RD_FormatTraceData(databuf,0,0));

            }
            databuf.clear();
        }
        space=0;
    }
    else if(choose_mode=="AUTO 1+1" )
    {
        for(int i=0;i<data_unic.size();i=i+24)
        {
            for(char x=0;x<24;x++)
            {

                databuf.append(data_unic[i+x]);


            }

            // temp.append(RD_FormatTraceData(databuf,0,0));
            for(space;space<space_length;space)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2,0));
                space++;
            }

            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();
        }
        space=0;
    }
    else if(choose_mode=="AUTO 12" )
    {
        for(int i=0;i<data_unic.size();i=i+24)
        {
            for(char x=0;x<24;x++)
            {

                databuf.append(data_unic[i+x]);


            }

            // temp.append(RD_FormatTraceData(databuf,0,0));
            for(space;space<space_length;space)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6|BLKBIT_TRC7|BLKBIT_TRC8|BLKBIT_TRC9|BLKBIT_TRC10|BLKBIT_TRC11|BLKBIT_TRC12,0));
                space++;
            }

            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();
        }
        space=0;
    }
    data_rec.append(temp);
    size=size+temp.size();
    temp.clear();


    if(choose_mode=="AUTO 3" ||choose_mode=="AUTO 3+1" ||choose_mode=="AUTO 3+2"||choose_mode=="AUTO 3+3")
    {

space=0;


        Annotation(3,2,0);


        for(int i=0;i<data_unic.size();i=i+24)
        {
            data_unic[i]=data_unic[i+6];
            data_unic[i+1]=data_unic[i+7];
            data_unic[i+2]=data_unic[i+8];
            data_unic[i+3]=data_unic[i+9];
            data_unic[i+4]=data_unic[i+10];
            data_unic[i+5]=data_unic[i+11];

        }
        for(int i=0;i<data_unic.size();i=i+24)
        {
            for(char x=0;x<24;x++)
            {

                databuf.append(data_unic[i+x]);



            }

            //temp.append(RD_FormatTraceData(databuf,0,0));

            for(space;space<space_length;space)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3,0));
//                if(choose_mode=="AUTO 3" || choose_mode=="MANUAL 3+1"||choose_mode=="MANUAL 3") temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3,0));
//                else if(choose_mode=="AUTO 3+1")temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4,0));
//                else if(choose_mode=="AUTO 3+2"||choose_mode=="AUTO 3+3")temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6,0));
                space++;
            }

            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();
        }
        space=0;
    }
    else if(choose_mode=="AUTO 6" ||choose_mode=="AUTO 6+3"||choose_mode=="AUTO 6+2"||choose_mode=="AUTO 6+1")
    {
         space=0;
        Annotation(6,2,0);
        for(int i=0;i<data_unic.size();i=i+24)
        {
            data_unic[i]=data_unic[i+12];
            data_unic[i+1]=data_unic[i+13];
            data_unic[i+2]=data_unic[i+14];
            data_unic[i+3]=data_unic[i+15];
            data_unic[i+4]=data_unic[i+16];
            data_unic[i+5]=data_unic[i+17];
            data_unic[i+6]=data_unic[i+18];
            data_unic[i+7]=data_unic[i+19];
            data_unic[i+8]=data_unic[i+20];
            data_unic[i+9]=data_unic[i+21];
            data_unic[i+10]=data_unic[i+22];
            data_unic[i+11]=data_unic[i+23];

        }
        for(int i=0;i<data_unic.size();i=i+24)
        {
            for(char x=0;x<24;x++)
            {

                databuf.append(data_unic[x+i]);

                // i++;
            }

            //  temp.append(RD_FormatTraceData(databuf,0,0));

            for(space;space<space_length;space)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6,0));
                space++;
            }

            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();
        }
        space=0;
    }
    else if(choose_mode=="AUTO 1+1")
    {
        Annotation(1,2,1);
        space=0;
        for(int i=0;i<data_unic.size();i=i+24)
        {
            data_unic[i]=data_unic[i+2];
            data_unic[i+1]=data_unic[i+3];


        }
        for(int i=0;i<data_unic.size();i=i+12)
        {
            for(char x=0;x<12;x++)
            {

                databuf.append(data_unic[i++]);



            }

            //temp.append(RD_FormatTraceData(databuf,0,0));

            for(space;space<space_length;space)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1,0));
                space++;
            }

            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();
        }
        space=0;
    }
    data_rec.append(temp);
    size=size+temp.size();
    temp.clear();

    if(choose_mode=="AUTO 3" ||choose_mode=="AUTO 3+1"||choose_mode=="AUTO 3+2"||choose_mode=="AUTO 3+3")
    {

        Annotation(3,3,0);
space=0;

        for(int i=0;i<data_unic.size(); i=i+24)
        {
            data_unic[i]=data_unic[i+12];
            data_unic[i+1]=data_unic[i+13];
            data_unic[i+2]=data_unic[i+14];
            data_unic[i+3]=data_unic[i+15];
            data_unic[i+4]=data_unic[i+16];
            data_unic[i+5]=data_unic[i+17];

        }
        for(int i=0;i<data_unic.size();i=i+24)
        {
            for(char x=0;x<24;x++)
            {

                databuf.append(data_unic[i+x]);

            }

            //temp.append(RD_FormatTraceData(databuf,0,0));

            for(space;space<space_length;space)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3,0));
//                if(choose_mode=="AUTO 3" || choose_mode=="MANUAL 3+1"||choose_mode=="MANUAL 3") temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3,0));
//                else if(choose_mode=="AUTO 3+1")temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4,0));
//                else if(choose_mode=="AUTO 3+2"||choose_mode=="AUTO 3+3")temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6,0));
                space++;
            }

            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();
        }
        space=0;
    }
    else if(choose_mode=="AUTO 1+1")
    {
        space=0;
        Annotation(1,3,1);
        for(int i=0;i<data_unic.size();i=i+24)
        {
            data_unic[i]=data_unic[i+4];
            data_unic[i+1]=data_unic[i+5];


        }
        for(int i=0;i<data_unic.size();i=i+12)
        {
            for(char x=0;x<24;x++)
            {

                databuf.append(data_unic[i++]);



            }

            // temp.append(RD_FormatTraceData(databuf,0,0));

            for(space;space<space_length;space)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1,0));
                space++;
            }

            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();
        }
        space=0;
    }
    data_rec.append(temp);
    size=size+temp.size();
    temp.clear();

    if(choose_mode=="AUTO 3" ||choose_mode=="AUTO 3+1"||choose_mode=="AUTO 3+2"||choose_mode=="AUTO 3+3")
    {

        Annotation(3,4,0);
space=0;

        for(int i=0;i<data_unic.size();i=i+24)
        {
            data_unic[i]=data_unic[i+18];
            data_unic[i+1]=data_unic[i+19];
            data_unic[i+2]=data_unic[i+20];
            data_unic[i+3]=data_unic[i+21];
            data_unic[i+4]=data_unic[i+22];
            data_unic[i+5]=data_unic[i+23];

        }
        for(int i=0;i<data_unic.size();i=i+24)
        {
            for(char x=0;x<24;x++)
            {

                databuf.append(data_unic[i+x]);

            }

            //temp.append(RD_FormatTraceData(databuf,0,0));

            for(space;space<space_length;space)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3,0));
//                if(choose_mode=="AUTO 3" || choose_mode=="MANUAL 3+1"||choose_mode=="MANUAL 3") temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3,0));
//                else if(choose_mode=="AUTO 3+1")temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4,0));
//                else if(choose_mode=="AUTO 3+2"||choose_mode=="AUTO 3+3")temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6,0));
                space++;
            }

            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();
        }
        space=0;
    }
    else if(choose_mode=="AUTO 1+1")
    {
              space=0;
        Annotation(1,4,1);
        for(int i=0;i<data_unic.size();i=i+24)
        {
            data_unic[i]=data_unic[i+6];
            data_unic[i+1]=data_unic[i+7];


        }
        for(int i=0;i<data_unic.size();i=i+24)
        {
            for(char x=0;x<24;x++)
            {

                databuf.append(data_unic[i+x]);

            }

            //temp.append(RD_FormatTraceData(databuf,0,0));

            for(space;space<space_length;space)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1,0));
                space++;
            }

            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();
        }
        space=0;
    }
    data_rec.append(temp);
    size=size+temp.size();
    temp.clear();


    if(choose_mode=="AUTO 1+1")
    {
         space=0;
        Annotation(1,5,1);
        for(int i=0;i<data_unic.size();i=i+24)
        {


            data_unic[i]=data_unic[i+8];
            data_unic[i+1]=data_unic[i+9];
        }
        for(int i=0;i<data_unic.size();i=i+12)
        {
            for(char x=0;x<12;x++)
            {

                databuf.append(data_unic[i++]);

            }

            //temp.append(RD_FormatTraceData(databuf,0,0));

            for(space;space<space_length;space)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1,0));
                space++;
            }


            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();

        }
        space=0;
        data_rec.append(temp);
        size=size+temp.size();
        temp.clear();
        Annotation(1,6,1);
         space=0;
        for(int i=0;i<data_unic.size();i=i+24)

        {
            data_unic[i]=data_unic[i+10];
            data_unic[i+1]=data_unic[i+11];
        }
        for(int i=0;i<data_unic.size();i=i+12)
        {
            for(char x=0;x<12;x++)
            {

                databuf.append(data_unic[i++]);

            }

            for(space;space<space_length;space)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1,0));
                space++;
            }


            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();

        }
        space=0;
        data_rec.append(temp);
        size=size+temp.size();
        temp.clear();
        //temp.append(RD_FormatTraceData(databuf,0,0));




        temp.clear();
        Annotation(1,7,1);
         space=0;
        for(int i=0;i<data_unic.size();i=i+24)
        {
            data_unic[i]=data_unic[i+12];
            data_unic[i+1]=data_unic[i+13];
        }
        for(int i=0;i<data_unic.size();i=i+12)
        {
            for(char x=0;x<12;x++)
            {

                databuf.append(data_unic[i++]);

            }

            // temp.append(RD_FormatTraceData(databuf,0,0));

            for(space;space<space_length;space)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1,0));
                space++;
            }

            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();

        }
        space=0;
        data_rec.append(temp);
        size=size+temp.size();
        temp.clear();
        Annotation(1,8,1);
          space=0;
        for(int i=0;i<data_unic.size();i=i+24)
        {
            data_unic[i]=data_unic[i+14];
            data_unic[i+1]=data_unic[i+15];
        }
        for(int i=0;i<data_unic.size();i=i+12)
        {
            for(char x=0;x<12;x++)
            {

                databuf.append(data_unic[i++]);

            }

            //temp.append(RD_FormatTraceData(databuf,0,0));

            for(space;space<space_length;space)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1,0));
                space++;
            }

            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();

        }
        space=0;
        data_rec.append(temp);
        size=size+temp.size();
        temp.clear();
        Annotation(1,9,1);
         space=0;
        for(int i=0;i<data_unic.size();i=i+24)
        {
            data_unic[i]=data_unic[i+16];
            data_unic[i+1]=data_unic[i+17];
        }
        for(int i=0;i<data_unic.size();i=i+12)
        {
            for(char x=0;x<12;x++)
            {

                databuf.append(data_unic[i++]);

            }

            // temp.append(RD_FormatTraceData(databuf,0,0));

            for(space;space<space_length;space)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1,0));
                space++;
            }

            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();

        }
        space=0;
        data_rec.append(temp);
        size=size+temp.size();
        temp.clear();
        Annotation(1,10,1);
        space=0;
        for(int i=0;i<data_unic.size();i=i+24)
        {
            data_unic[i]=data_unic[i+18];
            data_unic[i+1]=data_unic[i+19];
        }
        for(int i=0;i<data_unic.size();i=i+12)
        {
            for(char x=0;x<12;x++)
            {

                databuf.append(data_unic[i++]);

            }

            // temp.append(RD_FormatTraceData(databuf,0,0));

            for(space;space<space_length;space)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1,0));
                space++;
            }

            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();

        }
        space=0;
        data_rec.append(temp);
        size=size+temp.size();
        temp.clear();
        Annotation(1,11,1);
        space=0;
        for(int i=0;i<data_unic.size();i=i+24)
        {
            data_unic[i]=data_unic[i+20];
            data_unic[i+1]=data_unic[i+21];
        }
        for(int i=0;i<data_unic.size();i=i+12)
        {
            for(char x=0;x<12;x++)
            {

                databuf.append(data_unic[i++]);

            }

            //temp.append(RD_FormatTraceData(databuf,0,0));

            for(space;space<space_length;space)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1,0));
                space++;
            }

            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();

        }
        space=0;
        data_rec.append(temp);
        size=size+temp.size();
        temp.clear();
        Annotation(1,12,1);
        space=0;
        for(int i=0;i<data_unic.size();i=i+24)
        {
            data_unic[i]=data_unic[i+22];
            data_unic[i+1]=data_unic[i+23];
        }
        for(int i=0;i<data_unic.size();i=i+12)
        {
            for(char x=0;x<12;x++)
            {

                databuf.append(data_unic[i]);
                //qDebug()<<RythmLead;
                if(x==2)  {databuf[2] = RythmLead[0][RythmLead_index++];}
                if(x==3) {databuf[3] = RythmLead[0][RythmLead_index++];}

                i++;
            }

            // temp.append(RD_FormatTraceData(databuf,0,0));

            for(space;space<space_length;space)
            {
                temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1,0));
                space++;
            }

            temp.append(RD_FormatTraceData(databuf,0,0));


            databuf.clear();

        }
        space=0;
        data_rec.append(temp);
        size=size+temp.size();
        temp.clear();


    }



    data_rec.append(temp);
    size=size+temp.size();
    //space_Qstring(10,false);

    //space_speed12();

}


void Recorder::data_log_Real()
{
    QVector<qint16> buffer[ECG_LEAD_NUM_SIZE];
    QVector<ECG_DATA_TYPE> Sync_RythmReal[3];
    QByteArray data_unic=0;

    QByteArray temp=0;
    QByteArray databuf=0;
    float tempFloat=0;
    qint8 lb=0;
    qint8 hb=0;
    qint16 data_buff=0;
    qint16 RythmLead_buff=0;
    quint32 data_size=0;
    bool pos_neg=false;
    Sync_RythmReal[0].clear();
     Sync_RythmReal[1].clear();
      Sync_RythmReal[2].clear();
    // QVector<ECG_DATA_TYPE>tmp;

    //Data.RecSetting.PrintModinfo.RecState==REC_STATE_REAL_TIME;
//    for(quint8 i=0;i<ECG_LEAD_NUM_SIZE;i++)
//    {

//        for(quint32 w=0;w<Data.LeadsBuff[i].size();w++)
//        {
//            if(Data.LeadsBuff[i].at(w)!=0XFFFF && Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_AUTO_1_1  && Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_MANUAL_1_1)
//            {
//                if(NegativePace[i]==true)
//                {
//                    Data.LeadsBuff[i][w] = (Data.LeadsBuff[i].at(w))+(2*Data.MinMaxSignal.MaxSignal[i]);
//                }
//                else
//                {
//                    Data.LeadsBuff[i][w] = (Data.LeadsBuff[i].at(w))-(Data.MinMaxSignal.MinSignal[i]);
//                }
//            }

//        }

//    }

    for(quint32 w=0;w<Data.LeadsBuff[ReferenceLead[0]].size();w++)
    {

        Sync_RythmReal[0].append(Data.LeadsBuff[ReferenceLead[0]].at(w));
               Sync_RythmReal[1].append(Data.LeadsBuff[ReferenceLead[1]].at(w));
                      Sync_RythmReal[2].append(Data.LeadsBuff[ReferenceLead[2]].at(w));

    }
    //if(Data.RecSetting.PrintModinfo.RecState==REC_STATE_SYNC && Group_LEAD_draw!=1 && Automode==true)  log_start=false;
    for(char i=0;i<ECG_LEAD_NUM_SIZE;i++)
    {
        //         if(Group_LEAD_draw==1 && Data.RecSetting.PrintModinfo.RecState==REC_STATE_SYNC && start_recording==1 && Automode==true)
        //         {

        //             for(quint32 w=0;w<Data.LeadsBuff[i].size();w++)
        //             buffer_sync[i].append(Data.LeadsBuff[i].at(w));
        //         }
        //         else if(Data.RecSetting.PrintModinfo.RecState==REC_STATE_SYNC && start_recording==1 && Automode==true)
        //         {
        //          Data.LeadsBuff[i].clear();
        //          for(quint32 w=0;w<buffer_sync[i].size();w++)
        //          {
        //          Data.LeadsBuff[i].append(buffer_sync[i].at(w));
        //          }
        //         }
        //Data.RecSetting.PrintModinfo.RecState=REC_STATE_SYNC ;
        if(Data.RecSetting.PrintModinfo.RecState==REC_STATE_SYNC  && Automode==true)
        {
            if(Group_LEAD_draw==1)
            {
                for(quint32 w=0;w<Data.LeadsBuff[i].size();w++)
                {
                    buffer_sync[i].append(Data.LeadsBuff[i].at(w));
                }
            }
            else
            {

                data_size=Data.LeadsBuff[i].size();
                Data.LeadsBuff[i].clear();
                for(quint32 w=0;w<data_size && w+index_sync[i]<buffer_sync[i].size();w++)
                {

                    Data.LeadsBuff[i].append(buffer_sync[i].at(w+index_sync[i]));


                }
                index_sync[i]=index_sync[i]+data_size;

            }
        }


        buffer[i].clear();
        for(quint32 x=0;x<Data.LeadsBuff[i].size();x++)
        {

            tempFloat=Data.LeadsBuff[i].at(x);
            if(tempFloat==0XFFFF)
            {
                if(pos_neg==false)
                {
                    buffer[i].append(valid_data[i]+20);
                    pos_neg=true;
                }
                else
                {
                    buffer[i].append(valid_data[i]-20);
                    pos_neg=false;
                }
            }
            else
            {
                buffer[i].append((int)tempFloat);
                valid_data[i]=(int)tempFloat;
            }
            //buffer[i].append((int)tempFloat);
        }
    }
    if(start_recording==1)
    {
        for(int x=0;x<buffer[0].size();x++)
        {

            for(char i=0;i<2;i++)
            {
                data_buff=buffer[i].at(x);
                //  data_buff=data_buff & 0x3FFF;
                if(i==0)
                {
                    data_buff=(data_buff+I_OFFSET.toInt());//+dc_offset;

                }
                else
                {
                    data_buff=(data_buff+II_OFFSET.toInt());

                }
                //data_buff=data_buff>>1;
                data_buff=data_buff & 0x3fff;
                hb=data_buff >>8;
                hb=hb & 0x00FF;
                data_unic.append(hb);
                lb=data_buff & 0x00FF;
                data_unic.append(lb);


            }
            for(char i=8;i<12;i++)
            {
                data_buff=buffer[i].at(x);
                // data_buff=data_buff & 0x3FFF;

                //data_buff=data_buff+dc_offset;
                //data_buff=data_buff>>1;
                if(i==8)
                {
                    data_buff=(data_buff+III_OFFSET.toInt());//+dc_offset;
                }
                else if(i==9)
                {
                    data_buff=(data_buff+AVR_OFFSET.toInt());//+dc_offset;
                }
                else if(i==10)
                {
                    data_buff=(data_buff+AVL_OFFSET.toInt());//+dc_offset;
                }
                else if(i==11)
                {
                    data_buff=(data_buff+AVF_OFFSET.toInt());//+dc_offset;
                }
                data_buff=data_buff & 0x3fff;

                hb=data_buff >>8;
                hb=hb & 0x00FF;
                data_unic.append(hb);
                lb=data_buff & 0x00FF;
                data_unic.append(lb);

            }
            for(char i=2;i<8;i++)
            {
                data_buff=buffer[i].at(x);
                // data_buff=data_buff & 0x3FFF;

                // data_buff=data_buff+dc_offset;
                //data_buff=data_buff>>1;
                if(i==2)
                {
                    data_buff=(data_buff+V1_OFFSET.toInt());//-dc_offset;
                }
                else if(i==3)
                {
                    data_buff=(data_buff+V2_OFFSET.toInt());//-dc_offset;
                }
                else if(i==4)
                {
                    data_buff=(data_buff+V3_OFFSET.toInt());//-dc_offset;
                }
                else if(i==5)
                {
                    data_buff=(data_buff+V4_OFFSET.toInt());//+dc_offset;
                }
                else if(i==6)
                {
                    data_buff=(data_buff+V5_OFFSET.toInt());//+dc_offset;
                }
                else if(i==7)
                {
                    data_buff=(data_buff+V6_OFFSET.toInt());//+dc_offset;
                }
                data_buff=data_buff & 0x3fff;

                hb=data_buff >>8;
                hb=hb & 0x00FF;

                data_unic.append(hb);
                lb=data_buff & 0x00FF;
                data_unic.append(lb);

            }

            if(Data.RecSetting.PrintModinfo.RecState==REC_STATE_SYNC  && Automode==true && Group_LEAD_draw!=1)
            {
                tempFloat=Sync_RythmReal[0].at(x);

                if(tempFloat==0XFFFF)
                {
                    if(pos_neg==false)
                    {
                        RythmLead_buff=valid_data[12]+20;
                        pos_neg=true;
                    }
                    else
                    {
                        RythmLead_buff=valid_data[12]-20;
                        pos_neg=false;
                    }
                }
                else
                {
                    RythmLead_buff=tempFloat;
                    valid_data[12]=(int)tempFloat;
                }
               // RythmLead_buff=buffer[ReferenceLead[0]].at(x);
                RythmLead_buff=(RythmLead_buff+Pluse_OFFSET.toInt());
                RythmLead_buff=RythmLead_buff & 0x3FFF;
                hb=RythmLead_buff >>8;
                hb=hb & 0x00FF;
                RythmLead[0].append(hb);
                lb=RythmLead_buff & 0x00FF;
                RythmLead[0].append(lb);
                tempFloat=Sync_RythmReal[1].at(x);

                if(tempFloat==0XFFFF)
                {
                    if(pos_neg==false)
                    {
                        RythmLead_buff=valid_data[12]+20;
                        pos_neg=true;
                    }
                    else
                    {
                        RythmLead_buff=valid_data[12]-20;
                        pos_neg=false;
                    }
                }
                else
                {
                    RythmLead_buff=tempFloat;
                    valid_data[12]=(int)tempFloat;
                }
               // RythmLead_buff=buffer[ReferenceLead[1]].at(x);
                RythmLead_buff=(RythmLead_buff+Pluse1_OFFSET.toInt());
                RythmLead_buff=RythmLead_buff & 0x3FFF;
                hb=RythmLead_buff >>8;
                hb=hb & 0x00FF;
                RythmLead[1].append(hb);
                lb=RythmLead_buff & 0x00FF;
                RythmLead[1].append(lb);
                tempFloat=Sync_RythmReal[2].at(x);

                if(tempFloat==0XFFFF)
                {
                    if(pos_neg==false)
                    {
                        RythmLead_buff=valid_data[12]+20;
                        pos_neg=true;
                    }
                    else
                    {
                        RythmLead_buff=valid_data[12]-20;
                        pos_neg=false;
                    }
                }
                else
                {
                    RythmLead_buff=tempFloat;
                    valid_data[12]=(int)tempFloat;
                }
               // RythmLead_buff=buffer[ReferenceLead[2]].at(x);
                RythmLead_buff=(RythmLead_buff+Pluse2_OFFSET.toInt());
                RythmLead_buff=RythmLead_buff & 0x3FFF;
                hb=RythmLead_buff >>8;
                hb=hb & 0x00FF;
                RythmLead[2].append(hb);
                lb=RythmLead_buff & 0x00FF;
                RythmLead[2].append(lb);
                databuf.clear();
            }
            else
            {
                RythmLead_buff=buffer[ReferenceLead[0]].at(x);
                RythmLead_buff=(RythmLead_buff+Pluse_OFFSET.toInt());
                RythmLead_buff=RythmLead_buff & 0x3FFF;
                hb=RythmLead_buff >>8;
                hb=hb & 0x00FF;
                RythmLead[0].append(hb);
                lb=RythmLead_buff & 0x00FF;
                RythmLead[0].append(lb);







                RythmLead_buff=buffer[ReferenceLead[1]].at(x);
                RythmLead_buff=(RythmLead_buff+Pluse1_OFFSET.toInt());
                RythmLead_buff=RythmLead_buff & 0x3FFF;
                hb=RythmLead_buff >>8;
                hb=hb & 0x00FF;
                RythmLead[1].append(hb);
                lb=RythmLead_buff & 0x00FF;
                RythmLead[1].append(lb);


                RythmLead_buff=buffer[ReferenceLead[2]].at(x);
                RythmLead_buff=(RythmLead_buff+Pluse2_OFFSET.toInt());
                RythmLead_buff=RythmLead_buff & 0x3FFF;
                hb=RythmLead_buff >>8;
                hb=hb & 0x00FF;
                RythmLead[2].append(hb);
                lb=RythmLead_buff & 0x00FF;
                RythmLead[2].append(lb);
                databuf.clear();
            }

        }




        if(Group_LEAD_draw==1)
        {


            if(choose_mode=="AUTO 3" ||choose_mode=="AUTO 3+1"||choose_mode=="AUTO 3+2"||choose_mode=="AUTO 3+3"||choose_mode=="MANUAL 3+1"||choose_mode=="MANUAL 3+2"||choose_mode=="MANUAL 3+3"||choose_mode=="MANUAL 3")
            {
                for(int i=0;i<data_unic.size();i)
                {
                    for(char x=0;x<24;x++)
                    {

                        databuf.append(data_unic[i]);

                        if(x==6)  {databuf[6] = RythmLead[0][RythmLead_index];}
                        if(x==7) {databuf[7] = RythmLead[0][RythmLead_index+1];}
                        if(x==8)  {databuf[8] = RythmLead[1][RythmLead_index];}
                        if(x==9) {databuf[9] = RythmLead[1][RythmLead_index+1];}
                        if(x==10)  {databuf[10] = RythmLead[2][RythmLead_index];}
                        if(x==11) {databuf[11] = RythmLead[2][RythmLead_index+1];}


                        i++;
                    }
                    RythmLead_index=RythmLead_index+2;
                    // temp.append(RD_FormatTraceData(databuf,0,0));

                    if(space<space_length)
                    {
                       // if(choose_mode=="AUTO 3" ||choose_mode=="MANUAL 3") temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3,0));
                       // else if(choose_mode=="AUTO 3+1"|| choose_mode=="MANUAL 3+1")temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4,0));
                       // else if(choose_mode=="AUTO 3+2"||choose_mode=="AUTO 3+3")temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6,0));
                        if(first!=3)temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6,0));
                        else temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3,0));
                        space++;
                        if(space==space_length){sendisRecTrace();first=3;}
                    }
                    else
                    {

                        temp.append(RD_FormatTraceData( databuf,0,0));
                        // _OutData.CountRec[0]++;
                        //_OutData.CountRec[1]++;
                        // _OutData.CountRec[2]++;

                    }
                    databuf.clear();
                }
            }
            else if(choose_mode=="AUTO 12"|| choose_mode=="MANUAL 12" )
            {

                for(int i=0;i<data_unic.size();i=i+24)
                {
                    for(char x=0;x<24;x++)
                    {

                        databuf.append(data_unic[x+i]);

                        // i++;
                    }

                    //temp.append(RD_FormatTraceData(databuf,0,0));
                    if(space<space_length)
                    {
                        temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6|BLKBIT_TRC7|BLKBIT_TRC8|BLKBIT_TRC9|BLKBIT_TRC10|BLKBIT_TRC11|BLKBIT_TRC12,0));
                        space++;
                        if(space==space_length)sendisRecTrace();
                    }
                    else
                    {
                        temp.append(RD_FormatTraceData(databuf,0,0));
                        //_OutData.CountRec[0]++;
                        //  _OutData.CountRec[1]++;
                        // _OutData.CountRec[2]++;
                        // _OutData.CountRec[3]++;
                        // _OutData.CountRec[4]++;
                        // _OutData.CountRec[5]++;


                    }
                    databuf.clear();
                }
            }
            else if(choose_mode=="AUTO 6" || choose_mode=="MANUAL 6"|| choose_mode=="MANUAL 6+1"|| choose_mode=="MANUAL 6+2"|| choose_mode=="MANUAL 6+3"||choose_mode=="AUTO 6+3" ||choose_mode=="AUTO 6+2"||choose_mode=="AUTO 6+1")
            {

                for(int i=0;i<data_unic.size();i=i+24)
                {
                    for(char x=0;x<24;x++)
                    {

                        databuf.append(data_unic[x+i]);
                        if(x==12)  {databuf[12] = RythmLead[0][RythmLead_index];}
                        if(x==13) {databuf[13] = RythmLead[0][RythmLead_index+1];}
                        if(x==14)  {databuf[14] = RythmLead[1][RythmLead_index];}
                        if(x==15) {databuf[15] = RythmLead[1][RythmLead_index+1];}
                        if(x==16)  {databuf[16] = RythmLead[2][RythmLead_index];}
                        if(x==17) {databuf[17] = RythmLead[2][RythmLead_index+1];}
                        // i++;
                    }
                    RythmLead_index=RythmLead_index+2;
                    //temp.append(RD_FormatTraceData(databuf,0,0));
                    if(space<space_length)
                    {
//                        if(choose_mode=="AUTO 6" ||choose_mode=="MANUAL 6"||choose_mode=="MANUAL 6+3"||choose_mode=="MANUAL 6+2"||choose_mode=="MANUAL 6+1")temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6,0));
//                        else if(choose_mode=="AUTO 6+3"||choose_mode=="AUTO 6+2"||choose_mode=="AUTO 6+1")temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6|BLKBIT_TRC7|BLKBIT_TRC8|BLKBIT_TRC9,0));
                        if(first!=3) temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6|BLKBIT_TRC7|BLKBIT_TRC8|BLKBIT_TRC9,0));
                        else temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6,0));
                        space++;
                        if(space==space_length){sendisRecTrace();first=3;}
                    }
                    else
                    {
                        temp.append(RD_FormatTraceData(databuf,0,0));
                        //_OutData.CountRec[0]++;
                        //  _OutData.CountRec[1]++;
                        // _OutData.CountRec[2]++;
                        // _OutData.CountRec[3]++;
                        // _OutData.CountRec[4]++;
                        // _OutData.CountRec[5]++;


                    }
                    databuf.clear();
                }
            }
            else if(choose_mode=="AUTO 1+1" || choose_mode=="MANUAL 1+1")
            {
                for(int i=0;i<data_unic.size();i=i+12)
                {
                    for(char x=0;x<12;x++)
                    {

                        databuf.append(data_unic[i]);

                        if(x==2)  {databuf[2] = RythmLead[0][RythmLead_index++];}
                        if(x==3) {databuf[3] = RythmLead[0][RythmLead_index++];}


                        i++;
                    }

                    //  temp.append(RD_FormatTraceData(databuf,0,0));
                    if(space<space_length)
                    {
                        //                        if(choose_mode=="AUTO 1+1")
                        temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2,0));
                        //                        else temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1,0));
                        space++;
                        if(space==space_length)sendisRecTrace();
                    }
                    else
                    {
                        temp.append(RD_FormatTraceData(databuf,0,0));
                        //_OutData.CountRec[0]++;
                    }
                    databuf.clear();
                }
            }

        }
        else if(Group_LEAD_draw==2)
        {


            if(choose_mode=="AUTO 3" ||choose_mode=="AUTO 3+1"||choose_mode=="AUTO 3+2"||choose_mode=="AUTO 3+3"||choose_mode=="MANUAL 3+1"||choose_mode=="MANUAL 3+2"||choose_mode=="MANUAL 3+3"||choose_mode=="MANUAL 3")
            {
                for(int i=0;i<data_unic.size();i=i+24)
                {
                    data_unic[i]=data_unic[i+6];
                    data_unic[i+1]=data_unic[i+7];
                    data_unic[i+2]=data_unic[i+8];
                    data_unic[i+3]=data_unic[i+9];
                    data_unic[i+4]=data_unic[i+10];
                    data_unic[i+5]=data_unic[i+11];

                }
                for(int i=0;i<data_unic.size();i)
                {
                    for(char x=0;x<24;x++)
                    {

                        databuf.append(data_unic[i]);
                        //qDebug()<<RythmLead;
                        if(x==6)  {databuf[6] = RythmLead[0][RythmLead_index];}
                        if(x==7) {databuf[7] = RythmLead[0][RythmLead_index+1];}
                        if(x==8)  {databuf[8] = RythmLead[1][RythmLead_index];}
                        if(x==9) {databuf[9] = RythmLead[1][RythmLead_index+1];}
                        if(x==10)  {databuf[10] = RythmLead[2][RythmLead_index];}
                        if(x==11) {databuf[11] = RythmLead[2][RythmLead_index+1];}


                        i++;
                    }
                    RythmLead_index=RythmLead_index+2;
                    if(space<space_length)
                    {
                        if(first!=3)temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6,0));
                        else temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3,0));
                        space++;
                        if(space==space_length){first=3;}
                    }
                    else
                    {
                        temp.append(RD_FormatTraceData(databuf,0,0));
                        //_OutData.CountRec[3]++;
                        //_OutData.CountRec[4]++;
                        //  _OutData.CountRec[5]++;


                    }
                    databuf.clear();
                }
            }
            else if(choose_mode=="AUTO 6" ||choose_mode=="MANUAL 6"|| choose_mode=="MANUAL 6+1"|| choose_mode=="MANUAL 6+2"|| choose_mode=="MANUAL 6+3"||choose_mode=="AUTO 6+3"||choose_mode=="AUTO 6+2"||choose_mode=="AUTO 6+1"  )
            {
                for(int i=0;i<data_unic.size();i=i+24)
                {
                    data_unic[i]=data_unic[i+12];
                    data_unic[i+1]=data_unic[i+13];
                    data_unic[i+2]=data_unic[i+14];
                    data_unic[i+3]=data_unic[i+15];
                    data_unic[i+4]=data_unic[i+16];
                    data_unic[i+5]=data_unic[i+17];
                    data_unic[i+6]=data_unic[i+18];
                    data_unic[i+7]=data_unic[i+19];
                    data_unic[i+8]=data_unic[i+20];
                    data_unic[i+9]=data_unic[i+21];
                    data_unic[i+10]=data_unic[i+22];
                    data_unic[i+11]=data_unic[i+23];

                }
                for(int i=0;i<data_unic.size();i=i+24)
                {
                    for(char x=0;x<24;x++)
                    {

                        databuf.append(data_unic[x+i]);

                        if(x==12)  {databuf[12] = RythmLead[0][RythmLead_index];}
                        if(x==13) {databuf[13] = RythmLead[0][RythmLead_index+1];}
                        if(x==14)  {databuf[14] = RythmLead[1][RythmLead_index];}
                        if(x==15) {databuf[15] = RythmLead[1][RythmLead_index+1];}
                        if(x==16)  {databuf[16] = RythmLead[2][RythmLead_index];}
                        if(x==17) {databuf[17] = RythmLead[2][RythmLead_index+1];}

                        // i++;
                    }
                    RythmLead_index=RythmLead_index+2;
                    //  temp.append(RD_FormatTraceData(databuf,0,0));
                    if(space<space_length)
                    {
                        if(first!=3) temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6|BLKBIT_TRC7|BLKBIT_TRC8|BLKBIT_TRC9,0));
                        else temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6,0));
                        space++;
                        if(space==space_length){first=3;}
                    }
                    else
                    {
                        temp.append(RD_FormatTraceData(databuf,0,0));
                        //_OutData.CountRec[6]++;
                        //_OutData.CountRec[7]++;
                        // _OutData.CountRec[8]++;
                        // _OutData.CountRec[9]++;
                        //_OutData.CountRec[10]++;
                        //_OutData.CountRec[11]++;
                    }
                    databuf.clear();
                }
            }
            else if(choose_mode=="AUTO 1+1"|| choose_mode=="MANUAL 1+1")
            {
                for(int i=0;i<data_unic.size();i=i+24)
                {
                    data_unic[i]=data_unic[i+2];
                    data_unic[i+1]=data_unic[i+3];


                }
                for(int i=0;i<data_unic.size();i=i+12)
                {
                    for(char x=0;x<12;x++)
                    {

                        databuf.append(data_unic[i]);
                        //qDebug()<<RythmLead;
                        if(x==2)  {databuf[2] = RythmLead[0][RythmLead_index++];}
                        if(x==3) {databuf[3] = RythmLead[0][RythmLead_index++];}

                        i++;
                    }

                    //temp.append(RD_FormatTraceData(databuf,0,0));
                    if(space<space_length)
                    {
                        temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1,0));
                        space++;
                    }
                    else
                    {
                        temp.append(RD_FormatTraceData(databuf,0,0));
                        //_OutData.CountRec[1]++;
                    }
                    databuf.clear();
                }
            }
        }
        else if(Group_LEAD_draw==3)
        {

            if(choose_mode=="AUTO 3" ||choose_mode=="AUTO 3+1"||choose_mode=="AUTO 3+2"||choose_mode=="AUTO 3+3"||choose_mode=="MANUAL 3+1"||choose_mode=="MANUAL 3+2"||choose_mode=="MANUAL 3+3"||choose_mode=="MANUAL 3")
            {
                for(int i=0;i<data_unic.size();i=i+24)
                {
                    data_unic[i]=data_unic[i+12];
                    data_unic[i+1]=data_unic[i+13];
                    data_unic[i+2]=data_unic[i+14];
                    data_unic[i+3]=data_unic[i+15];
                    data_unic[i+4]=data_unic[i+16];
                    data_unic[i+5]=data_unic[i+17];

                }
                for(int i=0;i<data_unic.size();i)
                {
                    for(char x=0;x<24;x++)
                    {

                        databuf.append(data_unic[i]);
                        //qDebug()<<RythmLead;
                        if(x==6)  {databuf[6] = RythmLead[0][RythmLead_index];}
                        if(x==7) {databuf[7] = RythmLead[0][RythmLead_index+1];}
                        if(x==8)  {databuf[8] = RythmLead[1][RythmLead_index];}
                        if(x==9) {databuf[9] = RythmLead[1][RythmLead_index+1];}
                        if(x==10)  {databuf[10] = RythmLead[2][RythmLead_index];}
                        if(x==11) {databuf[11] = RythmLead[2][RythmLead_index+1];}


                        i++;
                    }
                    RythmLead_index=RythmLead_index+2;
                    if(space<space_length)
                    {
                        if(first!=3)temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6,0));
                        else temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3,0));
                        space++;
                        if(space==space_length){first=3;}
                    }
                    else
                    {
                        temp.append(RD_FormatTraceData(databuf,0,0));
                        //_OutData.CountRec[3]++;
                        //_OutData.CountRec[4]++;
                        //  _OutData.CountRec[5]++;


                    }
                    databuf.clear();
                }
            }
            else
            {
                for(int i=0;i<data_unic.size();i=i+24)
                {
                    data_unic[i]=data_unic[i+4];
                    data_unic[i+1]=data_unic[i+5];


                }
                for(int i=0;i<data_unic.size();i=i+12)
                {
                    for(char x=0;x<12;x++)
                    {

                        databuf.append(data_unic[i]);
                        //qDebug()<<RythmLead;
                        if(x==2)  {databuf[2] = RythmLead[0][RythmLead_index++];}
                        if(x==3) {databuf[3] = RythmLead[0][RythmLead_index++];}

                        i++;
                    }

                    //temp.append(RD_FormatTraceData(databuf,0,0));
                    if(space<space_length)
                    {
                        temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1,0));
                        space++;
                    }
                    else
                    {
                        temp.append(RD_FormatTraceData(databuf,0,0));
                        //_OutData.CountRec[2]++;



                    }
                    databuf.clear();
                }
            }
        }
        else if(Group_LEAD_draw==4)
        {

            if(choose_mode=="AUTO 3" ||choose_mode=="AUTO 3+1"||choose_mode=="AUTO 3+2"||choose_mode=="AUTO 3+3"||choose_mode=="MANUAL 3+1"||choose_mode=="MANUAL 3+2"||choose_mode=="MANUAL 3+3"||choose_mode=="MANUAL 3")
            {
                for(int i=0;i<data_unic.size();i=i+24)
                {
                    data_unic[i]=data_unic[i+18];
                    data_unic[i+1]=data_unic[i+19];
                    data_unic[i+2]=data_unic[i+20];
                    data_unic[i+3]=data_unic[i+21];
                    data_unic[i+4]=data_unic[i+22];
                    data_unic[i+5]=data_unic[i+23];

                }
                for(int i=0;i<data_unic.size();i)
                {
                    for(char x=0;x<24;x++)
                    {

                        databuf.append(data_unic[i]);
                        //qDebug()<<RythmLead;
                        if(x==6)  {databuf[6] = RythmLead[0][RythmLead_index];}
                        if(x==7) {databuf[7] = RythmLead[0][RythmLead_index+1];}
                        if(x==8)  {databuf[8] = RythmLead[1][RythmLead_index];}
                        if(x==9) {databuf[9] = RythmLead[1][RythmLead_index+1];}
                        if(x==10)  {databuf[10] = RythmLead[2][RythmLead_index];}
                        if(x==11) {databuf[11] = RythmLead[2][RythmLead_index+1];}


                        i++;
                    }
                    RythmLead_index=RythmLead_index+2;
                    if(space<space_length)
                    {
                        if(first!=3)temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3|BLKBIT_TRC4|BLKBIT_TRC5|BLKBIT_TRC6,0));
                        else temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1|BLKBIT_TRC2|BLKBIT_TRC3,0));
                        space++;
                        if(space==space_length){first=3;}
                    }
                    else
                    {
                        temp.append(RD_FormatTraceData(databuf,0,0));
                        //_OutData.CountRec[3]++;
                        //_OutData.CountRec[4]++;
                        //  _OutData.CountRec[5]++;


                    }
                    databuf.clear();
                }
            }
            else
            {

                for(int i=0;i<data_unic.size();i=i+24)
                {
                    data_unic[i]=data_unic[i+6];
                    data_unic[i+1]=data_unic[i+7];


                }
                for(int i=0;i<data_unic.size();i=i+12)
                {
                    for(char x=0;x<12;x++)
                    {

                        databuf.append(data_unic[i]);
                        //qDebug()<<RythmLead;
                        if(x==2)  {databuf[2] = RythmLead[0][RythmLead_index++];}
                        if(x==3) {databuf[3] = RythmLead[0][RythmLead_index++];}

                        i++;
                    }

                    // temp.append(RD_FormatTraceData(databuf,0,0));
                    if(space<space_length)
                    {
                        temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1,0));
                        space++;
                    }
                    else
                    {
                        temp.append(RD_FormatTraceData(databuf,0,0));
                        //_OutData.CountRec[3]++;

                    }
                    databuf.clear();
                }

            }
        }
        else
        {
            for(int i=0;i<data_unic.size();i=i+24)
            {
                if(Group_LEAD_draw==5)
                {
                    data_unic[i]=data_unic[i+8];
                    data_unic[i+1]=data_unic[i+9];
                }
                else if(Group_LEAD_draw==6)
                {
                    data_unic[i]=data_unic[i+10];
                    data_unic[i+1]=data_unic[i+11];
                }
                else if(Group_LEAD_draw==7)
                {
                    data_unic[i]=data_unic[i+12];
                    data_unic[i+1]=data_unic[i+13];
                }
                else if(Group_LEAD_draw==8)
                {
                    data_unic[i]=data_unic[i+14];
                    data_unic[i+1]=data_unic[i+15];
                }
                else if(Group_LEAD_draw==9)
                {
                    data_unic[i]=data_unic[i+16];
                    data_unic[i+1]=data_unic[i+17];
                }
                else if(Group_LEAD_draw==10)
                {
                    data_unic[i]=data_unic[i+18];
                    data_unic[i+1]=data_unic[i+19];
                }
                else if(Group_LEAD_draw==11)
                {
                    data_unic[i]=data_unic[i+20];
                    data_unic[i+1]=data_unic[i+21];
                }
                else if(Group_LEAD_draw==12)
                {
                    data_unic[i]=data_unic[i+22];
                    data_unic[i+1]=data_unic[i+23];
                }


            }
            for(int i=0;i<data_unic.size();i=i+12)
            {
                for(char x=0;x<12;x++)
                {

                    databuf.append(data_unic[i]);
                    //qDebug()<<RythmLead;
                    if(x==2)  {databuf[2] = RythmLead[0][RythmLead_index++];}
                    if(x==3) {databuf[3] = RythmLead[0][RythmLead_index++];}

                    i++;
                }

                //  temp.append(RD_FormatTraceData(databuf,0,0));
                if(space<space_length)
                {
                    temp.append(RD_FormatTraceData(databuf,BLKBIT_TRC1,0));
                    space++;
                }
                else
                {
                    temp.append(RD_FormatTraceData(databuf,0,0));
                    //_OutData.CountRec[Group_LEAD_draw-1]++;
                }
                databuf.clear();
            }
        }


        data_rec.append(temp);
        size=size+temp.size();
    }
    else
    {

        if(choose_mode=="RHYTHM_1"||choose_mode=="RHYTHM_2"||choose_mode=="RHYTHM_3")
        {

            for(quint32 x=0;x<buffer[ReferenceLead[0]].size();x++)
            {
                buffer_rhythm[0].append(buffer[ReferenceLead[0]].at(x));
                 buffer_rhythm[1].append(buffer[ReferenceLead[1]].at(x));
                  buffer_rhythm[2].append(buffer[ReferenceLead[2]].at(x));
            }
        }
        else
        {
            for(int x=0;x<buffer[0].size();x++)
            {
                RythmLead_buff=buffer[ReferenceLead[0]].at(x);
                RythmLead_buff=(RythmLead_buff+Pluse_OFFSET.toInt());
                hb=RythmLead_buff >>8;
                hb=hb & 0x00FF;
                RythmLead[0].append(hb);
                lb=RythmLead_buff & 0x00FF;
                RythmLead[0].append(lb);
                RythmLead_buff=buffer[ReferenceLead[1]].at(x);
                RythmLead_buff=(RythmLead_buff+Pluse1_OFFSET.toInt());
                hb=RythmLead_buff >>8;
                hb=hb & 0x00FF;
                RythmLead[1].append(hb);
                lb=RythmLead_buff & 0x00FF;
                RythmLead[1].append(lb);
                RythmLead_buff=buffer[ReferenceLead[2]].at(x);
                RythmLead_buff=(RythmLead_buff+Pluse2_OFFSET.toInt());
                hb=RythmLead_buff >>8;
                hb=hb & 0x00FF;
                RythmLead[2].append(hb);
                lb=RythmLead_buff & 0x00FF;
                RythmLead[2].append(lb);
                databuf.clear();

            }
        }
    }

}



QByteArray Recorder::print_info()
{
    QByteArray temp=0;
    QString info[48];
    QString tem1=NULL;
    quint8 No_filter=0;
    struct header_prints header;
    //header.date=QDateTime::currentDateTime().date().toString("yyyy/MM/dd");
    // header.time=QDateTime::currentDateTime().time().toString("hh:mm:ss");
//    header.date=Data.RecSetting.SystemSettingInfo.SysDateTime.date().toString("yyyy/MM/dd");
//    header.time=Data.RecSetting.SystemSettingInfo.SysDateTime.time().toString("hh:mm:ss");
    if(Data.RecSetting.SystemSettingInfo.CalendarType==CALENDAR_CHRISTIAN)
        {
            header.date=Data.RecSetting.SystemSettingInfo.SysDateTime.date().toString("yyyy/MM/dd");
        }
        else
        {

              QStringList SOLAR=  ConvertDate.MiladytoShamsi(Data.RecSetting.SystemSettingInfo.SysDateTime.date().toString("yyyy"),Data.RecSetting.SystemSettingInfo.SysDateTime.date().toString("MM"),Data.RecSetting.SystemSettingInfo.SysDateTime.date().toString("dd"));
              header.date=SOLAR[0]+"/"+SOLAR[1]+"/"+SOLAR[2];
        }
        header.time=Data.RecSetting.SystemSettingInfo.SysDateTime.time().toString("hh:mm:ss");
    //qDebug()<<Data.RecSetting.SystemSettingInfo.SysDateTime.toString();
    // Data.RecSetting.PrintModinfo.Mode=RECORDMODE_AUTO_6;
    switch(Data.RecSetting.PrintModinfo.Mode)
    {
    case RECORDMODE_MANUAL_1_1:   header.rec_type="Manual 1+1";break;
    case RECORDMODE_MANUAL_3:     header.rec_type="Manual 3";break;
    case RECORDMODE_MANUAL_3_1:   header.rec_type="Manual 3+1";break;
    case RECORDMODE_MANUAL_3_2:   header.rec_type="Manual 3+2";break;
    case RECORDMODE_MANUAL_3_3:   header.rec_type="Manual 3+3";break;
    case RECORDMODE_MANUAL_6:     header.rec_type="Manual 6";break;
    case RECORDMODE_MANUAL_6_1:   header.rec_type="Manual 6+1";break;
    case RECORDMODE_MANUAL_6_2:   header.rec_type="Manual 6+2";break;
    case RECORDMODE_MANUAL_6_3:   header.rec_type="Manual 6+3";break;
    case RECORDMODE_MANUAL_12:    header.rec_type="Manual 12";break;
    case RECORDMODE_AUTO_1_1:     header.rec_type="Auto 1+1";break;
    case RECORDMODE_AUTO_3:       header.rec_type="Auto 3";break;
    case RECORDMODE_AUTO_3_1:     header.rec_type="Auto 3+1";break;
    case RECORDMODE_AUTO_3_2:     header.rec_type="Auto 3+2";break;
    case RECORDMODE_AUTO_3_3:     header.rec_type="Auto 3+3";break;
    case RECORDMODE_AUTO_6:       header.rec_type="Auto 6";break;
    case RECORDMODE_AUTO_6_3:     header.rec_type="Auto 6+3";break;
    case RECORDMODE_AUTO_6_2:     header.rec_type="Auto 6+2";break;
    case RECORDMODE_AUTO_6_1:     header.rec_type="Auto 6+1";break;
    case RECORDMODE_AUTO_12:      header.rec_type="Auto 12";break;
    case RECORDMODE_RHYTHM_1:       header.rec_type="Rhythm_1";break;
        case RECORDMODE_RHYTHM_2:       header.rec_type="Rhythm_2";break;
        case RECORDMODE_RHYTHM_3:       header.rec_type="Rhythm_3";break;
    default:                      header.rec_type="Error";break ;
    };
    //Data.HeartRate=60;
    if(Data.HeartRate>=20 && Data.HeartRate<=300)
    {

        header.heart_rate=QString::number(Data.HeartRate) ;
    }
    else if(Data.HeartRate<20)
    {
        header.heart_rate="---";
    }
    else if(Data.HeartRate>300)
    {
        header.heart_rate="+++";
    }
 //   header.name=Data.RecSetting.PatientInfo.Name;
    if(Data.RecSetting.UserSettingInfo.Demo==STATUS_OFF)
     {
          header.name=Data.RecSetting.PatientInfo.Name;
          header.patient_id=Data.RecSetting.PatientInfo.ID;
          header.hospital_ward=Data.RecSetting.SystemSettingInfo.HospitalWard;
          header.physician_name=Data.RecSetting.PatientInfo.PhysicianName;
    }
    else
    {
       header.name= "DEMO";
       header.patient_id="DEMO";
       header.hospital_ward="DEMO";
       header.physician_name="DEMO";
    }


    // header.name="Alireza Mousavi";





    //header.patient_id="25896";
    //Data.RecSetting.PatientInfo.Gender=GENDER_MALE;
    switch(Data.RecSetting.PatientInfo.Gender)
    {
    case GENDER_MALE:   header.gender="Male";break;
    case GENDER_FEMALE: header.gender="Female";break;
    case GENDER_NONE:   header.gender="None";break;
    default:            header.gender="None";
    };
     header.weight=Data.RecSetting.PatientInfo.Weight;
    //header.weight="80";
    // Data.RecSetting.PatientInfo.Units.Weight=WEIGHT_UNIT_KG;
    switch(Data.RecSetting.PatientInfo.Units.Weight)
    {
    case WEIGHT_UNIT_KG: header.weightUNIT="Kg";break;
    case WEIGHT_UNIT_LB: header.weightUNIT="LB";break;
    default:             header.weightUNIT="None";break;
    };

     header.height=Data.RecSetting.PatientInfo.Height;
    // header.height="180";
    // Data.RecSetting.PatientInfo.Units.Height=HIGHT_UNIT_CM;
    switch(Data.RecSetting.PatientInfo.Units.Height)
    {
    case HIGHT_UNIT_CM:   header.heightUNIT="Cm";break;
    case HIGHT_UNIT_FOOT: header.heightUNIT="foot";break;
    default:              header.heightUNIT="None";break;
    };
    //Data.RecSetting.PatientInfo.BloodType=O_BLOOD_POSITIVE;
    switch(Data.RecSetting.PatientInfo.BloodType)
    {
    case A_BLOOD_POSITIVE: header.blood_type="A+";break;
    case A_BLOOD_NEGATIVE: header.blood_type="A-";break;
    case B_BLOOD_POSITIVE: header.blood_type="B+";break;
    case B_BLOOD_NEGATIVE: header.blood_type="B-";break;
    case AB_BLOOD_POSITIVE:header.blood_type="AB+";break;
    case AB_BLOOD_NEGATIVE:header.blood_type="AB-";break;
    case O_BLOOD_POSITIVE: header.blood_type="O+";break;
    case O_BLOOD_NEGATIVE: header.blood_type="O-";break;
    case BLOOD_UNKNOWN:    header.blood_type="Unknown";break;
    default:               header.blood_type="Unknown";
    };
    header.age=Data.RecSetting.PatientInfo.Age;
    // header.age="35";
    // Data.RecSetting.PatientInfo.Units.Age=AGE_UNIT_YEARS;
    switch(Data.RecSetting.PatientInfo.Units.Age)
    {
    case AGE_UNIT_YEARS:   header.ageUNIT="Years";break;
    case AGE_UNIT_MONTH:   header.ageUNIT="Month";break;
    default:               header.ageUNIT="None";break;
    };

    //    Data.RecSetting.Filterinfo.DriftFilter=STATUS_ON;
    //    Data.RecSetting.Filterinfo.LowPassFilter=FRQ_150_HZ;
    //    Data.RecSetting.Filterinfo.HUMFilter=FRQ_60_HZ;
    //    Data.RecSetting.Filterinfo.EMGFilter=STATUS_ON;
    // Data.RecSetting.RecInfo.Sensitivity=SENSITIVITY_5;
    switch(Data.RecSetting.RecInfo.Sensitivity)
    {
    case SENSITIVITY_2_5:   header.gain="2.5";break;
    case SENSITIVITY_5:     header.gain="5";break;
    case SENSITIVITY_10:    header.gain="10";break;
    case SENSITIVITY_20:    header.gain="20";break;
    case SENSITIVITY_AUTO:
     {
        switch(Data.RecSetting.RecInfo.AutoGain)
        {
        case SENSITIVITY_2_5:   header.gain="Auto(2.5)";break;
        case SENSITIVITY_5:     header.gain="Auto(5)";break;
        case SENSITIVITY_10:    header.gain="Auto(10)";break;
        case SENSITIVITY_20:    header.gain="Auto(20)";break;
        default:                header.gain="Error";
        }break;
    }

    default:                header.gain="Error";
    };
    // header.filter="0.5-150-H50-EmG";
    //  Data.RecSetting.Filterinfo.DriftFilter=STATUS_ON;
    switch(Data.RecSetting.Filterinfo.DriftFilter)
    {
    case STATUS_OFF: header.filterdrift=" ";No_filter++;break;
    case STATUS_ON:  header.filterdrift="Drift-";break;
    default:         header.filterdrift="error-";
    };
    // Data.RecSetting.Filterinfo.LowPassFilter=FRQ_150_HZ;
    switch(Data.RecSetting.Filterinfo.LowPassFilter)
    {
    case FRQ_OFF:     header.filterlowpass=" ";No_filter++;break;
    case FRQ_25_HZ:   header.filterlowpass="25-";break;
    case FRQ_35_HZ:   header.filterlowpass="35-";break;
    case FRQ_75_HZ:   header.filterlowpass="75-";break;
    case FRQ_150_HZ:  header.filterlowpass="150-";break;
    default:          header.filterlowpass="error-";
    };
    //Data.RecSetting.Filterinfo.HUMFilter=FRQ_50_HZ;
    switch(Data.RecSetting.Filterinfo.HUMFilter)
    {
    case HUM_FILTER_OFF: header.filterHUM=" ";No_filter++;break;
    case FRQ_50_HZ:      header.filterHUM="HUM-";break;
    case FRQ_60_HZ:      header.filterHUM="HUM-";break;
    case HUM_FILTER_ON:  header.filterHUM="HUM-";break;
    default:             header.filterHUM="error";

    };
    // Data.RecSetting.Filterinfo.EMGFilter=STATUS_OFF;
    switch(Data.RecSetting.Filterinfo.EMGFilter)
    {
    case STATUS_OFF:     header.filterEMG=" ";No_filter++;break;
    case STATUS_ON:      header.filterEMG="EMG";break;
    default:             header.filterEMG="error";
    };
   // header.hospital_ward=Data.RecSetting.SystemSettingInfo.HospitalWard;
    // header.hospital_ward="Milad Hospital";
    header.speed=rec_speed;

    //header.physician_name="Dr mansoori";
    //Data.RecSetting.RecInfo.RecTime=REC_TIME_6;
    header.rec_time=QString::number(Data.RecSetting.RecInfo.RecTime+3) ;
    header.rhythm_time=QString::number((Data.RecSetting.PrintModinfo.LenOfRhythmRec+1)*30) ;
    if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_1_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6)header.rec_time="---";
    switch(Data.RecSetting.PrintModinfo.RhythmLead[0])
    {
    case ECG_LEAD_I:   header.rhythm_lead_1="I";break;
    case ECG_LEAD_II:  header.rhythm_lead_1="II";break;
    case ECG_LEAD_V1:  header.rhythm_lead_1="V1";break;
    case ECG_LEAD_V2:  header.rhythm_lead_1="V2";break;
    case ECG_LEAD_V3:  header.rhythm_lead_1="V3";break;
    case ECG_LEAD_V4:  header.rhythm_lead_1="V4";break;
    case ECG_LEAD_V5:  header.rhythm_lead_1="V5";break;
    case ECG_LEAD_V6:  header.rhythm_lead_1="V6";break;
    case ECG_LEAD_III: header.rhythm_lead_1="III";break;
    case ECG_LEAD_AVR: header.rhythm_lead_1="aVR";break;
    case ECG_LEAD_AVL: header.rhythm_lead_1="aVL";break;
    case ECG_LEAD_AVF: header.rhythm_lead_1="aVF";break;
    default:           header.rhythm_lead_1="error";
    };
    switch(Data.RecSetting.PrintModinfo.RhythmLead[1])
    {
    case ECG_LEAD_I:   header.rhythm_lead_2="I";break;
    case ECG_LEAD_II:  header.rhythm_lead_2="II";break;
    case ECG_LEAD_V1:  header.rhythm_lead_2="V1";break;
    case ECG_LEAD_V2:  header.rhythm_lead_2="V2";break;
    case ECG_LEAD_V3:  header.rhythm_lead_2="V3";break;
    case ECG_LEAD_V4:  header.rhythm_lead_2="V4";break;
    case ECG_LEAD_V5:  header.rhythm_lead_2="V5";break;
    case ECG_LEAD_V6:  header.rhythm_lead_2="V6";break;
    case ECG_LEAD_III: header.rhythm_lead_2="III";break;
    case ECG_LEAD_AVR: header.rhythm_lead_2="aVR";break;
    case ECG_LEAD_AVL: header.rhythm_lead_2="aVL";break;
    case ECG_LEAD_AVF: header.rhythm_lead_2="aVF";break;
    default:           header.rhythm_lead_2="error";
    };
    switch(Data.RecSetting.PrintModinfo.RhythmLead[2])
    {
    case ECG_LEAD_I:   header.rhythm_lead_3="I";break;
    case ECG_LEAD_II:  header.rhythm_lead_3="II";break;
    case ECG_LEAD_V1:  header.rhythm_lead_3="V1";break;
    case ECG_LEAD_V2:  header.rhythm_lead_3="V2";break;
    case ECG_LEAD_V3:  header.rhythm_lead_3="V3";break;
    case ECG_LEAD_V4:  header.rhythm_lead_3="V4";break;
    case ECG_LEAD_V5:  header.rhythm_lead_3="V5";break;
    case ECG_LEAD_V6:  header.rhythm_lead_3="V6";break;
    case ECG_LEAD_III: header.rhythm_lead_3="III";break;
    case ECG_LEAD_AVR: header.rhythm_lead_3="aVR";break;
    case ECG_LEAD_AVL: header.rhythm_lead_3="aVL";break;
    case ECG_LEAD_AVF: header.rhythm_lead_3="aVF";break;
    default:           header.rhythm_lead_3="error";
    };

    //    switch(Data.RecSetting.RecStatus)
    //    {
    //    case REC_STATUS_NORMAL:           header.rec_status="Normal ";break;
    //    case REC_STATUS_RHYTHM:           header.rec_status="Normal ";break;
    //    case REC_STATUS_PERIODIC:         header.rec_status="PERIODIC ";break;
    //    case REC_STATUS_PERIODIC_RHYTHM:  header.rec_status="PERIODIC";break;
    //    default:                          header.rec_status="error";
    //    };
    //Data.RecSetting.PrintModinfo.RecState=REC_STATE_REAL_TIME;
    switch(Data.RecSetting.PrintModinfo.RecState)
    {
    case REC_STATE_SYNC:           header.rec_mod="Sync";break;
    case REC_STATE_REAL_TIME:       header.rec_mod="Real";break;
    default:                          header.rec_mod="error";
    };
    // Data.RecSetting.RecStatus=REC_STATUS_NORMAL;
    switch(Data.RecSetting.RecStatus)
    {
    case REC_STATUS_NORMAL:           header.rec_status="Normal ";break;
    case REC_STATUS_RHYTHM:           header.rec_status="Normal ";break;
    case REC_STATUS_REVIEW:           header.rec_status="REVIEW ";break;
    case REC_STATUS_PERIODIC:         header.rec_status="PERIODIC ";break;
    case REC_STATUS_COPY:             header.rec_status="COPY ";break;
    case REC_STATUS_PERIODIC_RHYTHM:  header.rec_status="PERIODIC ";break;
    default:                          header.rec_status="error ";
    };
    // Data.RecSetting.UserSettingInfo.Pace=STATUS_OFF;
    switch(Data.RecSetting.UserSettingInfo.Pace)
    {
    case STATUS_OFF:           header.Pace="OFF";break;
    case STATUS_ON:            header.Pace="ON";break;
    default:                   header.Pace="unknow";
    };
    // Data.RecSetting.SystemSettingInfo.Demo=STATUS_OFF;
    switch(Data.RecSetting.UserSettingInfo.Demo)
    {
    case STATUS_OFF:           header.Demo="";break;
    case STATUS_ON:            header.Demo="Demo ON";break;
    default:                   header.Demo="";
    };
    // Data.RecSetting.TypePower=TYPE_POWER_AC;
    switch(Data.RecSetting.SystemSettingInfo.PowerType)
    {
    case TYPE_POWER_AC:           header.Power="AC";break;
    case TYPE_POWER_BATTERY:      header.Power="Batt";break;
    default:                   header.Power="Unknow";
    };
    switch( Data.RecSetting.UserSettingInfo.Measurment)
       {
       case MEAS_DISABLE:           header.Measurment="OFF";break;
       case MEAS_GLOBAL:            header.Measurment="Enable(Global)";break;
       case MEAS_DETAILS:           header.Measurment="Enable(Details)";break;
       default:                     header.Measurment="Unknown";
       };
    header.empty="                              ";
     header.Dash="--------------------";

    //Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()="SAADAT";
    if(Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="SAADAT" || Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="SAADAT[M]")
    {
        header.company=Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()+"(DENA 1210)";
    }
    else if(Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="DAHIAN")
    {
        header.company=Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()+"(YASHAM 1260)";
    }
    else if(Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="TRIONARA")
    {
        header.company=Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()+"(KARDIO 1210)";
    }
    else if(Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="URUK")
    {
        header.company=Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()+"(EM 1210)";
    }
    else if(Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="INKAMED")
    {
        header.company=Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()+"(SADEWA)";
    }
    else if(Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="NONE")
    {
        header.company=Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()+"(NONE)";
    }
    else
    {
        header.version=Data.RecSetting.Aboutinfo.MainSoftVersion+"/"+rec_version;
    }

    header.version=Data.RecSetting.Aboutinfo.MainSoftVersion+"/"+rec_version;

    switch( Data.RecSetting.UserSettingInfo.SmartRecord)
      {
      case STATUS_OFF:           header.rec_model="OFF";break;
      case STATUS_ON:            header.rec_model="ON";break;
      default:                     header.rec_model="Unknown";
      };
    switch( Data.RecSetting.SystemSettingInfo.NetworkSetting.Pacs)
       {
       case STATUS_OFF:           header.PACS="OFF";break;
       case STATUS_ON:            header.PACS="ON";break;
       default:                     header.PACS="Unknown";
       };
    switch( Data.RecSetting.UserSettingInfo.Save)
       {
       case DISABLE:           header.save="OFF";break;
       case ENABLE:            header.save="ON";break;
       default:                     header.save="Unknown";
       };
    // header.version="0.0.1";
//    info[47]=(header.empty);STATUS_ON
//    info[46]=(header.empty);
//    info[45]=(header.empty);
//    info[44].append("Date:"+header.date+"   Time:"+header.time);
//    info[43]=(header.empty);
//    info[42]=("Rec Type:"+header.rec_status+ header.rec_type);
//    info[41]=(header.empty);
//    info[40]=("Heart Rate(HR): "+header.heart_rate+" bpm");
//    info[39]=(header.empty);
//    if(Data.RecSetting.UserSettingInfo.Demo==STATUS_OFF)
//    {
//        info[38]=("Name: "+header.name);
//        info[37]=(header.empty);
//        info[36]=("ID: "+header.patient_id);
//        info[35]=(header.empty);
//        info[34]=("Gender: "+header.gender);
//        info[33]=(header.empty);
//        info[32]=("Weight: "+header.weight+" "+header.weightUNIT);
//        info[31]=(header.empty);
//        info[30]=("Height: "+header.height+" "+header.heightUNIT);
//        info[29]=(header.empty);
//        info[28]=("Age: "+header.age+" "+header.ageUNIT);
//        info[27]=(header.empty);
//        info[26]=("Blood Type: "+header.blood_type);STATUS_ON
//        info[25]=(header.empty);
//        info[24]=("Phys.name: "+header.physician_name);
//        info[23]=(header.empty);
//        info[22]=("Hosp/Ward: "+header.hospital_ward);
//        info[21]=(header.empty);
//    }
//    else
//    {
//        info[38]=("Name: DEMO");
//        info[37]=(header.empty);
//        info[36]=("ID: DEMO");
//        info[35]=(header.empty);
//        info[34]=("Gender: *");
//        info[33]=(header.empty);
//        info[32]=("Weight: *");
//        info[31]=(header.empty);
//        info[30]=("Height: *");
//        info[29]=(header.empty);
//        info[28]=("Age: *");
//        info[27]=(header.empty);
//        info[26]=("Blood Type: *");
//        info[25]=(header.empty);
//        info[24]=("Phys.name: *");
//        info[23]=(header.empty);
//        info[22]=("Hosp/Ward: *");
//        info[21]=(header.empty);
//    }



//    info[20]=("Gain: "+header.gain+" mm/mv");
//    info[19]=(header.empty);
//    info[18]=("Filter: "+header.filterdrift+header.filterlowpass+header.filterHUM+header.filterEMG);
//    info[17]=(header.empty);
//    info[16]=("Speed: "+header.speed+" mm/s");
//    info[15]=(header.empty);
//    if(Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM_1 &&Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM_2&&Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM_3)info[14]=("Rec Time: "+header.rec_time+" Sec");
//    else info[14]=("RHYTHM Time: "+header.rhythm_time+" Sec");
//    info[13]=(header.empty);
//    if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_1|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_1)
//    {
//    info[12]=("Rhythm Lead: "+header.rhythm_lead_1);
//    }
//    else if( Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_2||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_2 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_2|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_2 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_2)
//    {
//     info[12]=("Rhythm Lead: "+header.rhythm_lead_1+" - " + header.rhythm_lead_2);
//    }
//    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_3|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_3 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_3|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_3 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_3)
//    {
//     info[12]=("Rhythm Lead: "+header.rhythm_lead_1+" - " + header.rhythm_lead_2+" - " + header.rhythm_lead_3);
//    }
//    else if( Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6  || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_12 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_12)
//    {
//     info[12]=("Rhythm Lead: ---");
//    }
//    else
//    {
//      info[12]=("Rhythm Lead: "+header.rhythm_lead_1);
//    }
//    info[11]=(header.empty);
//    info[10]=("Rec Mode: "+header.rec_mod);
//    info[9]=(header.empty);
//    info[8]=("Pace: "+header.Pace);
//    info[7]=(header.empty);
//    info[6]=("Power: "+header.Power);
//    info[5]=(header.empty);
//    info[4]=("Co/Model: "+header.company);
//    info[3]=(header.empty);
//    info[2]=("Version: "+header.version);
//    info[1]=(header.empty);
//    info[0]=(header.empty);

//    info[47]=(header.empty);
//    info[46]=(header.empty);
//    info[45]=(header.empty);
//    info[44].append("Date:"+header.date+"   Time:"+header.time);
//    info[43]=(header.empty);
//    info[42]=("Rec Type:"+header.rec_status+ header.rec_type);
//    info[41]=(header.empty);
//    info[40]=("Heart Rate(HR): "+header.heart_rate+" bpm");
//    info[39]=(header.empty);
//    if(Data.RecSetting.UserSettingInfo.Demo==STATUS_OFF)
//    {
//        info[38]=("Name: "+header.name);
//        info[37]=(header.empty);
//        info[36]=("ID: "+header.patient_id);
//        info[35]=(header.empty);
//        info[34]=("Gender: "+header.gender);
//        info[33]=(header.empty);
//        info[32]=("Weight: "+header.weight+" "+header.weightUNIT);
//        info[31]=(header.empty);
//        info[30]=("Height: "+header.height+" "+header.heightUNIT);
//        info[29]=(header.empty);
//        info[28]=("Age: "+header.age+" "+header.ageUNIT);
//        info[27]=(header.empty);
//        info[26]=("Blood Type: "+header.blood_type);
//        info[25]=(header.empty);
//        info[24]=("Phys.name: "+header.physician_name);
//        info[23]=(header.empty);
//        info[22]=("Hosp/Ward: "+header.hospital_ward);
//        info[21]=(header.empty);
//    }
//    else
//    {
//        info[38]=("Name: DEMO");
//        info[37]=(header.empty);
//        info[36]=("ID: DEMO");
//        info[35]=(header.empty);
//        info[34]=("Gender: *");
//        info[33]=(header.empty);
//        info[32]=("Weight: *");
//        info[31]=(header.empty);
//        info[30]=("Height: *");
//        info[29]=(header.empty);
//        info[28]=("Age: *");
//        info[27]=(header.empty);
//        info[26]=("Blood Type: *");
//        info[25]=(header.empty);
//        info[24]=("Phys.name: *");
//        info[23]=(header.empty);
//        info[22]=("Hosp/Ward: *");
//        info[21]=(header.empty);
//    }



//    info[20]=("Gain: "+header.gain+" mm/mv");
//    info[19]=(header.empty);
//    info[18]=("Filter: "+header.filterdrift+header.filterlowpass+header.filterHUM+header.filterEMG);
//    info[17]=(header.empty);
//    info[16]=("Speed: "+header.speed+" mm/s");
//    info[15]=(header.empty);
//    if(Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM_1 &&Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM_2&&Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM_3)info[14]=("Rec Time: "+header.rec_time+" Sec");
//    else info[14]=("RHYTHM Time: "+header.rhythm_time+" Sec");
//    info[13]=(header.empty);
//    if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_1|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_1)
//    {
//    info[12]=("Rhythm Lead: "+header.rhythm_lead_1);
//    }
//    else if( Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_2||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_2 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_2|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_2 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_2)
//    {
//     info[12]=("Rhythm Lead: "+header.rhythm_lead_1+" - " + header.rhythm_lead_2);
//    }
//    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_3|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_3 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_3|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_3 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_3)
//    {
//     info[12]=("Rhythm Lead: "+header.rhythm_lead_1+" - " + header.rhythm_lead_2+" - " + header.rhythm_lead_3);
//    }
//    else if( Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6  || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_12 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_12)
//    {
//     info[12]=("Rhythm Lead: ---");
//    }
//    else
//    {
//      info[12]=("Rhythm Lead: "+header.rhythm_lead_1);
//    }
//    info[11]=(header.empty);
//    info[10]=("Rec Mode: "+header.rec_mod);
//    info[9]=(header.empty);
//    info[8]=("Pace: "+header.Pace);
//    info[7]=(header.empty);
//    info[6]=("Power: "+header.Power);
//    info[5]=(header.empty);
//    info[4]=("Co/Model: "+header.company);
//    info[3]=(header.empty);
//    info[2]=("Version: "+header.version);
//    info[1]=(header.empty);
//    info[0]=(header.empty);












    info[47].append("Date:"+header.date+"   Time:"+header.time);
    info[46]=(header.empty);
    info[45]=(header.empty);
    info[44]=("System Settings");
    info[43]=(header.Dash);
    info[42]=("Rec Mode:"+header.rec_status+ header.rec_type);
  //  info[41]=("Rec Mode: "+header.rec_mod);
    if(Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM_1 &&Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM_2&&Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM_3)info[41]=("Rec Time: "+header.rec_time+" Sec");
    else info[41]=("Rhythm Time: "+header.rhythm_time+" Sec");
   if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_1|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_2|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_2) header.lead_mode="Rhythm Lead: ";
   else header.lead_mode="Long Lead: ";
    if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_1|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_1)
    {
    info[40]=( header.lead_mode+header.rhythm_lead_1);
    }
    else if( Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_2||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_2 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_2|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_2 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_2)
    {
     info[40]=( header.lead_mode+header.rhythm_lead_1+" - " + header.rhythm_lead_2);
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_3|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_3 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_3|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_3 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_3)
    {
     info[40]=( header.lead_mode+header.rhythm_lead_1+" - " + header.rhythm_lead_2+" - " + header.rhythm_lead_3);
    }
    else if( Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6  || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_12 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_12)
    {
     info[40]=( header.lead_mode+"---");
    }
    else
    {
      info[40]=("Rhythm Lead: "+header.rhythm_lead_1);
    }
    info[39]=("Speed: "+header.speed+" mm/s");
    info[38]=("Gain: "+header.gain+" mm/mv");
    if(No_filter<4){info[37]=("Filter: "+header.filterdrift+header.filterlowpass+header.filterHUM+header.filterEMG);}
    else{info[37]="Filter: OFF";}
     info[36]=("Pace: "+header.Pace);
    info[35]=("Measurement: "+header.Measurment);
    info[34]=("Power: "+header.Power);
    info[33]=("PACS: "+header.PACS);
    info[32]=("Smart Record: "+header.rec_model);
    info[31]=("Save: "+header.save);
    info[30]=(header.empty);
    info[29]=("Patient Information");
    info[28]=(header.Dash);
    info[27]=("Heart Rate(HR): "+header.heart_rate+" bpm");
    info[26]=("Name: "+header.name);
    info[25]=("ID: "+header.patient_id);
    info[24]=("Gender: "+header.gender);
    info[23]=("Weight: "+header.weight+" "+header.weightUNIT);
    info[22]=("Height: "+header.height+" "+header.heightUNIT);
    info[21]=("Age: "+header.age+" "+header.ageUNIT);
    info[20]=("Blood Type: "+header.blood_type);
    info[19]=("Phys.name: "+header.physician_name);
    info[18]=("Hosp/Ward: "+header.hospital_ward);
    info[17]=(header.empty);
    info[16]=(header.empty);
    info[15]=(header.empty);
    info[14]=(header.empty);
    info[13]=(header.empty);
    info[12]=(header.empty);
    info[11]=(header.empty);
    info[10]=(header.empty);
    info[9]=(header.empty);
    info[8]=(header.empty);
    info[7]=(header.empty);
    info[6]=(header.empty);
    info[5]=("Device Information");
    info[4]=(header.Dash);
    info[3]=("Co.(Model): "+header.company);
    info[2]=("Version: "+header.version);
    info[1]=(header.empty);
    info[0]=(header.empty);

    //   info[46].append("Date:"+header.date+"   Time:"+header.time);
    //   info[45]=("Rec Type:"+header.rec_status+ header.rec_type);
    //   info[44]=("Heart Rate(HR): "+header.heart_rate+" bpm");



    //       info[43]=("Name: DEMO");
    //       info[42]=("ID: DEMO");
    //       info[41]=("Gender: *");
    //       info[40]=("Weight: *");
    //       info[39]=("Height: *");
    //       info[38]=("Age: *");
    //       info[37]=("Blood Type: *");
    //       info[36]=("Phys.name: *");
    //       info[35]=("Hosp/Ward: *");




    //   info[34]=("Gain: "+header.gain+" mm/mv");
    //   info[33]=("Filter: "+header.filterdrift+header.filterlowpass+header.filterHUM+header.filterEMG);
    //   info[32]=("Speed: "+header.speed+" mm/s");
    //   if(Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM)info[31]=("Rec Time: "+header.rec_time+" Sec");
    //   else info[31]=("RHYTHM Time: "+header.rhythm_time+" Sec");
    //   info[30]=("Rhythm Lead: "+header.rhythm_lead);
    //   info[29]=("Rec Mode: "+header.rec_mod);
    //   info[28]=("Pace: "+header.Pace);
    //   info[27]=("Power: "+header.Power);
    //   info[26]=("Co/Model: "+header.company);
    //   info[25]=("Version: "+header.version);
    //   info[24]=(header.empty);

    //tem1.append("                        ");

tem1.append(0x02);
    tem1.append("                                                ");

    for(int x=0;x<33;x++)
    {

        for(int i=0;i<48;i++)
        {

            if(info[i][x]!=NULL) tem1.append(info[i][x] );
            else tem1.append(0x20);
        }
    }
tem1.append(0x03);
    temp=tem1.toLatin1();
    return temp;
}
QByteArray Recorder::print_measurement()
{
   QString info[48];
   QByteArray temp=0;
   QString tem1=NULL;
   struct measurment_ST measurment;
   quint16 paper_length = 50;
   quint16 line_counter = 47 ;
   quint16  Interp_Max_Size = 0 ;
   for(quint8 i=0;i<12;i++)
   {
       if(Data.MeasData.Arrhythmy_Report[i].size()>Interp_Max_Size)
           Interp_Max_Size = Data.MeasData.Arrhythmy_Report[i].size();
   }

   measurment.Daash = "-";
   measurment.header_2 ="               Global  I       II      III     aVR     aVL     aVF     V1      V2      V3      V4      V5      V6   ";

   if(MEAS_SAADAT == Data.RecSetting.UserSettingInfo.MeasSource) //Saadat meas
   {

       measurment.header_1="Measurement Results (Unconfirmed):";

       //measurment.header_2 ="       P     QRS   PR    QT    QTc   ST    P_Amp Q_Amp R_Amp S_Amp T_Amp Q_Dur R_Dur S_Dur Pattern";
       //measurment.header_2 ="               Global    I       II      III     aVR     aVL     aVF     V1      V2      V3      V4      V5      V6   ";
       measurment.unit     ="Unit   (ms)  (ms)  (ms)  (ms)  (ms)  (uV)  (uV)  (uV)  (uV)  (uV)  (uV)  (ms)  (ms)  (ms)  ";

       for(quint8 i=0;i<=ECG_LEAD_AVF;i++)
       {
           if(Data.MeasData.PDur_Lead[i]==-1) measurment.P[i] = "--" ;
           else measurment.P[i]=QString::number(Data.MeasData.PDur_Lead[i]);
           if(Data.MeasData.PRInt_Lead[i]==-1) measurment.PR[i] = "--" ;
           else measurment.PR[i]=QString::number(Data.MeasData.PRInt_Lead[i]);
           if(Data.MeasData.QRSDur_Lead[i]==-1) measurment.QRS[i] = "--" ;
           else measurment.QRS[i]=QString::number(Data.MeasData.QRSDur_Lead[i]);
           if(Data.MeasData.QTInt_Lead[i]==-1) measurment.QT[i] = "--" ;
           else measurment.QT[i]=QString::number(Data.MeasData.QTInt_Lead[i]);
           if(Data.MeasData.QTcInt_Lead[i]==-1) measurment.QTc[i] = "--" ;
           else measurment.QTc[i]=QString::number(Data.MeasData.QTcInt_Lead[i]);

           if(Data.MeasData.ST[i]==-9999) measurment.ST[i] = "--" ;
           else measurment.ST[i]=QString::number(Data.MeasData.ST[i]);

           if(Data.MeasData.PAmplitude[i]==-9999) measurment.P_Amp[i] = "--" ;
           else measurment.P_Amp[i] = QString::number(Data.MeasData.PAmplitude[i]);
           if(Data.MeasData.QAmplitude[i]==-9999) measurment.Q_Amp[i] = "--" ;
           else measurment.Q_Amp[i] = QString::number(Data.MeasData.QAmplitude[i]);
           if(Data.MeasData.RAmplitude[i]==-9999) measurment.R_Amp[i] = "--" ;
           else measurment.R_Amp[i] = QString::number(Data.MeasData.RAmplitude[i]);
           if(Data.MeasData.SAmplitude[i]==-9999) measurment.S_Amp[i] = "--" ;
           else measurment.S_Amp[i] = QString::number(Data.MeasData.SAmplitude[i]);
           if(Data.MeasData.TAmplitude[i]==-9999) measurment.T_Amp[i] = "--" ;
           else measurment.T_Amp[i] = QString::number(Data.MeasData.TAmplitude[i]);
           if(Data.MeasData.R1Amplitude[i]==-9999) measurment.R1_Amp[i] = "--" ;
           else measurment.R1_Amp[i] = QString::number(Data.MeasData.R1Amplitude[i]);
           if(Data.MeasData.S1Amplitude[i]==-9999) measurment.S1_Amp[i] = "--" ;
           else measurment.S1_Amp[i] = QString::number(Data.MeasData.S1Amplitude[i]);

           if(Data.MeasData.QDuration[i]==-9999) measurment.Q_Dur[i] = "--" ;
           else measurment.Q_Dur[i] = QString::number(Data.MeasData.QDuration[i]);
           if(Data.MeasData.RDuration[i]==-9999) measurment.R_Dur[i] = "--" ;
           else measurment.R_Dur[i] = QString::number(Data.MeasData.RDuration[i]);
           if(Data.MeasData.SDuration[i]==-9999) measurment.S_Dur[i] = "--" ;
           else measurment.S_Dur[i] = QString::number(Data.MeasData.SDuration[i]);
           if(Data.MeasData.R1Duration[i]==-9999) measurment.R1_Dur[i] = "--" ;
           else measurment.R1_Dur[i] = QString::number(Data.MeasData.R1Duration[i]);
           if(Data.MeasData.S1Duration[i]==-9999) measurment.S1_Dur[i] = "--" ;
           else measurment.S1_Dur[i] = QString::number(Data.MeasData.S1Duration[i]);
       }

       if(Data.MeasData.Global_PDur==-1) measurment.P_Global = "--" ;
       else measurment.P_Global=QString::number(Data.MeasData.Global_PDur);
       if(Data.MeasData.Global_PRInt==-1) measurment.PR_Global = "--" ;
       else measurment.PR_Global=QString::number(Data.MeasData.Global_PRInt);
       if(Data.MeasData.Global_QRSDur==-1) measurment.QRS_Global = "--" ;
       else measurment.QRS_Global=QString::number(Data.MeasData.Global_QRSDur);
       if(Data.MeasData.Global_QTInt==-1) measurment.QT_Global = "--" ;
       else measurment.QT_Global=QString::number(Data.MeasData.Global_QTInt);
       if(Data.MeasData.Global_QTcInt==-1) measurment.QTc_Global = "--" ;
       else measurment.QTc_Global=QString::number(Data.MeasData.Global_QTcInt);
       if(Data.MeasData.RRInt==-1) measurment.RR_Global = "--" ;
       else measurment.RR_Global=QString::number(Data.MeasData.RRInt);

       if(Data.MeasData.HeartRate==-1) measurment.HeartRate = "--" ;
       else measurment.HeartRate=QString::number(Data.MeasData.HeartRate);

       if(Data.MeasData.PAxis==-1000) measurment.PAxis = "--" ;
       else measurment.PAxis = QString::number(Data.MeasData.PAxis) ;
       if(Data.MeasData.QRSAxis==-1000) measurment.QRSAxis = "--" ;
       else measurment.QRSAxis = QString::number(Data.MeasData.QRSAxis) ;
       if(Data.MeasData.TAxis==-1000) measurment.TAxis = "--" ;
       else measurment.TAxis = QString::number(Data.MeasData.TAxis) ;

       measurment.header_interpretation="Interpretation Results (Unconfirmed):";
       measurment.line1_interpretation=Data.MeasData.Arrhythmy_Report[0];
       measurment.line2_interpretation=Data.MeasData.Arrhythmy_Report[1];
       measurment.line3_interpretation=Data.MeasData.Arrhythmy_Report[2];
       measurment.line4_interpretation=Data.MeasData.Arrhythmy_Report[3];
       measurment.line5_interpretation=Data.MeasData.Arrhythmy_Report[4];
       measurment.line6_interpretation=Data.MeasData.Arrhythmy_Report[5];
       if(Data.MeasData.HUM_5060==0) measurment.HUM_5060 = "OFF" ;
       if(Data.MeasData.HUM_5060==1) measurment.HUM_5060 = "50" ;
       if(Data.MeasData.HUM_5060==2) measurment.HUM_5060 = "60" ;

        if(Data.MeasData.FaultMessage == NO_MEAS_ERROR)
        {
            if(MEAS_DETAILS == Data.RecSetting.UserSettingInfo.Measurment)
            {
                info[line_counter--]=(measurment.header_1);
                info[line_counter--]=(measurment.header_2);
                info[line_counter--]=("P dur    (ms) "+measurment.P_Global.leftJustified(8,' ')      +measurment.P[ECG_LEAD_I].leftJustified(8,' ')+measurment.P[ECG_LEAD_II].leftJustified(8,' ')+measurment.P[ECG_LEAD_III].leftJustified(8,' ')+measurment.P[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.P[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.P[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.P[ECG_LEAD_V1].leftJustified(8,' ')+measurment.P[ECG_LEAD_V2].leftJustified(8,' ')+measurment.P[ECG_LEAD_V3].leftJustified(8,' ')+measurment.P[ECG_LEAD_V4].leftJustified(8,' ')+measurment.P[ECG_LEAD_V5].leftJustified(8,' ')+measurment.P[ECG_LEAD_V6].leftJustified(8,' '));
                info[line_counter--]=("QRS dur  (ms) "+measurment.QRS_Global.leftJustified(8,' ')    +measurment.QRS[ECG_LEAD_I].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_II].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_III].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_V1].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_V2].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_V3].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_V4].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_V5].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_V6].leftJustified(8,' '));
                info[line_counter--]=("PR int   (ms) "+measurment.PR_Global.leftJustified(8,' ')     +measurment.PR[ECG_LEAD_I].leftJustified(8,' ')+measurment.PR[ECG_LEAD_II].leftJustified(8,' ')+measurment.PR[ECG_LEAD_III].leftJustified(8,' ')+measurment.PR[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.PR[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.PR[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.PR[ECG_LEAD_V1].leftJustified(8,' ')+measurment.PR[ECG_LEAD_V2].leftJustified(8,' ')+measurment.PR[ECG_LEAD_V3].leftJustified(8,' ')+measurment.PR[ECG_LEAD_V4].leftJustified(8,' ')+measurment.PR[ECG_LEAD_V5].leftJustified(8,' ')+measurment.PR[ECG_LEAD_V6].leftJustified(8,' '));
                info[line_counter--]=("QT int   (ms) "+measurment.QT_Global.leftJustified(8,' ')     +measurment.QT[ECG_LEAD_I].leftJustified(8,' ')+measurment.QT[ECG_LEAD_II].leftJustified(8,' ')+measurment.QT[ECG_LEAD_III].leftJustified(8,' ')+measurment.QT[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.QT[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.QT[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.QT[ECG_LEAD_V1].leftJustified(8,' ')+measurment.QT[ECG_LEAD_V2].leftJustified(8,' ')+measurment.QT[ECG_LEAD_V3].leftJustified(8,' ')+measurment.QT[ECG_LEAD_V4].leftJustified(8,' ')+measurment.QT[ECG_LEAD_V5].leftJustified(8,' ')+measurment.QT[ECG_LEAD_V6].leftJustified(8,' '));
                info[line_counter--]=("QTc int  (ms) "+measurment.QTc_Global.leftJustified(8,' ')    +measurment.QTc[ECG_LEAD_I].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_II].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_III].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_V1].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_V2].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_V3].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_V4].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_V5].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_V6].leftJustified(8,' '));
                info[line_counter--]=("ST amp   (uV)         "                                       +measurment.ST[ECG_LEAD_I].leftJustified(8,' ')+measurment.ST[ECG_LEAD_II].leftJustified(8,' ')+measurment.ST[ECG_LEAD_III].leftJustified(8,' ')+measurment.ST[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.ST[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.ST[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.ST[ECG_LEAD_V1].leftJustified(8,' ')+measurment.ST[ECG_LEAD_V2].leftJustified(8,' ')+measurment.ST[ECG_LEAD_V3].leftJustified(8,' ')+measurment.ST[ECG_LEAD_V4].leftJustified(8,' ')+measurment.ST[ECG_LEAD_V5].leftJustified(8,' ')+measurment.ST[ECG_LEAD_V6].leftJustified(8,' '));
                info[line_counter--]=("P amp    (uV)         "                                       +measurment.P_Amp[ECG_LEAD_I].leftJustified(8,' ')+measurment.P_Amp[ECG_LEAD_II].leftJustified(8,' ')+measurment.P_Amp[ECG_LEAD_III].leftJustified(8,' ')+measurment.P_Amp[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.P_Amp[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.P_Amp[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.P_Amp[ECG_LEAD_V1].leftJustified(8,' ')+measurment.P_Amp[ECG_LEAD_V2].leftJustified(8,' ')+measurment.P_Amp[ECG_LEAD_V3].leftJustified(8,' ')+measurment.P_Amp[ECG_LEAD_V4].leftJustified(8,' ')+measurment.P_Amp[ECG_LEAD_V5].leftJustified(8,' ')+measurment.P_Amp[ECG_LEAD_V6].leftJustified(8,' '));
                info[line_counter--]=("Q amp    (uV)         "                                       +measurment.Q_Amp[ECG_LEAD_I].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_II].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_III].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_V1].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_V2].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_V3].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_V4].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_V5].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_V6].leftJustified(8,' '));
                info[line_counter--]=("R amp    (uV)         "                                       +measurment.R_Amp[ECG_LEAD_I].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_II].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_III].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_V1].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_V2].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_V3].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_V4].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_V5].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_V6].leftJustified(8,' '));
                info[line_counter--]=("S amp    (uV)         "                                       +measurment.S_Amp[ECG_LEAD_I].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_II].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_III].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_V1].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_V2].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_V3].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_V4].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_V5].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_V6].leftJustified(8,' '));
                info[line_counter--]=("T amp    (uV)         "                                       +measurment.T_Amp[ECG_LEAD_I].leftJustified(8,' ')+measurment.T_Amp[ECG_LEAD_II].leftJustified(8,' ')+measurment.T_Amp[ECG_LEAD_III].leftJustified(8,' ')+measurment.T_Amp[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.T_Amp[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.T_Amp[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.T_Amp[ECG_LEAD_V1].leftJustified(8,' ')+measurment.T_Amp[ECG_LEAD_V2].leftJustified(8,' ')+measurment.T_Amp[ECG_LEAD_V3].leftJustified(8,' ')+measurment.T_Amp[ECG_LEAD_V4].leftJustified(8,' ')+measurment.T_Amp[ECG_LEAD_V5].leftJustified(8,' ')+measurment.T_Amp[ECG_LEAD_V6].leftJustified(8,' '));
                info[line_counter--]=("Q dur    (ms)         "                                       +measurment.Q_Dur[ECG_LEAD_I].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_II].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_III].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_V1].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_V2].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_V3].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_V4].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_V5].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_V6].leftJustified(8,' '));
                info[line_counter--]=("R dur    (ms)         "                                       +measurment.R_Dur[ECG_LEAD_I].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_II].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_III].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_V1].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_V2].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_V3].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_V4].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_V5].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_V6].leftJustified(8,' '));
                info[line_counter--]=("S dur    (ms)         "                                       +measurment.S_Dur[ECG_LEAD_I].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_II].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_III].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_V1].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_V2].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_V3].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_V4].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_V5].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_V6].leftJustified(8,' '));
                info[line_counter--]=("QRS Pattern           "                                       +Data.MeasData.Pattern_STRINGS[ECG_LEAD_I].leftJustified(8,' ')+Data.MeasData.Pattern_STRINGS[ECG_LEAD_II].leftJustified(8,' ')+Data.MeasData.Pattern_STRINGS[ECG_LEAD_III].leftJustified(8,' ')+Data.MeasData.Pattern_STRINGS[ECG_LEAD_AVR].leftJustified(8,' ')+Data.MeasData.Pattern_STRINGS[ECG_LEAD_AVL].leftJustified(8,' ')+Data.MeasData.Pattern_STRINGS[ECG_LEAD_AVF].leftJustified(8,' ')+Data.MeasData.Pattern_STRINGS[ECG_LEAD_V1].leftJustified(8,' ')+Data.MeasData.Pattern_STRINGS[ECG_LEAD_V2].leftJustified(8,' ')+Data.MeasData.Pattern_STRINGS[ECG_LEAD_V3].leftJustified(8,' ')+Data.MeasData.Pattern_STRINGS[ECG_LEAD_V4].leftJustified(8,' ')+Data.MeasData.Pattern_STRINGS[ECG_LEAD_V5].leftJustified(8,' ')+Data.MeasData.Pattern_STRINGS[ECG_LEAD_V6].leftJustified(8,' '));
                info[line_counter--]=("Axis (P/QRS/T): "+measurment.PAxis+"/"+measurment.QRSAxis+"/"+measurment.TAxis+" degree"+"      "  "RR Interval: "+ measurment.RR_Global+" (ms)" /*+ "      HUM:"+measurment.HUM_5060*/);
                info[line_counter--]=(measurment.Daash.leftJustified(120,'-'));
                info[line_counter--]=(measurment.header_interpretation);
                info[line_counter--]=(measurment.line1_interpretation);
                info[line_counter--]=(measurment.line2_interpretation);
                info[line_counter--]=(measurment.line3_interpretation);
                info[line_counter--]=(measurment.line4_interpretation);
                info[line_counter--]=(measurment.line5_interpretation);
                info[line_counter--]=(measurment.line6_interpretation);


tem1.append(0x02);
                for(int x=0;x<145;x++)
                {

                   for(int i=0;i<48;i++)
                   {

                       if(info[i][x]!=NULL) tem1.append(info[i][x] );
                       else tem1.append(0x20);

                   }
                }
                tem1.append(0x03);
            }
            else if(MEAS_GLOBAL == Data.RecSetting.UserSettingInfo.Measurment)
            {
                paper_length = 60;
                if(Interp_Max_Size + 25 > paper_length)     paper_length = Interp_Max_Size + 25;

                info[line_counter--]=(measurment.header_1);
                info[line_counter--]=("P Duration:   "+ measurment.P_Global.leftJustified(5,' ')    +" (ms)");
                info[line_counter--]=("PR Interval:  "+ measurment.PR_Global.leftJustified(5,' ')   +" (ms)");
                info[line_counter--]=("QRS Duration: "+ measurment.QRS_Global.leftJustified(5,' ')  +" (ms)");
                info[line_counter--]=("RR Interval:  "+ measurment.RR_Global.leftJustified(5,' ')   +" (ms)");
                info[line_counter--]=("QT Interval:  "+ measurment.QT_Global.leftJustified(5,' ')   +" (ms)");
                info[line_counter--]=("QTc Interval: "+ measurment.QTc_Global.leftJustified(5,' ')  +" (ms)");
                info[line_counter--]=("Axis (P/QRS/T): "+measurment.PAxis+"/"+measurment.QRSAxis+"/"+measurment.TAxis+" degree");
                info[line_counter--]=(measurment.Daash.leftJustified(paper_length-25,'-'));
                info[line_counter--]=(measurment.header_interpretation);
                info[line_counter--]=(measurment.line1_interpretation);
                info[line_counter--]=(measurment.line2_interpretation);
                info[line_counter--]=(measurment.line3_interpretation);
                info[line_counter--]=(measurment.line4_interpretation);
                info[line_counter--]=(measurment.line5_interpretation);
                info[line_counter--]=(measurment.line6_interpretation);
                //info[6] =("HUM:"+measurment.HUM_5060);
tem1.append(0x02);

                for(int x=0;x<paper_length;x++)
                {

                    for(int i=0;i<48;i++)
                    {

                        if(info[i][x]!=NULL) tem1.append(info[i][x] );
                        else tem1.append(0x20);

                    }
                }
                tem1.append(0x03);
            }
        }
        else
        {
            info[line_counter--]=("************************************");
            info[line_counter--]=("Measurement Error:         ");
            info[line_counter--]=(Data.MeasData.Fail_STRINGS);
            info[line_counter--]=("************************************");
            //info[17] =("HUM:"+measurment.HUM_5060);
            tem1.append(0x02);
            for(int x=0;x<50;x++)
            {

                for(int i=0;i<48;i++)
                {

                    if(info[i][x]!=NULL) tem1.append(info[i][x] );
                    else tem1.append(0x20);

                }
            }
            tem1.append(0x03);
        }
    }
   else if(MEAS_GLASGOW == Data.RecSetting.UserSettingInfo.MeasSource) //Glasgow
   {
       #if defined(Q_PROCESSOR_ARM) //Q_PROCESSOR_X86

       measurment.header_1="Glasgow Measurement Results (Unconfirmed):";
       //measurment.header_2 ="       Pd    QRSd  Td    STd   PR    QT    QTc   Qd    Rd    Sd    R'd   S'd   P+a   P-a   Qa    Ra    Sa    R'a   S'a   P2Pa  T+a   T-a   STa   P Area   QRS Area T Area";
       //measurment.header_2 ="               Global    I       II      III     aVR     aVL     aVF     V1      V2      V3      V4      V5      V6   ";
       //measurment.unit     ="Unit   (ms)  (ms)  (ms)  (ms)  (ms)  (ms)  (ms)  (ms)  (ms)  (ms)  (ms)  (ms)  (uV)  (uV)  (uV)  (uV)  (uV)  (uV)  (uV)  (uV)  (uV)  (uV)  (uV)       (mV x ms x 50)     ";

       for(quint8 i=0;i<=ECG_LEAD_AVF;i++)
       {
           if(Data.MeasData.PDur_Lead[i]==Glasgow_Fail_Value) measurment.P[i] = "--" ;
           else measurment.P[i]=QString::number(Data.MeasData.PDur_Lead[i]);
           if(Data.MeasData.QDuration[i]==Glasgow_Fail_Value) measurment.Q_Dur[i] = "--" ;
           else measurment.Q_Dur[i] = QString::number(Data.MeasData.QDuration[i]);
           if(Data.MeasData.RDuration[i]==Glasgow_Fail_Value) measurment.R_Dur[i] = "--" ;
           else measurment.R_Dur[i] = QString::number(Data.MeasData.RDuration[i]);
           if(Data.MeasData.SDuration[i]==Glasgow_Fail_Value) measurment.S_Dur[i] = "--" ;
           else measurment.S_Dur[i] = QString::number(Data.MeasData.SDuration[i]);
           if(Data.MeasData.R1Duration[i]==Glasgow_Fail_Value) measurment.R1_Dur[i] = "--" ;
           else measurment.R1_Dur[i] = QString::number(Data.MeasData.R1Duration[i]);
           if(Data.MeasData.S1Duration[i]==Glasgow_Fail_Value) measurment.S1_Dur[i] = "--" ;
           else measurment.S1_Dur[i] = QString::number(Data.MeasData.S1Duration[i]);
           if(Data.MeasData.QRSDur_Lead[i]==Glasgow_Fail_Value) measurment.QRS[i] = "--" ;
           else measurment.QRS[i]=QString::number(Data.MeasData.QRSDur_Lead[i]);
           if(Data.MeasData.TDuration[i]==Glasgow_Fail_Value) measurment.T_Dur[i] = "--" ;
           else measurment.T_Dur[i] = QString::number(Data.MeasData.TDuration[i]);
           if(Data.MeasData.STDuration[i]==Glasgow_Fail_Value) measurment.ST_Dur[i] = "--" ;
           else measurment.ST_Dur[i] = QString::number(Data.MeasData.STDuration[i]);
           if(Data.MeasData.PRInt_Lead[i]==Glasgow_Fail_Value) measurment.PR[i] = "--" ;
           else measurment.PR[i]=QString::number(Data.MeasData.PRInt_Lead[i]);
           if(Data.MeasData.QTInt_Lead[i]==Glasgow_Fail_Value) measurment.QT[i] = "--" ;
           else measurment.QT[i]=QString::number(Data.MeasData.QTInt_Lead[i]);
           if(Data.MeasData.QTcInt_Lead[i]==Glasgow_Fail_Value) measurment.QTc[i] = "--" ;
           else measurment.QTc[i]=QString::number(Data.MeasData.QTcInt_Lead[i]);



           if(Data.MeasData.PPosAmplitude[i]==Glasgow_Fail_Value) measurment.P_Pos_Amp[i] = "--" ;
           else measurment.P_Pos_Amp[i] = QString::number(Data.MeasData.PPosAmplitude[i]);
           if(Data.MeasData.PNegAmplitude[i]==Glasgow_Fail_Value) measurment.P_Neg_Amp[i] = "--" ;
           else measurment.P_Neg_Amp[i] = QString::number(Data.MeasData.PNegAmplitude[i]);
           if(Data.MeasData.QAmplitude[i]==Glasgow_Fail_Value) measurment.Q_Amp[i] = "--" ;
           else measurment.Q_Amp[i] = QString::number(Data.MeasData.QAmplitude[i]);
           if(Data.MeasData.RAmplitude[i]==Glasgow_Fail_Value) measurment.R_Amp[i] = "--" ;
           else measurment.R_Amp[i] = QString::number(Data.MeasData.RAmplitude[i]);
           if(Data.MeasData.SAmplitude[i]==Glasgow_Fail_Value) measurment.S_Amp[i] = "--" ;
           else measurment.S_Amp[i] = QString::number(Data.MeasData.SAmplitude[i]);
           if(Data.MeasData.R1Amplitude[i]==Glasgow_Fail_Value) measurment.R1_Amp[i] = "--" ;
           else measurment.R1_Amp[i] = QString::number(Data.MeasData.R1Amplitude[i]);
           if(Data.MeasData.S1Amplitude[i]==Glasgow_Fail_Value) measurment.S1_Amp[i] = "--" ;
           else measurment.S1_Amp[i] = QString::number(Data.MeasData.S1Amplitude[i]);
           if(Data.MeasData.PeakToPeakQrsAmplitude[i]==Glasgow_Fail_Value) measurment.P2P_Amp[i] = "--" ;
           else measurment.P2P_Amp[i] = QString::number(Data.MeasData.PeakToPeakQrsAmplitude[i]);
           if(Data.MeasData.TposAmplitude[i]==Glasgow_Fail_Value) measurment.T_Pos_Amp[i] = "--" ;
           else measurment.T_Pos_Amp[i] = QString::number(Data.MeasData.TposAmplitude[i]);
           if(Data.MeasData.TnegAmplitude[i]==Glasgow_Fail_Value) measurment.T_Neg_Amp[i] = "--" ;
           else measurment.T_Neg_Amp[i] = QString::number(Data.MeasData.TnegAmplitude[i]);
           if(Data.MeasData.ST[i]==Glasgow_Fail_Value) measurment.ST[i] = "--" ;
           else measurment.ST[i]=QString::number(Data.MeasData.ST[i]);
           if(Data.MeasData.STTMidAmplitude[i]==Glasgow_Fail_Value) measurment.ST_mid[i] = "--" ;
           else measurment.ST_mid[i]=QString::number(Data.MeasData.STTMidAmplitude[i]);
           if(Data.MeasData.STSlope[i]==Glasgow_Fail_Value) measurment.ST_slope[i] = "--" ;
           else measurment.ST_slope[i]=QString::number(Data.MeasData.STSlope[i]);


           if(Data.MeasData.PArea[i]==Glasgow_Fail_Value) measurment.P_Area[i] = "--" ;
           else measurment.P_Area[i]=QString::number(Data.MeasData.PArea[i]);
           if(Data.MeasData.QrsArea[i]==Glasgow_Fail_Value) measurment.QRS_Area[i] = "--" ;
           else measurment.QRS_Area[i]=QString::number(Data.MeasData.QrsArea[i]);
           if(Data.MeasData.TArea[i]==Glasgow_Fail_Value) measurment.T_Area[i] = "--" ;
           else measurment.T_Area[i]=QString::number(Data.MeasData.TArea[i]);

       }

       if(Data.MeasData.Global_PDur==Glasgow_Fail_Value) measurment.P_Global = "--" ;
       else measurment.P_Global=QString::number(Data.MeasData.Global_PDur);
       if(Data.MeasData.Global_QRSDur==Glasgow_Fail_Value) measurment.QRS_Global = "--" ;
       else measurment.QRS_Global=QString::number(Data.MeasData.Global_QRSDur);
       if(Data.MeasData.Global_TDur==Glasgow_Fail_Value) measurment.T_Global = "--" ;
       else measurment.T_Global=QString::number(Data.MeasData.Global_TDur);
       if(Data.MeasData.Global_STDur==Glasgow_Fail_Value) measurment.ST_Global = "--" ;
       else measurment.ST_Global=QString::number(Data.MeasData.Global_STDur);
       if(Data.MeasData.Global_PRInt==Glasgow_Fail_Value) measurment.PR_Global = "--" ;
       else measurment.PR_Global=QString::number(Data.MeasData.Global_PRInt);
       if(Data.MeasData.Global_QTInt==Glasgow_Fail_Value) measurment.QT_Global = "--" ;
       else measurment.QT_Global=QString::number(Data.MeasData.Global_QTInt);
       if(Data.MeasData.Global_QTcInt==Glasgow_Fail_Value) measurment.QTc_Global = "--" ;
       else measurment.QTc_Global=QString::number(Data.MeasData.Global_QTcInt);
       if(Data.MeasData.RRInt==Glasgow_Fail_Value) measurment.RR_Global = "--" ;
       else measurment.RR_Global=QString::number(Data.MeasData.RRInt);

       if(Data.MeasData.HeartRate==Glasgow_Fail_Value) measurment.HeartRate = "--" ;
       else measurment.HeartRate=QString::number(Data.MeasData.HeartRate);

       if(Data.MeasData.PAxis==Glasgow_Fail_Value) measurment.PAxis = "--" ;
       else measurment.PAxis = QString::number(Data.MeasData.PAxis) ;
       if(Data.MeasData.QRSAxis==Glasgow_Fail_Value) measurment.QRSAxis = "--" ;
       else measurment.QRSAxis = QString::number(Data.MeasData.QRSAxis) ;
       if(Data.MeasData.TAxis==Glasgow_Fail_Value) measurment.TAxis = "--" ;
       else measurment.TAxis = QString::number(Data.MeasData.TAxis) ;
       if(Data.MeasData.STAxis==Glasgow_Fail_Value) measurment.STAxis = "--" ;
       else measurment.STAxis = QString::number(Data.MeasData.STAxis) ;

       measurment.header_interpretation="Glasgow Interpretation Results (Unconfirmed):";
       measurment.line1_interpretation=Data.MeasData.Arrhythmy_Report[0];
       measurment.line2_interpretation=Data.MeasData.Arrhythmy_Report[1];
       measurment.line3_interpretation=Data.MeasData.Arrhythmy_Report[2];
       measurment.line4_interpretation=Data.MeasData.Arrhythmy_Report[3];
       measurment.line5_interpretation=Data.MeasData.Arrhythmy_Report[4];
       measurment.line6_interpretation=Data.MeasData.Arrhythmy_Report[5];
       measurment.line7_interpretation=Data.MeasData.Arrhythmy_Report[6];
       measurment.line8_interpretation=Data.MeasData.Arrhythmy_Report[7];
       measurment.line9_interpretation=Data.MeasData.Arrhythmy_Report[8];
       measurment.line10_interpretation=Data.MeasData.Arrhythmy_Report[9];
       measurment.line11_interpretation=Data.MeasData.Arrhythmy_Report[10];
       measurment.line12_interpretation=Data.MeasData.Arrhythmy_Report[11];

       if(Data.MeasData.HUM_5060==0) measurment.HUM_5060 = "OFF" ;
       if(Data.MeasData.HUM_5060==1) measurment.HUM_5060 = "50" ;
       if(Data.MeasData.HUM_5060==2) measurment.HUM_5060 = "60" ;
       //measurment.line6_interpretation=Data.MeasData.Fail_STRINGS;

        if(Data.MeasData.FaultMessage == NO_MEAS_ERROR)
        {

            if(MEAS_DETAILS == Data.RecSetting.UserSettingInfo.Measurment)
            {
                measurment_status_delay=detail;
                paper_length = 125;
                if(Interp_Max_Size + 10 > paper_length)     paper_length = Interp_Max_Size + 10;

               info[line_counter--]=(measurment.header_1);
               info[line_counter--]=(measurment.header_2);
               info[line_counter--]=("P dur     (ms) "+measurment.P_Global.leftJustified(8,' ')      +measurment.P[ECG_LEAD_I].leftJustified(8,' ')+measurment.P[ECG_LEAD_II].leftJustified(8,' ')+measurment.P[ECG_LEAD_III].leftJustified(8,' ')+measurment.P[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.P[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.P[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.P[ECG_LEAD_V1].leftJustified(8,' ')+measurment.P[ECG_LEAD_V2].leftJustified(8,' ')+measurment.P[ECG_LEAD_V3].leftJustified(8,' ')+measurment.P[ECG_LEAD_V4].leftJustified(8,' ')+measurment.P[ECG_LEAD_V5].leftJustified(8,' ')+measurment.P[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("QRS dur   (ms) "+measurment.QRS_Global.leftJustified(8,' ')    +measurment.QRS[ECG_LEAD_I].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_II].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_III].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_V1].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_V2].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_V3].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_V4].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_V5].leftJustified(8,' ')+measurment.QRS[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("T dur     (ms) "+measurment.T_Global.leftJustified(8,' ')      +measurment.T_Dur[ECG_LEAD_I].leftJustified(8,' ')+measurment.T_Dur[ECG_LEAD_II].leftJustified(8,' ')+measurment.T_Dur[ECG_LEAD_III].leftJustified(8,' ')+measurment.T_Dur[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.T_Dur[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.T_Dur[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.T_Dur[ECG_LEAD_V1].leftJustified(8,' ')+measurment.T_Dur[ECG_LEAD_V2].leftJustified(8,' ')+measurment.T_Dur[ECG_LEAD_V3].leftJustified(8,' ')+measurment.T_Dur[ECG_LEAD_V4].leftJustified(8,' ')+measurment.T_Dur[ECG_LEAD_V5].leftJustified(8,' ')+measurment.T_Dur[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("ST dur    (ms) "+measurment.ST_Global.leftJustified(8,' ')     +measurment.ST_Dur[ECG_LEAD_I].leftJustified(8,' ')+measurment.ST_Dur[ECG_LEAD_II].leftJustified(8,' ')+measurment.ST_Dur[ECG_LEAD_III].leftJustified(8,' ')+measurment.ST_Dur[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.ST_Dur[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.ST_Dur[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.ST_Dur[ECG_LEAD_V1].leftJustified(8,' ')+measurment.ST_Dur[ECG_LEAD_V2].leftJustified(8,' ')+measurment.ST_Dur[ECG_LEAD_V3].leftJustified(8,' ')+measurment.ST_Dur[ECG_LEAD_V4].leftJustified(8,' ')+measurment.ST_Dur[ECG_LEAD_V5].leftJustified(8,' ')+measurment.ST_Dur[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("PR int    (ms) "+measurment.PR_Global.leftJustified(8,' ')     +measurment.PR[ECG_LEAD_I].leftJustified(8,' ')+measurment.PR[ECG_LEAD_II].leftJustified(8,' ')+measurment.PR[ECG_LEAD_III].leftJustified(8,' ')+measurment.PR[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.PR[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.PR[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.PR[ECG_LEAD_V1].leftJustified(8,' ')+measurment.PR[ECG_LEAD_V2].leftJustified(8,' ')+measurment.PR[ECG_LEAD_V3].leftJustified(8,' ')+measurment.PR[ECG_LEAD_V4].leftJustified(8,' ')+measurment.PR[ECG_LEAD_V5].leftJustified(8,' ')+measurment.PR[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("QT int    (ms) "+measurment.QT_Global.leftJustified(8,' ')     +measurment.QT[ECG_LEAD_I].leftJustified(8,' ')+measurment.QT[ECG_LEAD_II].leftJustified(8,' ')+measurment.QT[ECG_LEAD_III].leftJustified(8,' ')+measurment.QT[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.QT[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.QT[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.QT[ECG_LEAD_V1].leftJustified(8,' ')+measurment.QT[ECG_LEAD_V2].leftJustified(8,' ')+measurment.QT[ECG_LEAD_V3].leftJustified(8,' ')+measurment.QT[ECG_LEAD_V4].leftJustified(8,' ')+measurment.QT[ECG_LEAD_V5].leftJustified(8,' ')+measurment.QT[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("QTc int   (ms) "+measurment.QTc_Global.leftJustified(8,' ')    +measurment.QTc[ECG_LEAD_I].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_II].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_III].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_V1].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_V2].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_V3].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_V4].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_V5].leftJustified(8,' ')+measurment.QTc[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("Q dur     (ms)         "                                       +measurment.Q_Dur[ECG_LEAD_I].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_II].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_III].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_V1].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_V2].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_V3].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_V4].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_V5].leftJustified(8,' ')+measurment.Q_Dur[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("R dur     (ms)         "                                       +measurment.R_Dur[ECG_LEAD_I].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_II].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_III].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_V1].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_V2].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_V3].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_V4].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_V5].leftJustified(8,' ')+measurment.R_Dur[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("S dur     (ms)         "                                       +measurment.S_Dur[ECG_LEAD_I].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_II].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_III].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_V1].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_V2].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_V3].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_V4].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_V5].leftJustified(8,' ')+measurment.S_Dur[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("R' dur    (ms)         "                                       +measurment.R1_Dur[ECG_LEAD_I].leftJustified(8,' ')+measurment.R1_Dur[ECG_LEAD_II].leftJustified(8,' ')+measurment.R1_Dur[ECG_LEAD_III].leftJustified(8,' ')+measurment.R1_Dur[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.R1_Dur[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.R1_Dur[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.R1_Dur[ECG_LEAD_V1].leftJustified(8,' ')+measurment.R1_Dur[ECG_LEAD_V2].leftJustified(8,' ')+measurment.R1_Dur[ECG_LEAD_V3].leftJustified(8,' ')+measurment.R1_Dur[ECG_LEAD_V4].leftJustified(8,' ')+measurment.R1_Dur[ECG_LEAD_V5].leftJustified(8,' ')+measurment.R1_Dur[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("S' dur    (ms)         "                                       +measurment.S1_Dur[ECG_LEAD_I].leftJustified(8,' ')+measurment.S1_Dur[ECG_LEAD_II].leftJustified(8,' ')+measurment.S1_Dur[ECG_LEAD_III].leftJustified(8,' ')+measurment.S1_Dur[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.S1_Dur[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.S1_Dur[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.S1_Dur[ECG_LEAD_V1].leftJustified(8,' ')+measurment.S1_Dur[ECG_LEAD_V2].leftJustified(8,' ')+measurment.S1_Dur[ECG_LEAD_V3].leftJustified(8,' ')+measurment.S1_Dur[ECG_LEAD_V4].leftJustified(8,' ')+measurment.S1_Dur[ECG_LEAD_V5].leftJustified(8,' ')+measurment.S1_Dur[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("P+ amp    (uV)         "                                       +measurment.P_Pos_Amp[ECG_LEAD_I].leftJustified(8,' ')+measurment.P_Pos_Amp[ECG_LEAD_II].leftJustified(8,' ')+measurment.P_Pos_Amp[ECG_LEAD_III].leftJustified(8,' ')+measurment.P_Pos_Amp[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.P_Pos_Amp[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.P_Pos_Amp[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.P_Pos_Amp[ECG_LEAD_V1].leftJustified(8,' ')+measurment.P_Pos_Amp[ECG_LEAD_V2].leftJustified(8,' ')+measurment.P_Pos_Amp[ECG_LEAD_V3].leftJustified(8,' ')+measurment.P_Pos_Amp[ECG_LEAD_V4].leftJustified(8,' ')+measurment.P_Pos_Amp[ECG_LEAD_V5].leftJustified(8,' ')+measurment.P_Pos_Amp[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("P- amp    (uV)         "                                       +measurment.P_Neg_Amp[ECG_LEAD_I].leftJustified(8,' ')+measurment.P_Neg_Amp[ECG_LEAD_II].leftJustified(8,' ')+measurment.P_Neg_Amp[ECG_LEAD_III].leftJustified(8,' ')+measurment.P_Neg_Amp[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.P_Neg_Amp[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.P_Neg_Amp[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.P_Neg_Amp[ECG_LEAD_V1].leftJustified(8,' ')+measurment.P_Neg_Amp[ECG_LEAD_V2].leftJustified(8,' ')+measurment.P_Neg_Amp[ECG_LEAD_V3].leftJustified(8,' ')+measurment.P_Neg_Amp[ECG_LEAD_V4].leftJustified(8,' ')+measurment.P_Neg_Amp[ECG_LEAD_V5].leftJustified(8,' ')+measurment.P_Neg_Amp[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("Q amp     (uV)         "                                       +measurment.Q_Amp[ECG_LEAD_I].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_II].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_III].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_V1].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_V2].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_V3].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_V4].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_V5].leftJustified(8,' ')+measurment.Q_Amp[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("R amp     (uV)         "                                       +measurment.R_Amp[ECG_LEAD_I].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_II].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_III].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_V1].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_V2].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_V3].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_V4].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_V5].leftJustified(8,' ')+measurment.R_Amp[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("S amp     (uV)         "                                       +measurment.S_Amp[ECG_LEAD_I].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_II].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_III].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_V1].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_V2].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_V3].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_V4].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_V5].leftJustified(8,' ')+measurment.S_Amp[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("R' amp    (uV)         "                                       +measurment.R1_Amp[ECG_LEAD_I].leftJustified(8,' ')+measurment.R1_Amp[ECG_LEAD_II].leftJustified(8,' ')+measurment.R1_Amp[ECG_LEAD_III].leftJustified(8,' ')+measurment.R1_Amp[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.R1_Amp[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.R1_Amp[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.R1_Amp[ECG_LEAD_V1].leftJustified(8,' ')+measurment.R1_Amp[ECG_LEAD_V2].leftJustified(8,' ')+measurment.R1_Amp[ECG_LEAD_V3].leftJustified(8,' ')+measurment.R1_Amp[ECG_LEAD_V4].leftJustified(8,' ')+measurment.R1_Amp[ECG_LEAD_V5].leftJustified(8,' ')+measurment.R1_Amp[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("S' amp    (uV)         "                                       +measurment.S1_Amp[ECG_LEAD_I].leftJustified(8,' ')+measurment.S1_Amp[ECG_LEAD_II].leftJustified(8,' ')+measurment.S1_Amp[ECG_LEAD_III].leftJustified(8,' ')+measurment.S1_Amp[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.S1_Amp[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.S1_Amp[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.S1_Amp[ECG_LEAD_V1].leftJustified(8,' ')+measurment.S1_Amp[ECG_LEAD_V2].leftJustified(8,' ')+measurment.S1_Amp[ECG_LEAD_V3].leftJustified(8,' ')+measurment.S1_Amp[ECG_LEAD_V4].leftJustified(8,' ')+measurment.S1_Amp[ECG_LEAD_V5].leftJustified(8,' ')+measurment.S1_Amp[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("P2P amp   (uV)         "                                       +measurment.P2P_Amp[ECG_LEAD_I].leftJustified(8,' ')+measurment.P2P_Amp[ECG_LEAD_II].leftJustified(8,' ')+measurment.P2P_Amp[ECG_LEAD_III].leftJustified(8,' ')+measurment.P2P_Amp[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.P2P_Amp[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.P2P_Amp[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.P2P_Amp[ECG_LEAD_V1].leftJustified(8,' ')+measurment.P2P_Amp[ECG_LEAD_V2].leftJustified(8,' ')+measurment.P2P_Amp[ECG_LEAD_V3].leftJustified(8,' ')+measurment.P2P_Amp[ECG_LEAD_V4].leftJustified(8,' ')+measurment.P2P_Amp[ECG_LEAD_V5].leftJustified(8,' ')+measurment.P2P_Amp[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("T+ amp    (uV)         "                                       +measurment.T_Pos_Amp[ECG_LEAD_I].leftJustified(8,' ')+measurment.T_Pos_Amp[ECG_LEAD_II].leftJustified(8,' ')+measurment.T_Pos_Amp[ECG_LEAD_III].leftJustified(8,' ')+measurment.T_Pos_Amp[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.T_Pos_Amp[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.T_Pos_Amp[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.T_Pos_Amp[ECG_LEAD_V1].leftJustified(8,' ')+measurment.T_Pos_Amp[ECG_LEAD_V2].leftJustified(8,' ')+measurment.T_Pos_Amp[ECG_LEAD_V3].leftJustified(8,' ')+measurment.T_Pos_Amp[ECG_LEAD_V4].leftJustified(8,' ')+measurment.T_Pos_Amp[ECG_LEAD_V5].leftJustified(8,' ')+measurment.T_Pos_Amp[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("T- amp    (uV)         "                                       +measurment.T_Neg_Amp[ECG_LEAD_I].leftJustified(8,' ')+measurment.T_Neg_Amp[ECG_LEAD_II].leftJustified(8,' ')+measurment.T_Neg_Amp[ECG_LEAD_III].leftJustified(8,' ')+measurment.T_Neg_Amp[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.T_Neg_Amp[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.T_Neg_Amp[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.T_Neg_Amp[ECG_LEAD_V1].leftJustified(8,' ')+measurment.T_Neg_Amp[ECG_LEAD_V2].leftJustified(8,' ')+measurment.T_Neg_Amp[ECG_LEAD_V3].leftJustified(8,' ')+measurment.T_Neg_Amp[ECG_LEAD_V4].leftJustified(8,' ')+measurment.T_Neg_Amp[ECG_LEAD_V5].leftJustified(8,' ')+measurment.T_Neg_Amp[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("ST amp    (uV)         "                                       +measurment.ST[ECG_LEAD_I].leftJustified(8,' ')+measurment.ST[ECG_LEAD_II].leftJustified(8,' ')+measurment.ST[ECG_LEAD_III].leftJustified(8,' ')+measurment.ST[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.ST[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.ST[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.ST[ECG_LEAD_V1].leftJustified(8,' ')+measurment.ST[ECG_LEAD_V2].leftJustified(8,' ')+measurment.ST[ECG_LEAD_V3].leftJustified(8,' ')+measurment.ST[ECG_LEAD_V4].leftJustified(8,' ')+measurment.ST[ECG_LEAD_V5].leftJustified(8,' ')+measurment.ST[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("ST Mid amp(uV)         "                                       +measurment.ST_mid[ECG_LEAD_I].leftJustified(8,' ')+measurment.ST_mid[ECG_LEAD_II].leftJustified(8,' ')+measurment.ST_mid[ECG_LEAD_III].leftJustified(8,' ')+measurment.ST_mid[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.ST_mid[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.ST_mid[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.ST_mid[ECG_LEAD_V1].leftJustified(8,' ')+measurment.ST_mid[ECG_LEAD_V2].leftJustified(8,' ')+measurment.ST_mid[ECG_LEAD_V3].leftJustified(8,' ')+measurment.ST_mid[ECG_LEAD_V4].leftJustified(8,' ')+measurment.ST_mid[ECG_LEAD_V5].leftJustified(8,' ')+measurment.ST_mid[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("ST Slope  (deg)        "                                       +measurment.ST_slope[ECG_LEAD_I].leftJustified(8,' ')+measurment.ST_slope[ECG_LEAD_II].leftJustified(8,' ')+measurment.ST_slope[ECG_LEAD_III].leftJustified(8,' ')+measurment.ST_slope[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.ST_slope[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.ST_slope[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.ST_slope[ECG_LEAD_V1].leftJustified(8,' ')+measurment.ST_slope[ECG_LEAD_V2].leftJustified(8,' ')+measurment.ST_slope[ECG_LEAD_V3].leftJustified(8,' ')+measurment.ST_slope[ECG_LEAD_V4].leftJustified(8,' ')+measurment.ST_slope[ECG_LEAD_V5].leftJustified(8,' ')+measurment.ST_slope[ECG_LEAD_V6].leftJustified(8,' '));
               //info[line_counter--]=("P Area                "                                       +measurment.P_Area[ECG_LEAD_I].leftJustified(8,' ')+measurment.P_Area[ECG_LEAD_II].leftJustified(8,' ')+measurment.P_Area[ECG_LEAD_III].leftJustified(8,' ')+measurment.P_Area[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.P_Area[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.P_Area[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.P_Area[ECG_LEAD_V1].leftJustified(8,' ')+measurment.P_Area[ECG_LEAD_V2].leftJustified(8,' ')+measurment.P_Area[ECG_LEAD_V3].leftJustified(8,' ')+measurment.P_Area[ECG_LEAD_V4].leftJustified(8,' ')+measurment.P_Area[ECG_LEAD_V5].leftJustified(8,' ')+measurment.P_Area[ECG_LEAD_V6].leftJustified(8,' '));
               //info[line_counter--]=("QRS Area              "                                       +measurment.QRS_Area[ECG_LEAD_I].leftJustified(8,' ')+measurment.QRS_Area[ECG_LEAD_II].leftJustified(8,' ')+measurment.QRS_Area[ECG_LEAD_III].leftJustified(8,' ')+measurment.QRS_Area[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.QRS_Area[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.QRS_Area[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.QRS_Area[ECG_LEAD_V1].leftJustified(8,' ')+measurment.QRS_Area[ECG_LEAD_V2].leftJustified(8,' ')+measurment.QRS_Area[ECG_LEAD_V3].leftJustified(8,' ')+measurment.QRS_Area[ECG_LEAD_V4].leftJustified(8,' ')+measurment.QRS_Area[ECG_LEAD_V5].leftJustified(8,' ')+measurment.QRS_Area[ECG_LEAD_V6].leftJustified(8,' '));
               //info[line_counter--]=("T Area                "                                       +measurment.T_Area[ECG_LEAD_I].leftJustified(8,' ')+measurment.T_Area[ECG_LEAD_II].leftJustified(8,' ')+measurment.T_Area[ECG_LEAD_III].leftJustified(8,' ')+measurment.T_Area[ECG_LEAD_AVR].leftJustified(8,' ')+measurment.T_Area[ECG_LEAD_AVL].leftJustified(8,' ')+measurment.T_Area[ECG_LEAD_AVF].leftJustified(8,' ')+measurment.T_Area[ECG_LEAD_V1].leftJustified(8,' ')+measurment.T_Area[ECG_LEAD_V2].leftJustified(8,' ')+measurment.T_Area[ECG_LEAD_V3].leftJustified(8,' ')+measurment.T_Area[ECG_LEAD_V4].leftJustified(8,' ')+measurment.T_Area[ECG_LEAD_V5].leftJustified(8,' ')+measurment.T_Area[ECG_LEAD_V6].leftJustified(8,' '));
               info[line_counter--]=("Axis (P/QRS/T/ST): "+measurment.PAxis+"/"+measurment.QRSAxis+"/"+measurment.TAxis+"/"+measurment.STAxis+" degree"+"      "  "RR Interval: "+ measurment.RR_Global+" (ms)" /*+ "      HR:"+measurment.HeartRate*/);
               info[line_counter--]=(measurment.Daash.leftJustified(115            ,'-'));
               info[line_counter--]=(measurment.header_interpretation);
               info[line_counter--]=(measurment.line1_interpretation);
               info[line_counter--]=(measurment.line2_interpretation);
               info[line_counter--]=(measurment.line3_interpretation);
               info[line_counter--]=(measurment.line4_interpretation);
               info[line_counter--]=(measurment.line5_interpretation);
               info[line_counter--]=(measurment.line6_interpretation);
               info[line_counter--]=(measurment.line7_interpretation);
               info[line_counter--]=(measurment.line8_interpretation);
               info[line_counter--]=(measurment.line9_interpretation);
               info[line_counter--]=(measurment.line10_interpretation);
               info[line_counter--]=(measurment.line11_interpretation);
               info[line_counter--]=(measurment.line12_interpretation);
tem1.append(0x02);
               for(int x=0;x<paper_length;x++)
               {

                   for(int i=0;i<48;i++)
                   {

                       if(info[i][x]!=NULL) tem1.append(info[i][x] );
                       else tem1.append(0x20);

                   }
               }
               tem1.append(0x03);
            }
            else if(MEAS_GLOBAL == Data.RecSetting.UserSettingInfo.Measurment)
            {
                measurment_status_delay=global;
                paper_length = 60;
                if(Interp_Max_Size + 10 > paper_length)     paper_length = Interp_Max_Size + 10;

                info[line_counter--]=(measurment.header_1);
                info[line_counter--]=("P Duration:   "+ measurment.P_Global.leftJustified(5,' ')    +" (ms)");
                info[line_counter--]=("PR Interval:  "+ measurment.PR_Global.leftJustified(5,' ')   +" (ms)");
                info[line_counter--]=("QRS Duration: "+ measurment.QRS_Global.leftJustified(5,' ')  +" (ms)");
                info[line_counter--]=("RR Interval:  "+ measurment.RR_Global.leftJustified(5,' ')   +" (ms)");
                info[line_counter--]=("QT Interval:  "+ measurment.QT_Global.leftJustified(5,' ')   +" (ms)");
                info[line_counter--]=("QTc Interval: "+ measurment.QTc_Global.leftJustified(5,' ')  +" (ms)");
                info[line_counter--]=("T Duration:   "+ measurment.T_Global.leftJustified(5,' ')    +" (ms)");
                info[line_counter--]=("ST Duration:  "+ measurment.ST_Global.leftJustified(5,' ')   +" (ms)");
                info[line_counter--]=("Axis (P/QRS/T/ST): "+measurment.PAxis+"/"+measurment.QRSAxis+"/"+measurment.TAxis+"/"+measurment.STAxis+" degree");
                info[line_counter--]=(measurment.Daash.leftJustified(paper_length-25,'-'));
                info[line_counter--]=(measurment.header_interpretation);
                info[line_counter--]=(measurment.line1_interpretation);
                info[line_counter--]=(measurment.line2_interpretation);
                info[line_counter--]=(measurment.line3_interpretation);
                info[line_counter--]=(measurment.line4_interpretation);
                info[line_counter--]=(measurment.line5_interpretation);
                info[line_counter--]=(measurment.line6_interpretation);
                info[line_counter--]=(measurment.line7_interpretation);
                info[line_counter--]=(measurment.line8_interpretation);
                info[line_counter--]=(measurment.line9_interpretation);
                info[line_counter--]=(measurment.line10_interpretation);
                info[line_counter--]=(measurment.line11_interpretation);
                info[line_counter--]=(measurment.line12_interpretation);

tem1.append(0x02);
                for(int x=0;x< paper_length;x++)
                {

                    for(int i=0;i<48;i++)
                    {

                        if(info[i][x]!=NULL) tem1.append(info[i][x] );
                        else tem1.append(0x20);

                    }
                }
                tem1.append(0x03);
            }
        }
        else
        {
            measurment_status_delay=error;
            if(Data.MeasData.FaultMessage == User_Canceled)
            {
                paper_length = 45;

                info[line_counter--]=("************************************");
                info[line_counter--]=("Measurement Error:         ");
                info[line_counter--]=(Data.MeasData.Fail_STRINGS);
                info[line_counter--]=("************************************");
                //info[17] =("HUM:"+measurment.HUM_5060);
            }
            else if(Data.MeasData.FaultMessage == Glasgow_Failure)
            {
                paper_length = 60;
                if(Interp_Max_Size + 10 > paper_length)     paper_length = Interp_Max_Size + 10;

                info[line_counter--] =(measurment.header_1);
                info[line_counter--] ="***";
                info[line_counter--] =(measurment.header_interpretation);
                info[line_counter--] =(measurment.line1_interpretation);
                info[line_counter--] =(measurment.line2_interpretation);
                info[line_counter--] =(measurment.line3_interpretation);
                info[line_counter--] =(measurment.line4_interpretation);
                info[line_counter--] =(measurment.line5_interpretation);
                info[line_counter--] =(measurment.line6_interpretation);
                info[line_counter--] =(measurment.line7_interpretation);
                info[line_counter--] =(measurment.line8_interpretation);
                info[line_counter--] =(measurment.line9_interpretation);
                info[line_counter--] =(measurment.line10_interpretation);
                info[line_counter--] =(measurment.line11_interpretation);
                info[line_counter--] =(measurment.line12_interpretation);
            }
            tem1.append(0x02);
            for(int x=0;x<paper_length;x++)
            {

                for(int i=0;i<48;i++)
                {

                    if(info[i][x]!=NULL) tem1.append(info[i][x] );
                    else tem1.append(0x20);

                }
            }
               tem1.append(0x03);
        }

        #else

        paper_length = 50;

        info[line_counter--]=("***************************************");
        info[line_counter--]=("Glasgow NOT supported by this processor");
        info[line_counter--]=("***************************************");

tem1.append(0x02);
        for(int x=0;x<paper_length;x++)
        {

            for(int i=0;i<48;i++)
            {

                if(info[i][x]!=NULL) tem1.append(info[i][x] );
                else tem1.append(0x20);

            }

        }
         tem1.append(0x03);

        #endif

   }


   temp=tem1.toLatin1();

   return temp;


}


QString Recorder::space_Qstring(char mm,bool Return)
{
    char speed_temp=0;

    switch (rec_speed_int)
    {
    case 6:         speed_temp=32;     break;
    case 12 :       speed_temp=18;     break;
    case 25 :       speed_temp=8;     break;
    case 50:       speed_temp=4;     break;
    default:        speed_temp=4;
    };



    QString temporary=NULL;

    for(unsigned int i=0;i<mm*speed_temp*4;i++)  //space
    {
        temporary.append(29);
        temporary.append(24);
        temporary.append(65);
        temporary.append(64);

        temporary.append(65);
        temporary.append(64);


        temporary.append(65);
        temporary.append(64);


        temporary.append(65);
        temporary.append(64);


        temporary.append(65);
        temporary.append(64);
        temporary.append(65);
        temporary.append(64);
        temporary.append(65);
        temporary.append(64);

        temporary.append(65);
        temporary.append(64);


        temporary.append(65);
        temporary.append(64);


        temporary.append(65);
        temporary.append(64);


        temporary.append(65);
        temporary.append(64);
        temporary.append(65);
        temporary.append(64);
    }



    if(Return==true)
    {
        return temporary;
    }
    else
    {
        data_rec.append(temporary.toLatin1());
        size=size+temporary.size();
        return NULL;
    }

}

QByteArray Recorder::space_Qbyte(char mm)
{
    char speed_temp=0;

    switch (rec_speed_int)
    {
    case 6:         speed_temp=32;     break;
    case 12 :       speed_temp=16;     break;
    case 25 :       speed_temp=8;     break;
    case 50:       speed_temp=4;     break;
    default:        speed_temp=4;
    };


    QByteArray temp;
    temp.clear();
    QString temporary=NULL;

    for(unsigned int i=0;i<mm*speed_temp*4;i++)  //space
    {
        temporary.append(29);
        temporary.append(24);
        temporary.append(64);
        temporary.append(QChar (0));
        temporary.append(64);
        temporary.append(QChar (0));
        temporary.append(64);
        temporary.append(QChar (0));
        temporary.append(64);
        temporary.append(QChar (0));
        temporary.append(64);
        temporary.append(QChar (0));
        temporary.append(64);
        temporary.append(QChar (0));
        temporary.append(64);
        temporary.append(QChar (0));
        temporary.append(64);
        temporary.append(QChar (0));
        temporary.append(64);
        temporary.append(QChar (0));
        temporary.append(64);
        temporary.append(QChar (0));
        temporary.append(64);
        temporary.append(QChar (0));
        temporary.append(64);
        temporary.append(QChar (0));
    }
    temp.append(temporary.toLatin1());
    size=size+temp.size();
    return temp;
}
//file("/home/RecorderTest/data_rec10.txt");



QByteArray Recorder::mV_print(float gain)
{
    quint32 gain_temp=0;

    if(2==gain)gain_temp=20;
    else if(5==gain)gain_temp=40;
    else if(10==gain)gain_temp=80;
    else if(20==gain)gain_temp=160;
    else gain_temp=16;

    QByteArray temp=0;
    QString tem1=NULL;

    for(unsigned int i=0;i<40;i++)  //paye aval
    {
        tem1.append(29);
        tem1.append(24);

        tem1.append(QChar (0));
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

    }
    for(unsigned int i=0;i<100;i++)    //50 arz
    {
        tem1.append(29);
        tem1.append(24);

        tem1.append(QChar (0));
        tem1.append(gain_temp);//A=20 2.5mm     A=40 5mm       A= 80  10mm     A=160  20mm

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));
    }
    for(unsigned int i=0;i<40;i++)//paye dovom
    {
        tem1.append(29);
        tem1.append(24);

        tem1.append(QChar (0));
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));

        tem1.append(64);
        tem1.append(QChar (0));


    }
//    for(unsigned int i=0;i<350;i++)//fasele az trace
//    {
//        tem1.append(29);
//        tem1.append(24);

//        tem1.append(64);
//        tem1.append(QChar (0));

//        tem1.append(64);
//        tem1.append(QChar (0));

//        tem1.append(64);
//        tem1.append(QChar (0));

//        tem1.append(64);
//        tem1.append(QChar (0));

//        tem1.append(64);
//        tem1.append(QChar (0));

//        tem1.append(64);
//        tem1.append(QChar (0));

//        tem1.append(64);
//        tem1.append(QChar (0));

//        tem1.append(64);
//        tem1.append(QChar (0));

//        tem1.append(64);
//        tem1.append(QChar (0));

//        tem1.append(64);
//        tem1.append(QChar (0));

//        tem1.append(64);
//        tem1.append(QChar (0));

//        tem1.append(64);
//        tem1.append(QChar (0));
//    }
    temp=tem1.toLatin1();
    return temp;
}
void Recorder::sendisend()

{
    _OutData.IsEndRec=true;
    //_OutData.CountRec=counter_recorder;
    sendData();
    _OutData.IsEndRec=true;
    //_OutData.CountRec=counter_recorder;
    sendData();
    _OutData.IsEndRec=true;
    //_OutData.CountRec=counter_recorder;
    sendData();
    _OutData.IsEndRec=false;
    sendData();
    //sendCountRec();

    //tofile
                    //contfile++;
                //    if(contfile==2000){
                        // qDebug() << " *********************************************************";

                       // exit(0);

                  //  }
}
void Recorder::sendisrecording()
{
    _OutData.IsRecording=true;
    sendData();
    _OutData.IsRecording=false;
    sendData();
}
void Recorder::sendisRecTrace()
{
    _OutData.IsRecTrace=true;
    sendData();
    _OutData.IsRecTrace=false;
    sendData();
}
void Recorder::sendCountRec()
{
    //_OutData.CountRec=counter_recorder;
    sendData();

}
void Recorder::printHeader()
{
    QString tem=NULL;
    data_rec.clear();
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));

    data_rec.append(QByteArray::fromHex(tem.toLatin1()));

    //#if(RECORDER_DEVICE==BOARD)
    //Data.RecSetting.PrintModinfo.Header=STATUS_OFF;
    if(Data.RecSetting.UserSettingInfo.Header==STATUS_ON)print_info1();//data_rec.append( print_info());
    //#endif

    //data_rec.append( print_measurement());

    tem.clear();
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_SelectCharacter("0"));
    tem.append(RD_VoltageWarningThreshold("10.5"));
    tem.append(RD_VoltageErrorThreshold("10"));
    tem.append(RD_ClearPage());
    tem.append(RD_TimeUnits_TimeAxisScale_SampleThrouput(SECONDS,"25.0","2400"));
    tem.append(RD_SetTrace("5",true,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("4",true,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("3",true,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("2",true,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("1",true,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("0",true,"776",STANDARD,"1","400"));
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));

    if(Data.RecSetting.UserSettingInfo.Demo==STATUS_OFF)
    {
        tem.append(RD_CursorPosition("0","740"));  //842
        tem.append(RD_SelectDefineTextElement("0","3","1mV"));
    }
    else
    {
        tem.append(RD_CursorPosition("0","700"));
        tem.append(RD_SelectDefineTextElement("0","4","DEMO"));
    }
    tem.append(RD_StartRecording(REPORT));
    //tem.append(INDEX_1mV_DATA);
    data_rec.append(QByteArray::fromHex(tem.toLatin1()));
    int gain=0;
    // Data.RecSetting.RecInfo.Sensitivity=SENSITIVITY_5;
    switch(Data.RecSetting.RecInfo.Sensitivity)
    {
    case SENSITIVITY_2_5: gain=2;break;
    case SENSITIVITY_5:   gain=5;break;
    case SENSITIVITY_10:  gain=10;break;
    case SENSITIVITY_20:  gain=20;break;
    case SENSITIVITY_AUTO:
    {
        switch(Data.RecSetting.RecInfo.AutoGain)
        {
        case SENSITIVITY_2_5:   gain=2;break;
        case SENSITIVITY_5:    gain=5;break;
        case SENSITIVITY_10:    gain=10;break;
        case SENSITIVITY_20:   gain=20;break;
        default:                gain=10;
        }break;
    }
    default:              gain=10;
    };




    data_rec.append(mV_print(gain));
    size=size+data_rec.size();
    tem.clear();




}

void Recorder::SendGroup(char Number_LEAD ,char Group_LEAD)
{
    _OutData.IsEndGroupRec=true;
    if(Number_LEAD==6 && Group_LEAD==1 )
    {

        _OutData.EndGroupRec= AUTO_6_GROUP_1;
    }
    else if(Number_LEAD==6 && Group_LEAD==2)
    {
        _OutData.EndGroupRec= AUTO_6_GROUP_2;
    }
    else if(Number_LEAD==3 && Group_LEAD==1)
    {
        _OutData.EndGroupRec= AUTO_3_GROUP_1;
    }
    else if(Number_LEAD==3 && Group_LEAD==2)
    {
        _OutData.EndGroupRec= AUTO_3_GROUP_2;
    }
    else if(Number_LEAD==3 && Group_LEAD==3)
    {
        _OutData.EndGroupRec= AUTO_3_GROUP_3;
    }
    else if(Number_LEAD==3 && Group_LEAD==4)
    {
        _OutData.EndGroupRec= AUTO_3_GROUP_4;
    }
    else if(Number_LEAD==1 && Group_LEAD==1)
    {
        _OutData.EndGroupRec= AUTO_1_GROUP_1;
    }
    else if(Number_LEAD==1 && Group_LEAD==2)
    {
        _OutData.EndGroupRec= AUTO_1_GROUP_2;
    }
    else if(Number_LEAD==1 && Group_LEAD==3)
    {
        _OutData.EndGroupRec= AUTO_1_GROUP_3;
    }
    else if(Number_LEAD==1 && Group_LEAD==4)
    {
        _OutData.EndGroupRec= AUTO_1_GROUP_4;
    }
    else if(Number_LEAD==1 && Group_LEAD==5)
    {
        _OutData.EndGroupRec= AUTO_1_GROUP_5;
    }
    else if(Number_LEAD==1 && Group_LEAD==6)
    {
        _OutData.EndGroupRec= AUTO_1_GROUP_6;
    }
    else if(Number_LEAD==1 && Group_LEAD==7)
    {
        _OutData.EndGroupRec= AUTO_1_GROUP_7;
    }
    else if(Number_LEAD==1 && Group_LEAD==8)
    {
        _OutData.EndGroupRec= AUTO_1_GROUP_8;
    }
    else if(Number_LEAD==1 && Group_LEAD==9)
    {
        _OutData.EndGroupRec= AUTO_1_GROUP_9;
    }
    else if(Number_LEAD==1 && Group_LEAD==10)
    {
        _OutData.EndGroupRec= AUTO_1_GROUP_10;
    }
    else if(Number_LEAD==1 && Group_LEAD==11)
    {
        _OutData.EndGroupRec= AUTO_1_GROUP_11;
    }
    else if(Number_LEAD==1 && Group_LEAD==12)
    {
        _OutData.EndGroupRec= AUTO_1_GROUP_12;
    }
    else if(Number_LEAD==12)
    {
        _OutData.EndGroupRec= AUTO_12_GROUP;
    }
    sendData();

}
void Recorder::Type_CheckLead()
{
    QString tem=NULL;
    tem.clear();





    if(Group_LEAD_draw==1 && choose_mode=="AUTO 6" )
    {
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","9","check L,R"));
        tem.append(RD_TTEXTVerticalPosition(I_OFFSET_Annotation)); //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","9","check F,R"));
        tem.append(RD_TTEXTVerticalPosition(II_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","1"," "));
        tem.append(RD_TTEXTVerticalPosition(III_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("131","1"," "));
        tem.append(RD_TTEXTVerticalPosition(AVR_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("132","1"," "));
        tem.append(RD_TTEXTVerticalPosition(AVL_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("133","1"," "));
        tem.append(RD_TTEXTVerticalPosition(AVF_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        //SendGroup(6,1);
    }
    else if(Group_LEAD_draw==2 && choose_mode=="AUTO 6")
    {
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","8","check C1"));
        tem.append(RD_TTEXTVerticalPosition(I_OFFSET_Annotation)); //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","8","check C2"));
        tem.append(RD_TTEXTVerticalPosition(II_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","8","check C3"));
        tem.append(RD_TTEXTVerticalPosition(III_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("131","8","check C4"));
        tem.append(RD_TTEXTVerticalPosition(AVR_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("132","8","check C5"));
        tem.append(RD_TTEXTVerticalPosition(AVL_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("133","8","check C6"));
        tem.append(RD_TTEXTVerticalPosition(AVF_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        //SendGroup(6,1);
    }
    if(Group_LEAD_draw==1 && choose_mode=="AUTO 3" )
    {
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","9","check L,R"));
        tem.append(RD_TTEXTVerticalPosition(I_OFFSET_Annotation)); //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","9","check F,R"));
        tem.append(RD_TTEXTVerticalPosition(II_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","1"," "));
        tem.append(RD_TTEXTVerticalPosition(III_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
    }
    else if(Group_LEAD_draw==2 && choose_mode=="AUTO 3")
    {
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","1"," "));
        tem.append(RD_TTEXTVerticalPosition(I_OFFSET_Annotation)); //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","1"," "));
        tem.append(RD_TTEXTVerticalPosition(II_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","1"," "));
        tem.append(RD_TTEXTVerticalPosition(III_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
    }
    else if(Group_LEAD_draw==3 && choose_mode=="AUTO 3")
    {
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","8","check C1"));
        tem.append(RD_TTEXTVerticalPosition(I_OFFSET_Annotation)); //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","8","check C2"));
        tem.append(RD_TTEXTVerticalPosition(II_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","8","check C3"));
        tem.append(RD_TTEXTVerticalPosition(III_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
    }
    else if(Group_LEAD_draw==4 && choose_mode=="AUTO 3")
    {
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","8","check C4"));
        tem.append(RD_TTEXTVerticalPosition(I_OFFSET_Annotation)); //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","8","check C5"));
        tem.append(RD_TTEXTVerticalPosition(II_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","8","check C6"));
        tem.append(RD_TTEXTVerticalPosition(III_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
    }
    data_rec.append(QByteArray::fromHex(tem.toLatin1()));
    size=size+tem.size();

    tem.clear();


    tem.append(29);
    tem.append(24);
    tem.append(0xc0);
    tem.append(64);
    tem.append(0xc0);
    tem.append(64);
    tem.append(0xc0);
    tem.append(64);
    tem.append(0xc0);
    tem.append(64);
    tem.append(0xc0);
    tem.append(64);
    tem.append(0xc0);
    tem.append(64);
    tem.append(0xc0);
    tem.append(64);
    tem.append(0xc0);
    tem.append(64);
    tem.append(0xc0);
    tem.append(64);
    tem.append(0xc0);
    tem.append(64);
    tem.append(0xc0);
    tem.append(64);
    tem.append(0xc0);
    tem.append(64);
    data_rec.append(tem.toLatin1());
    size=size+tem.size();


}
void Recorder:: Annotation(char Number_LEAD,char Group_LEAD,char Pluse_Lead)
{
    QString tem=NULL;
      QByteArray test1;
    tem.clear();

    if(Review_mode==true)
    {
        Pluse_Lead=0;
    }

    if(first==1)
    {
        //    first++;

        tem.append(RD_StopRecording(BUFFERED));
        tem.append(RD_ClearPage());
        tem.append(RD_TimeUnits_TimeAxisScale_SampleThrouput(SECONDS,rec_speed,"2400"));

        if (Number_LEAD+Pluse_Lead>=12) tem.append(RD_SetTrace(";",true,"0",THIN,"1","400"));
        else  tem.append(RD_SetTrace(";",false,"0",THIN,"1","400"));
        if (Number_LEAD+Pluse_Lead>=11) tem.append(RD_SetTrace(":",true,"0",THIN,"1","400"));
        else  tem.append(RD_SetTrace(":",false,"0",THIN,"1","400"));
        if (Number_LEAD+Pluse_Lead>=10) tem.append(RD_SetTrace("9",true,"0",THIN,"1","400"));
        else  tem.append(RD_SetTrace("9",false,"0",THIN,"1","400"));
        if (Number_LEAD+Pluse_Lead>=9) tem.append(RD_SetTrace("8",true,"0",THIN,"1","400"));
        else  tem.append(RD_SetTrace("8",false,"0",THIN,"1","400"));
        if (Number_LEAD+Pluse_Lead>=8) tem.append(RD_SetTrace("7",true,"0",THIN,"1","400"));
        else  tem.append(RD_SetTrace("7",false,"0",THIN,"1","400"));
        if (Number_LEAD+Pluse_Lead>=7) tem.append(RD_SetTrace("6",true,"0",THIN,"1","400"));
        else  tem.append(RD_SetTrace("6",false,"0",THIN,"1","400"));
        if (Number_LEAD+Pluse_Lead>=6) tem.append(RD_SetTrace("5",true,"0",THIN,"1","400"));
        else  tem.append(RD_SetTrace("5",false,"0",THIN,"1","400"));
        if (Number_LEAD+Pluse_Lead>=5) tem.append(RD_SetTrace("4",true,"0",THIN,"1","400"));
        else  tem.append(RD_SetTrace("4",false,"0",THIN,"1","400"));
        if(Number_LEAD+Pluse_Lead>=4)  tem.append(RD_SetTrace("3",true,"0",THIN,"1","400"));
        else  tem.append(RD_SetTrace("3",false,"0",THIN,"1","400"));
        if(Number_LEAD+Pluse_Lead>=3)  tem.append(RD_SetTrace("2",true,"0",THIN,"1","400"));
        else  tem.append(RD_SetTrace("2",false,"0",THIN,"1","400"));
        if(Number_LEAD+Pluse_Lead>=2)  tem.append(RD_SetTrace("1",true,"0",THIN,"1","400"));
        else  tem.append(RD_SetTrace("1",false,"0",THIN,"1","400"));
        if(Number_LEAD+Pluse_Lead>=1)  tem.append(RD_SetTrace("0",true,"0",THIN,"1","400"));
        else  tem.append(RD_SetTrace("0",false,"0",THIN,"1","400"));
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_StartRecording(REPORT));
        data_rec.append(QByteArray::fromHex(tem.toLatin1()));
        size=size+tem.size();
    }


    tem.clear();
    if(Number_LEAD==12 && Group_LEAD==0  )
    {
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","3","I  "));
        tem.append(RD_TTEXTVerticalPosition(I_OFFSET_Annotation)); //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","3","II "));
        tem.append(RD_TTEXTVerticalPosition(II_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","3","III"));
        tem.append(RD_TTEXTVerticalPosition(III_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("131","3","aVR"));
        tem.append(RD_TTEXTVerticalPosition(AVR_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("132","3","aVL"));
        tem.append(RD_TTEXTVerticalPosition(AVL_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("133","3","aVF"));
        tem.append(RD_TTEXTVerticalPosition(AVF_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        //SendGroup(6,1);
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("134","3","V1 "));
        tem.append(RD_TTEXTVerticalPosition(V1_OFFSET_Annotation)); //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("135","3","V2 "));
        tem.append(RD_TTEXTVerticalPosition(V2_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("136","3","V3 "));
        tem.append(RD_TTEXTVerticalPosition(V3_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("137","3","V4 "));
        tem.append(RD_TTEXTVerticalPosition(V4_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("138","3","V5 "));
        tem.append(RD_TTEXTVerticalPosition(V5_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("139","3","V6 "));
        tem.append(RD_TTEXTVerticalPosition(V6_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        //SendGroup(6,1);


    }
    else if(Number_LEAD==6 && Group_LEAD==1  )
    {

        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","3","I  "));
        tem.append(RD_TTEXTVerticalPosition(I_OFFSET_Annotation)); //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","3","II "));
        tem.append(RD_TTEXTVerticalPosition(II_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","3","III"));
        tem.append(RD_TTEXTVerticalPosition(III_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("131","3","aVR"));
        tem.append(RD_TTEXTVerticalPosition(AVR_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("132","3","aVL"));
        tem.append(RD_TTEXTVerticalPosition(AVL_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("133","3","aVF"));
        tem.append(RD_TTEXTVerticalPosition(AVF_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","3","I  "));
        tem.append(RD_TTEXTVerticalPosition(I_OFFSET_Annotation)); //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","3","II "));
        tem.append(RD_TTEXTVerticalPosition(II_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","3","III"));
        tem.append(RD_TTEXTVerticalPosition(III_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("131","3","aVR"));
        tem.append(RD_TTEXTVerticalPosition(AVR_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("132","3","aVL"));
        tem.append(RD_TTEXTVerticalPosition(AVL_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("133","3","aVF"));
        tem.append(RD_TTEXTVerticalPosition(AVF_OFFSET_Annotation)); //+ 115 //This position is for before TextElement


        if(Pluse_Lead!=0 && REC_State==REC_ISSTART)
        {
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
            if(ReferenceLead[0]==0)tem.append(RD_SelectDefineTextElement("134","3","I  "));
            else if(ReferenceLead[0]==1)tem.append(RD_SelectDefineTextElement("134","3","II "));
            else if(ReferenceLead[0]==2)tem.append(RD_SelectDefineTextElement("134","3","V1 "));
            else if(ReferenceLead[0]==3)tem.append(RD_SelectDefineTextElement("134","3","V2 "));
            else if(ReferenceLead[0]==4)tem.append(RD_SelectDefineTextElement("134","3","V3 "));
            else if(ReferenceLead[0]==5)tem.append(RD_SelectDefineTextElement("134","3","V4 "));
            else if(ReferenceLead[0]==6)tem.append(RD_SelectDefineTextElement("134","3","V5 "));
            else if(ReferenceLead[0]==7)tem.append(RD_SelectDefineTextElement("134","3","V6 "));
            else if(ReferenceLead[0]==8)tem.append(RD_SelectDefineTextElement("134","3","III"));
            else if(ReferenceLead[0]==9)tem.append(RD_SelectDefineTextElement("134","3","aVR"));
            else if(ReferenceLead[0]==10)tem.append(RD_SelectDefineTextElement("134","3","aVL"));
            else if(ReferenceLead[0]==11)tem.append(RD_SelectDefineTextElement("134","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
            if(ReferenceLead[1]==0)tem.append(RD_SelectDefineTextElement("135","3","I  "));
            else if(ReferenceLead[1]==1)tem.append(RD_SelectDefineTextElement("135","3","II "));
            else if(ReferenceLead[1]==2)tem.append(RD_SelectDefineTextElement("135","3","V1 "));
            else if(ReferenceLead[1]==3)tem.append(RD_SelectDefineTextElement("135","3","V2 "));
            else if(ReferenceLead[1]==4)tem.append(RD_SelectDefineTextElement("135","3","V3 "));
            else if(ReferenceLead[1]==5)tem.append(RD_SelectDefineTextElement("135","3","V4 "));
            else if(ReferenceLead[1]==6)tem.append(RD_SelectDefineTextElement("135","3","V5 "));
            else if(ReferenceLead[1]==7)tem.append(RD_SelectDefineTextElement("135","3","V6 "));
            else if(ReferenceLead[1]==8)tem.append(RD_SelectDefineTextElement("135","3","III"));
            else if(ReferenceLead[1]==9)tem.append(RD_SelectDefineTextElement("135","3","aVR"));
            else if(ReferenceLead[1]==10)tem.append(RD_SelectDefineTextElement("135","3","aVL"));
            else if(ReferenceLead[1]==11)tem.append(RD_SelectDefineTextElement("135","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse1_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
            if(ReferenceLead[2]==0)tem.append(RD_SelectDefineTextElement("136","3","I  "));
            else if(ReferenceLead[2]==1)tem.append(RD_SelectDefineTextElement("136","3","II "));
            else if(ReferenceLead[2]==2)tem.append(RD_SelectDefineTextElement("136","3","V1 "));
            else if(ReferenceLead[2]==3)tem.append(RD_SelectDefineTextElement("136","3","V2 "));
            else if(ReferenceLead[2]==4)tem.append(RD_SelectDefineTextElement("136","3","V3 "));
            else if(ReferenceLead[2]==5)tem.append(RD_SelectDefineTextElement("136","3","V4 "));
            else if(ReferenceLead[2]==6)tem.append(RD_SelectDefineTextElement("136","3","V5 "));
            else if(ReferenceLead[2]==7)tem.append(RD_SelectDefineTextElement("136","3","V6 "));
            else if(ReferenceLead[2]==8)tem.append(RD_SelectDefineTextElement("136","3","III"));
            else if(ReferenceLead[2]==9)tem.append(RD_SelectDefineTextElement("136","3","aVR"));
            else if(ReferenceLead[2]==10)tem.append(RD_SelectDefineTextElement("136","3","aVL"));
            else if(ReferenceLead[2]==11)tem.append(RD_SelectDefineTextElement("136","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse2_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        }

    }

    else if(Number_LEAD==6 && Group_LEAD==2 )
    {
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","3","V1 "));
        tem.append(RD_TTEXTVerticalPosition(V1_OFFSET_Annotation)); //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","3","V2 "));
        tem.append(RD_TTEXTVerticalPosition(V2_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","3","V3 "));
        tem.append(RD_TTEXTVerticalPosition(V3_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("131","3","V4 "));
        tem.append(RD_TTEXTVerticalPosition(V4_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("132","3","V5 "));
        tem.append(RD_TTEXTVerticalPosition(V5_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("133","3","V6 "));
        tem.append(RD_TTEXTVerticalPosition(V6_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","3","V1 "));
        tem.append(RD_TTEXTVerticalPosition(V1_OFFSET_Annotation)); //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","3","V2 "));
        tem.append(RD_TTEXTVerticalPosition(V2_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","3","V3 "));
        tem.append(RD_TTEXTVerticalPosition(V3_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("131","3","V4 "));
        tem.append(RD_TTEXTVerticalPosition(V4_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("132","3","V5 "));
        tem.append(RD_TTEXTVerticalPosition(V5_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("133","3","V6 "));
        tem.append(RD_TTEXTVerticalPosition(V6_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        //SendGroup(6,1);
        if(Pluse_Lead!=0 && REC_State==REC_ISSTART)
        {
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
            if(ReferenceLead[0]==0)tem.append(RD_SelectDefineTextElement("134","3","I  "));
            else if(ReferenceLead[0]==1)tem.append(RD_SelectDefineTextElement("134","3","II "));
            else if(ReferenceLead[0]==2)tem.append(RD_SelectDefineTextElement("134","3","V1 "));
            else if(ReferenceLead[0]==3)tem.append(RD_SelectDefineTextElement("134","3","V2 "));
            else if(ReferenceLead[0]==4)tem.append(RD_SelectDefineTextElement("134","3","V3 "));
            else if(ReferenceLead[0]==5)tem.append(RD_SelectDefineTextElement("134","3","V4 "));
            else if(ReferenceLead[0]==6)tem.append(RD_SelectDefineTextElement("134","3","V5 "));
            else if(ReferenceLead[0]==7)tem.append(RD_SelectDefineTextElement("134","3","V6 "));
            else if(ReferenceLead[0]==8)tem.append(RD_SelectDefineTextElement("134","3","III"));
            else if(ReferenceLead[0]==9)tem.append(RD_SelectDefineTextElement("134","3","aVR"));
            else if(ReferenceLead[0]==10)tem.append(RD_SelectDefineTextElement("134","3","aVL"));
            else if(ReferenceLead[0]==11)tem.append(RD_SelectDefineTextElement("134","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
            if(ReferenceLead[1]==0)tem.append(RD_SelectDefineTextElement("135","3","I  "));
            else if(ReferenceLead[1]==1)tem.append(RD_SelectDefineTextElement("135","3","II "));
            else if(ReferenceLead[1]==2)tem.append(RD_SelectDefineTextElement("135","3","V1 "));
            else if(ReferenceLead[1]==3)tem.append(RD_SelectDefineTextElement("135","3","V2 "));
            else if(ReferenceLead[1]==4)tem.append(RD_SelectDefineTextElement("135","3","V3 "));
            else if(ReferenceLead[1]==5)tem.append(RD_SelectDefineTextElement("135","3","V4 "));
            else if(ReferenceLead[1]==6)tem.append(RD_SelectDefineTextElement("135","3","V5 "));
            else if(ReferenceLead[1]==7)tem.append(RD_SelectDefineTextElement("135","3","V6 "));
            else if(ReferenceLead[1]==8)tem.append(RD_SelectDefineTextElement("135","3","III"));
            else if(ReferenceLead[1]==9)tem.append(RD_SelectDefineTextElement("135","3","aVR"));
            else if(ReferenceLead[1]==10)tem.append(RD_SelectDefineTextElement("135","3","aVL"));
            else if(ReferenceLead[1]==11)tem.append(RD_SelectDefineTextElement("135","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse1_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
            if(ReferenceLead[2]==0)tem.append(RD_SelectDefineTextElement("136","3","I  "));
            else if(ReferenceLead[2]==1)tem.append(RD_SelectDefineTextElement("136","3","II "));
            else if(ReferenceLead[2]==2)tem.append(RD_SelectDefineTextElement("136","3","V1 "));
            else if(ReferenceLead[2]==3)tem.append(RD_SelectDefineTextElement("136","3","V2 "));
            else if(ReferenceLead[2]==4)tem.append(RD_SelectDefineTextElement("136","3","V3 "));
            else if(ReferenceLead[2]==5)tem.append(RD_SelectDefineTextElement("136","3","V4 "));
            else if(ReferenceLead[2]==6)tem.append(RD_SelectDefineTextElement("136","3","V5 "));
            else if(ReferenceLead[2]==7)tem.append(RD_SelectDefineTextElement("136","3","V6 "));
            else if(ReferenceLead[2]==8)tem.append(RD_SelectDefineTextElement("136","3","III"));
            else if(ReferenceLead[2]==9)tem.append(RD_SelectDefineTextElement("136","3","aVR"));
            else if(ReferenceLead[2]==10)tem.append(RD_SelectDefineTextElement("136","3","aVL"));
            else if(ReferenceLead[2]==11)tem.append(RD_SelectDefineTextElement("136","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse2_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        }
    }
    else if(Number_LEAD==3 && Group_LEAD==1 )
    {

        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","3","I  "));
        tem.append(RD_TTEXTVerticalPosition(I_OFFSET_Annotation)); //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","3","II "));
        tem.append(RD_TTEXTVerticalPosition(II_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","3","III"));
        tem.append(RD_TTEXTVerticalPosition(III_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","3","I  "));
        tem.append(RD_TTEXTVerticalPosition(I_OFFSET_Annotation)); //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","3","II "));
        tem.append(RD_TTEXTVerticalPosition(II_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","3","III"));
        tem.append(RD_TTEXTVerticalPosition(III_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        if(Pluse_Lead!=0 && REC_State==REC_ISSTART)
        {
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
                  if(ReferenceLead[0]==0)tem.append(RD_SelectDefineTextElement("131","3","I  "));
             else if(ReferenceLead[0]==1)tem.append(RD_SelectDefineTextElement("131","3","II "));
             else if(ReferenceLead[0]==2)tem.append(RD_SelectDefineTextElement("131","3","V1 "));
             else if(ReferenceLead[0]==3)tem.append(RD_SelectDefineTextElement("131","3","V2 "));
             else if(ReferenceLead[0]==4)tem.append(RD_SelectDefineTextElement("131","3","V3 "));
             else if(ReferenceLead[0]==5)tem.append(RD_SelectDefineTextElement("131","3","V4 "));
             else if(ReferenceLead[0]==6)tem.append(RD_SelectDefineTextElement("131","3","V5 "));
             else if(ReferenceLead[0]==7)tem.append(RD_SelectDefineTextElement("131","3","V6 "));
             else if(ReferenceLead[0]==8)tem.append(RD_SelectDefineTextElement("131","3","III"));
             else if(ReferenceLead[0]==9)tem.append(RD_SelectDefineTextElement("131","3","aVR"));
            else if(ReferenceLead[0]==10)tem.append(RD_SelectDefineTextElement("131","3","aVL"));
            else if(ReferenceLead[0]==11)tem.append(RD_SelectDefineTextElement("131","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
            if(ReferenceLead[1]==0)tem.append(RD_SelectDefineTextElement("132","3","I  "));
            else if(ReferenceLead[1]==1)tem.append(RD_SelectDefineTextElement("132","3","II "));
            else if(ReferenceLead[1]==2)tem.append(RD_SelectDefineTextElement("132","3","V1 "));
            else if(ReferenceLead[1]==3)tem.append(RD_SelectDefineTextElement("132","3","V2 "));
            else if(ReferenceLead[1]==4)tem.append(RD_SelectDefineTextElement("132","3","V3 "));
            else if(ReferenceLead[1]==5)tem.append(RD_SelectDefineTextElement("132","3","V4 "));
            else if(ReferenceLead[1]==6)tem.append(RD_SelectDefineTextElement("132","3","V5 "));
            else if(ReferenceLead[1]==7)tem.append(RD_SelectDefineTextElement("132","3","V6 "));
            else if(ReferenceLead[1]==8)tem.append(RD_SelectDefineTextElement("132","3","III"));
            else if(ReferenceLead[1]==9)tem.append(RD_SelectDefineTextElement("132","3","aVR"));
            else if(ReferenceLead[1]==10)tem.append(RD_SelectDefineTextElement("132","3","aVL"));
            else if(ReferenceLead[1]==11)tem.append(RD_SelectDefineTextElement("132","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse1_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
            if(ReferenceLead[2]==0)tem.append(RD_SelectDefineTextElement("133","3","I  "));
            else if(ReferenceLead[2]==1)tem.append(RD_SelectDefineTextElement("133","3","II "));
            else if(ReferenceLead[2]==2)tem.append(RD_SelectDefineTextElement("133","3","V1 "));
            else if(ReferenceLead[2]==3)tem.append(RD_SelectDefineTextElement("133","3","V2 "));
            else if(ReferenceLead[2]==4)tem.append(RD_SelectDefineTextElement("133","3","V3 "));
            else if(ReferenceLead[2]==5)tem.append(RD_SelectDefineTextElement("133","3","V4 "));
            else if(ReferenceLead[2]==6)tem.append(RD_SelectDefineTextElement("133","3","V5 "));
            else if(ReferenceLead[2]==7)tem.append(RD_SelectDefineTextElement("133","3","V6 "));
            else if(ReferenceLead[2]==8)tem.append(RD_SelectDefineTextElement("133","3","III"));
            else if(ReferenceLead[2]==9)tem.append(RD_SelectDefineTextElement("133","3","aVR"));
            else if(ReferenceLead[2]==10)tem.append(RD_SelectDefineTextElement("133","3","aVL"));
            else if(ReferenceLead[2]==11)tem.append(RD_SelectDefineTextElement("133","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse2_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        }
    }

    else if(Number_LEAD==3 && Group_LEAD==2)
    {
        // space_Qstring(5,false);
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","3","aVR"));
        tem.append(RD_TTEXTVerticalPosition(AVR_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","3","aVL"));
        tem.append(RD_TTEXTVerticalPosition(AVL_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","3","aVF"));
        tem.append(RD_TTEXTVerticalPosition(AVF_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","3","aVR"));
        tem.append(RD_TTEXTVerticalPosition(AVR_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","3","aVL"));
        tem.append(RD_TTEXTVerticalPosition(AVL_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","3","aVF"));
        tem.append(RD_TTEXTVerticalPosition(AVF_OFFSET_Annotation)); //+ 115 //This position is for before TextElement


        if(Pluse_Lead!=0 && REC_State==REC_ISSTART)
        {
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
            if(ReferenceLead[0]==0)tem.append(RD_SelectDefineTextElement("131","3","I  "));
            else if(ReferenceLead[0]==1)tem.append(RD_SelectDefineTextElement("131","3","II "));
            else if(ReferenceLead[0]==2)tem.append(RD_SelectDefineTextElement("131","3","V1 "));
            else if(ReferenceLead[0]==3)tem.append(RD_SelectDefineTextElement("131","3","V2 "));
            else if(ReferenceLead[0]==4)tem.append(RD_SelectDefineTextElement("131","3","V3 "));
            else if(ReferenceLead[0]==5)tem.append(RD_SelectDefineTextElement("131","3","V4 "));
            else if(ReferenceLead[0]==6)tem.append(RD_SelectDefineTextElement("131","3","V5 "));
            else if(ReferenceLead[0]==7)tem.append(RD_SelectDefineTextElement("131","3","V6 "));
            else if(ReferenceLead[0]==8)tem.append(RD_SelectDefineTextElement("131","3","III"));
            else if(ReferenceLead[0]==9)tem.append(RD_SelectDefineTextElement("131","3","aVR"));
            else if(ReferenceLead[0]==10)tem.append(RD_SelectDefineTextElement("131","3","aVL"));
            else if(ReferenceLead[0]==11)tem.append(RD_SelectDefineTextElement("131","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
            if(ReferenceLead[1]==0)tem.append(RD_SelectDefineTextElement("132","3","I  "));
            else if(ReferenceLead[1]==1)tem.append(RD_SelectDefineTextElement("132","3","II "));
            else if(ReferenceLead[1]==2)tem.append(RD_SelectDefineTextElement("132","3","V1 "));
            else if(ReferenceLead[1]==3)tem.append(RD_SelectDefineTextElement("132","3","V2 "));
            else if(ReferenceLead[1]==4)tem.append(RD_SelectDefineTextElement("132","3","V3 "));
            else if(ReferenceLead[1]==5)tem.append(RD_SelectDefineTextElement("132","3","V4 "));
            else if(ReferenceLead[1]==6)tem.append(RD_SelectDefineTextElement("132","3","V5 "));
            else if(ReferenceLead[1]==7)tem.append(RD_SelectDefineTextElement("132","3","V6 "));
            else if(ReferenceLead[1]==8)tem.append(RD_SelectDefineTextElement("132","3","III"));
            else if(ReferenceLead[1]==9)tem.append(RD_SelectDefineTextElement("132","3","aVR"));
            else if(ReferenceLead[1]==10)tem.append(RD_SelectDefineTextElement("132","3","aVL"));
            else if(ReferenceLead[1]==11)tem.append(RD_SelectDefineTextElement("132","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse1_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
            if(ReferenceLead[2]==0)tem.append(RD_SelectDefineTextElement("133","3","I  "));
            else if(ReferenceLead[2]==1)tem.append(RD_SelectDefineTextElement("133","3","II "));
            else if(ReferenceLead[2]==2)tem.append(RD_SelectDefineTextElement("133","3","V1 "));
            else if(ReferenceLead[2]==3)tem.append(RD_SelectDefineTextElement("133","3","V2 "));
            else if(ReferenceLead[2]==4)tem.append(RD_SelectDefineTextElement("133","3","V3 "));
            else if(ReferenceLead[2]==5)tem.append(RD_SelectDefineTextElement("133","3","V4 "));
            else if(ReferenceLead[2]==6)tem.append(RD_SelectDefineTextElement("133","3","V5 "));
            else if(ReferenceLead[2]==7)tem.append(RD_SelectDefineTextElement("133","3","V6 "));
            else if(ReferenceLead[2]==8)tem.append(RD_SelectDefineTextElement("133","3","III"));
            else if(ReferenceLead[2]==9)tem.append(RD_SelectDefineTextElement("133","3","aVR"));
            else if(ReferenceLead[2]==10)tem.append(RD_SelectDefineTextElement("133","3","aVL"));
            else if(ReferenceLead[2]==11)tem.append(RD_SelectDefineTextElement("133","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse2_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        }
        //SendGroup(3,2);
    }
    else if(Number_LEAD==3 && Group_LEAD==3)
    {
        //space_Qstring(5,false);
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","3","V1 "));
        tem.append(RD_TTEXTVerticalPosition(V1_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","3","V2 "));
        tem.append(RD_TTEXTVerticalPosition(V2_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","3","V3 "));
        tem.append(RD_TTEXTVerticalPosition(V3_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","3","V1 "));
        tem.append(RD_TTEXTVerticalPosition(V1_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","3","V2 "));
        tem.append(RD_TTEXTVerticalPosition(V2_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","3","V3 "));
        tem.append(RD_TTEXTVerticalPosition(V3_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        if(Pluse_Lead!=0 && REC_State==REC_ISSTART)
        {
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
            if(ReferenceLead[0]==0)tem.append(RD_SelectDefineTextElement("131","3","I  "));
            else if(ReferenceLead[0]==1)tem.append(RD_SelectDefineTextElement("131","3","II "));
            else if(ReferenceLead[0]==2)tem.append(RD_SelectDefineTextElement("131","3","V1 "));
            else if(ReferenceLead[0]==3)tem.append(RD_SelectDefineTextElement("131","3","V2 "));
            else if(ReferenceLead[0]==4)tem.append(RD_SelectDefineTextElement("131","3","V3 "));
            else if(ReferenceLead[0]==5)tem.append(RD_SelectDefineTextElement("131","3","V4 "));
            else if(ReferenceLead[0]==6)tem.append(RD_SelectDefineTextElement("131","3","V5 "));
            else if(ReferenceLead[0]==7)tem.append(RD_SelectDefineTextElement("131","3","V6 "));
            else if(ReferenceLead[0]==8)tem.append(RD_SelectDefineTextElement("131","3","III"));
            else if(ReferenceLead[0]==9)tem.append(RD_SelectDefineTextElement("131","3","aVR"));
            else if(ReferenceLead[0]==10)tem.append(RD_SelectDefineTextElement("131","3","aVL"));
            else if(ReferenceLead[0]==11)tem.append(RD_SelectDefineTextElement("131","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
            if(ReferenceLead[1]==0)tem.append(RD_SelectDefineTextElement("132","3","I  "));
            else if(ReferenceLead[1]==1)tem.append(RD_SelectDefineTextElement("132","3","II "));
            else if(ReferenceLead[1]==2)tem.append(RD_SelectDefineTextElement("132","3","V1 "));
            else if(ReferenceLead[1]==3)tem.append(RD_SelectDefineTextElement("132","3","V2 "));
            else if(ReferenceLead[1]==4)tem.append(RD_SelectDefineTextElement("132","3","V3 "));
            else if(ReferenceLead[1]==5)tem.append(RD_SelectDefineTextElement("132","3","V4 "));
            else if(ReferenceLead[1]==6)tem.append(RD_SelectDefineTextElement("132","3","V5 "));
            else if(ReferenceLead[1]==7)tem.append(RD_SelectDefineTextElement("132","3","V6 "));
            else if(ReferenceLead[1]==8)tem.append(RD_SelectDefineTextElement("132","3","III"));
            else if(ReferenceLead[1]==9)tem.append(RD_SelectDefineTextElement("132","3","aVR"));
            else if(ReferenceLead[1]==10)tem.append(RD_SelectDefineTextElement("132","3","aVL"));
            else if(ReferenceLead[1]==11)tem.append(RD_SelectDefineTextElement("132","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse1_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
            if(ReferenceLead[2]==0)tem.append(RD_SelectDefineTextElement("133","3","I  "));
            else if(ReferenceLead[2]==1)tem.append(RD_SelectDefineTextElement("133","3","II "));
            else if(ReferenceLead[2]==2)tem.append(RD_SelectDefineTextElement("133","3","V1 "));
            else if(ReferenceLead[2]==3)tem.append(RD_SelectDefineTextElement("133","3","V2 "));
            else if(ReferenceLead[2]==4)tem.append(RD_SelectDefineTextElement("133","3","V3 "));
            else if(ReferenceLead[2]==5)tem.append(RD_SelectDefineTextElement("133","3","V4 "));
            else if(ReferenceLead[2]==6)tem.append(RD_SelectDefineTextElement("133","3","V5 "));
            else if(ReferenceLead[2]==7)tem.append(RD_SelectDefineTextElement("133","3","V6 "));
            else if(ReferenceLead[2]==8)tem.append(RD_SelectDefineTextElement("133","3","III"));
            else if(ReferenceLead[2]==9)tem.append(RD_SelectDefineTextElement("133","3","aVR"));
            else if(ReferenceLead[2]==10)tem.append(RD_SelectDefineTextElement("133","3","aVL"));
            else if(ReferenceLead[2]==11)tem.append(RD_SelectDefineTextElement("133","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse2_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        }
        //SendGroup(3,3);
    }
    else if(Number_LEAD==3 && Group_LEAD==4)
    {
        //space_Qstring(5,false);
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","3","V4 "));
        tem.append(RD_TTEXTVerticalPosition(V4_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","3","V5 "));
        tem.append(RD_TTEXTVerticalPosition(V5_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","3","V6 "));
        tem.append(RD_TTEXTVerticalPosition(V6_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("128","3","V4 "));
        tem.append(RD_TTEXTVerticalPosition(V4_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("129","3","V5 "));
        tem.append(RD_TTEXTVerticalPosition(V5_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("130","3","V6 "));
        tem.append(RD_TTEXTVerticalPosition(V6_OFFSET_Annotation)); //+ 115 //This position is for before TextElement

        if(Pluse_Lead!=0 && REC_State==REC_ISSTART)
        {
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
            if(ReferenceLead[0]==0)tem.append(RD_SelectDefineTextElement("131","3","I  "));
            else if(ReferenceLead[0]==1)tem.append(RD_SelectDefineTextElement("131","3","II "));
            else if(ReferenceLead[0]==2)tem.append(RD_SelectDefineTextElement("131","3","V1 "));
            else if(ReferenceLead[0]==3)tem.append(RD_SelectDefineTextElement("131","3","V2 "));
            else if(ReferenceLead[0]==4)tem.append(RD_SelectDefineTextElement("131","3","V3 "));
            else if(ReferenceLead[0]==5)tem.append(RD_SelectDefineTextElement("131","3","V4 "));
            else if(ReferenceLead[0]==6)tem.append(RD_SelectDefineTextElement("131","3","V5 "));
            else if(ReferenceLead[0]==7)tem.append(RD_SelectDefineTextElement("131","3","V6 "));
            else if(ReferenceLead[0]==8)tem.append(RD_SelectDefineTextElement("131","3","III"));
            else if(ReferenceLead[0]==9)tem.append(RD_SelectDefineTextElement("131","3","aVR"));
            else if(ReferenceLead[0]==10)tem.append(RD_SelectDefineTextElement("131","3","aVL"));
            else if(ReferenceLead[0]==11)tem.append(RD_SelectDefineTextElement("131","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
            if(ReferenceLead[1]==0)tem.append(RD_SelectDefineTextElement("132","3","I  "));
            else if(ReferenceLead[1]==1)tem.append(RD_SelectDefineTextElement("132","3","II "));
            else if(ReferenceLead[1]==2)tem.append(RD_SelectDefineTextElement("132","3","V1 "));
            else if(ReferenceLead[1]==3)tem.append(RD_SelectDefineTextElement("132","3","V2 "));
            else if(ReferenceLead[1]==4)tem.append(RD_SelectDefineTextElement("132","3","V3 "));
            else if(ReferenceLead[1]==5)tem.append(RD_SelectDefineTextElement("132","3","V4 "));
            else if(ReferenceLead[1]==6)tem.append(RD_SelectDefineTextElement("132","3","V5 "));
            else if(ReferenceLead[1]==7)tem.append(RD_SelectDefineTextElement("132","3","V6 "));
            else if(ReferenceLead[1]==8)tem.append(RD_SelectDefineTextElement("132","3","III"));
            else if(ReferenceLead[1]==9)tem.append(RD_SelectDefineTextElement("132","3","aVR"));
            else if(ReferenceLead[1]==10)tem.append(RD_SelectDefineTextElement("132","3","aVL"));
            else if(ReferenceLead[1]==11)tem.append(RD_SelectDefineTextElement("132","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse1_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
            if(ReferenceLead[2]==0)tem.append(RD_SelectDefineTextElement("133","3","I  "));
            else if(ReferenceLead[2]==1)tem.append(RD_SelectDefineTextElement("133","3","II "));
            else if(ReferenceLead[2]==2)tem.append(RD_SelectDefineTextElement("133","3","V1 "));
            else if(ReferenceLead[2]==3)tem.append(RD_SelectDefineTextElement("133","3","V2 "));
            else if(ReferenceLead[2]==4)tem.append(RD_SelectDefineTextElement("133","3","V3 "));
            else if(ReferenceLead[2]==5)tem.append(RD_SelectDefineTextElement("133","3","V4 "));
            else if(ReferenceLead[2]==6)tem.append(RD_SelectDefineTextElement("133","3","V5 "));
            else if(ReferenceLead[2]==7)tem.append(RD_SelectDefineTextElement("133","3","V6 "));
            else if(ReferenceLead[2]==8)tem.append(RD_SelectDefineTextElement("133","3","III"));
            else if(ReferenceLead[2]==9)tem.append(RD_SelectDefineTextElement("133","3","aVR"));
            else if(ReferenceLead[2]==10)tem.append(RD_SelectDefineTextElement("133","3","aVL"));
            else if(ReferenceLead[2]==11)tem.append(RD_SelectDefineTextElement("133","3","aVF"));
            tem.append(RD_TTEXTVerticalPosition(Pluse2_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        }
        //SendGroup(3,4);
    }
    else if(Number_LEAD==1)
    {
        //  space_Qstring(5,false);
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        if(Group_LEAD==1)  {tem.append(RD_SelectDefineTextElement("128","3","I  "));}
        else if(Group_LEAD==2)  {tem.append(RD_SelectDefineTextElement("128","3","II "));}
        else if(Group_LEAD==3)  {tem.append(RD_SelectDefineTextElement("128","3","III"));}
        else if(Group_LEAD==4)  {tem.append(RD_SelectDefineTextElement("128","3","aVR"));}
        else if(Group_LEAD==5)  {tem.append(RD_SelectDefineTextElement("128","3","aVL"));}
        else if(Group_LEAD==6)  {tem.append(RD_SelectDefineTextElement("128","3","aVF"));}
        else if(Group_LEAD==7)  {tem.append(RD_SelectDefineTextElement("128","3","V1 "));}
        else if(Group_LEAD==8)  {tem.append(RD_SelectDefineTextElement("128","3","V2 "));}
        else if(Group_LEAD==9)  {tem.append(RD_SelectDefineTextElement("128","3","V3 "));}
        else if(Group_LEAD==10) {tem.append(RD_SelectDefineTextElement("128","3","V4 "));}
        else if(Group_LEAD==11) {tem.append(RD_SelectDefineTextElement("128","3","V5 "));}
        else if(Group_LEAD==12) {tem.append(RD_SelectDefineTextElement("128","3","V6 "));}
        tem.append(RD_TTEXTVerticalPosition(I_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
        tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));


        if(REC_State==REC_ISSTART  || Automode==true )
        {

            if(ReferenceLead[0]==0)tem.append(RD_SelectDefineTextElement("129","3","I  "));
            else if(ReferenceLead[0]==1)tem.append(RD_SelectDefineTextElement("129","3","II "));
            else if(ReferenceLead[0]==2)tem.append(RD_SelectDefineTextElement("129","3","V1 "));
            else if(ReferenceLead[0]==3)tem.append(RD_SelectDefineTextElement("129","3","V2 "));
            else if(ReferenceLead[0]==4)tem.append(RD_SelectDefineTextElement("129","3","V3 "));
            else if(ReferenceLead[0]==5)tem.append(RD_SelectDefineTextElement("129","3","V4 "));
            else if(ReferenceLead[0]==6)tem.append(RD_SelectDefineTextElement("129","3","V5 "));
            else if(ReferenceLead[0]==7)tem.append(RD_SelectDefineTextElement("129","3","V6 "));
            else if(ReferenceLead[0]==8)tem.append(RD_SelectDefineTextElement("129","3","III"));
            else if(ReferenceLead[0]==9)tem.append(RD_SelectDefineTextElement("129","3","aVR"));
            else if(ReferenceLead[0]==10)tem.append(RD_SelectDefineTextElement("129","3","aVL"));
            else if(ReferenceLead[0]==11)tem.append(RD_SelectDefineTextElement("129","3","aVF"));




            tem.append(RD_TTEXTVerticalPosition(Pluse_OFFSET_Annotation));
            tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        }
    }

    data_rec.append(QByteArray::fromHex(tem.toLatin1()));
    size=size+tem.size();

    tem.clear();

    if(Pluse_Lead==0 || (Pluse_Lead==0 && Group_LEAD==1)  || first==1 )//||REC_State==REC_ISSTART
    {
        first++;
        tem.append(29);
        tem.append(24);

        tem.append(0xc0);
        tem.append(64);

        tem.append(0xc0);
        tem.append(64);

        tem.append(0xc0);
        tem.append(64);

        tem.append(0xc0);
        tem.append(64);

        tem.append(0xc0);
        tem.append(64);

        tem.append(0xc0);
        tem.append(64);

        tem.append(0xc0);
        tem.append(64);

        tem.append(0xc0);
        tem.append(64);

        tem.append(0xc0);
        tem.append(64);

        tem.append(0xc0);
        tem.append(64);

        tem.append(0xc0);
        tem.append(64);

        tem.append(0xc0);
        tem.append(64);
        data_rec.append(tem.toLatin1());
         test1.append(tem.toLatin1());
        size=size+tem.size();

        // data_rec.append(space_Qbyte(8));
        //qDebug()<<data_rec.toHex();
        tem.clear();
        //counter_recorder=data_rec.size();

         size_with_header=size;
         space_Qstring(2,false);
    }
    else
    {
        tem.clear();
        if(Number_LEAD==3)
        {

            tem.append(29);
            tem.append(24);
            tem.append(192);//0X0C
            tem.append(64);
            tem.append(192);//0X0C
            tem.append(64);
            tem.append(192);//0X0C
            tem.append(64);
            tem.append(64);//0X0C                                                                                                                                                                                                                                                                                         );//0X0C
            tem.append(64);
            tem.append(64);//0X0C                                                                                                                                                                                                                                                                                         );//0X0C
            tem.append(64);
            tem.append(64);//0X0C                                                                                                                                                                                                                                                                                         );//0X0C
            tem.append(64);
            tem.append(64);//0X0C
            tem.append(64);
            tem.append(64);//0X0C
            tem.append(64);
            tem.append(64);//0X0C                                                                                                                                                                                                                                                                                         );//0X0C
            tem.append(64);
            tem.append(64);//0X0C
            tem.append(64);
            tem.append(64);//0X0C
            tem.append(64);
            tem.append(64);//0X0C                                                                                                                                                                                                                                                                                         );//0X0C
            tem.append(64);
            // tem.append(space_Qstring(5,true));
            QByteArray test=tem.toLatin1();
            //            for(int i=14;i<test.size();i=i+14)
            //            {
            //                test[i+8]=RythmLead[RythmLead_index++];
            //                test[i+9]=RythmLead[RythmLead_index++];
            //            }

            data_rec.append(test);
            size=size+test.size();
        }
        if(Number_LEAD==6)
        {
            tem.append(29);
            tem.append(24);
            tem.append(0xc0);//0X0C
            tem.append(64);
            tem.append(0xc0);//0X0C
            tem.append(64);
            tem.append(0xc0);//0X0C
            tem.append(64);
            tem.append(0xc0);//0X0C
            tem.append(64);
            tem.append(0xc0);//0X0C
            tem.append(64);
            tem.append(0xc0);//0X0C
            tem.append(64);
            tem.append(0x64);//0X0C
            tem.append(64);
            tem.append(0x64);//0X0C
            tem.append(64);
            tem.append(0x64);//0X0C                                                                                                                                                                                                                                                                                         );//0X0C
            tem.append(64);

//            tem.append(QChar(RythmLead[0][RythmLead_index]));
//            tem.append(QChar(RythmLead[0][RythmLead_index+1]));
//            tem.append(QChar(RythmLead[1][RythmLead_index]));
//            tem.append(QChar(RythmLead[1][RythmLead_index+1]));
//            tem.append(QChar(RythmLead[2][RythmLead_index]));
//            tem.append(QChar(RythmLead[2][RythmLead_index+1]));
//            RythmLead_index=RythmLead_index+2;
            tem.append(0x64);//0X0C
            tem.append(64);
            tem.append(0x64);//0X0C
            tem.append(64);
            tem.append(0x64);//0X0C                                                                                                                                                                                                                                                                                         );//0X0C
            tem.append(64);
            // tem.append(space_Qstring(5,true));
            QByteArray test=tem.toLatin1();
            //            for(int i=14;i<test.size();i=i+14)
            //            {
            //                test[i+8]=RythmLead[RythmLead_index++];
            //                test[i+9]=RythmLead[RythmLead_index++];
            //            }

            data_rec.append(test);
            size=size+test.size();
        }
//        else
//        {
//            tem.append(29);
//            tem.append(24);
//            tem.append(0xc0);//0X0C
//            tem.append(64);
//            tem.append(QChar(RythmLead[0][RythmLead_index++]));
//            tem.append(QChar(RythmLead[0][RythmLead_index++]));
//            tem.append(QChar (0));
//            tem.append(104);
//            tem.append(QChar (0));
//            tem.append(104);
//            tem.append(QChar (0));
//            tem.append(104);
//            //tem.append(space_Qstring(5,true));
//            QByteArray test=tem.toLatin1();
//            //            for(int i=14;i<test.size();i=i+14)
//            //            {
//            //                test[i+4]=RythmLead[RythmLead_index++];
//            //                test[i+5]=RythmLead[RythmLead_index++];
//            //            }

//            data_rec.append(test);
//            size=size+test.size();
//        }
    }
    //    if(choose_mode=="AUTO 3" ||choose_mode=="AUTO 6" ||choose_mode=="MANUAL 6"||choose_mode=="MANUAL 3")
    //    {
    // spacetemp=0;
    // spacetemp.append(space_Qbyte(1));
    // data_rec.append(spacetemp);
    // size=size+spacetemp.size();
    //    }
   // space_Qstring(2,false);
}
void Recorder::REC_Test()
{
    QString tem=NULL;
    QString tem1=NULL;
    QByteArray temp=0;
    con=0;
    size=0;
    data_rec.clear();
    con=0;
    size=0;
    //#if (RECORDER_DEVICE==BOARD)
    //file.open(QIODevice::ReadOnly);
    //#endif

    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_SelectCharacter("0"));
    tem.append(RD_VoltageWarningThreshold("10.5"));
    tem.append(RD_VoltageErrorThreshold("10"));
    tem.append(RD_ClearPage());
    tem.append(RD_TimeUnits_TimeAxisScale_SampleThrouput(SECONDS,"25.0","2400"));
    tem.append(RD_SetTrace("5",false,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("4",false,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("3",false,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("2",false,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("1",false,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("0",true,"0",THIN,"1","400"));
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_CursorPosition("54","421"));
    tem.append(RD_SelectDefineTextElement("0","13","RECORDER TEST"));
    tem.append(RD_StartRecording(REPORT));
    //tem.append(INDEX_1mV_DATA);
    data_rec.append(QByteArray::fromHex(tem.toLatin1()));

    for(signed int i=0;i<1728;i=i+4)
    {
        tem1.append(29);
        tem1.append(24);
        if( i<256){ tem1.append(QChar (0));tem1.append(QChar (i));}
        else if( i<512) {tem1.append(QChar (1));tem1.append(QChar (i-256));}
        else if( i<768) {tem1.append(QChar (2));tem1.append(QChar (i-512));}
        else if( i<1024) {tem1.append(QChar (3));tem1.append(QChar (i-768));}
        else if( i<1280) {tem1.append(QChar (4));tem1.append(QChar (i-1024));}
          else if( i<1536) {tem1.append(QChar (5));tem1.append(QChar (i-1280));}
          else if( i<1728) {tem1.append(QChar (6));tem1.append(QChar (i-1536));}
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
    }
    for(signed int i=1729;i>0;i=i-4)
    {
        tem1.append(29);
        tem1.append(24);
        if( i<256){ tem1.append(QChar (0));tem1.append(QChar (i));}
        else if( i<512) {tem1.append(QChar (1));tem1.append(QChar (i-256));}
        else if( i<768) {tem1.append(QChar (2));tem1.append(QChar (i-512));}
        else if( i<1024) {tem1.append(QChar (3));tem1.append(QChar (i-768));}
        else if( i<1280) {tem1.append(QChar (4));tem1.append(QChar (i-1024));}
        else if( i<1536) {tem1.append(QChar (5));tem1.append(QChar (i-1280));}
        else if( i<1728) {tem1.append(QChar (6));tem1.append(QChar (i-1536));}
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));
        tem1.append(64);
        tem1.append(QChar (0));

    }
    temp=tem1.toLatin1();
    data_rec.append(temp);
    rec_speed_int=25;
    data_rec.append(space_Qbyte(40));
    size=size+data_rec.size();
    Timer_Data_Log_real.start();
}

void Recorder::Start_calib()
{
    QString tem=NULL;
    con=0;
    size=0;
    data_rec.clear();
    con=0;
    size=0;
    //#if (RECORDER_DEVICE==BOARD)
    //file.open(QIODevice::ReadOnly);
    //#endif

    tem.clear();
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_SelectCharacter("0"));
    tem.append(RD_VoltageWarningThreshold("10.5"));
    tem.append(RD_VoltageErrorThreshold("10"));
    tem.append(RD_ClearPage());
    tem.append(RD_TimeUnits_TimeAxisScale_SampleThrouput(SECONDS,"25.0","2400"));
    tem.append(RD_SetTrace("5",true,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("4",true,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("3",true,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("2",true,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("1",true,"0",THIN,"1","400"));
    tem.append(RD_SetTrace("0",true,"776",STANDARD,"1","400"));
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));



    tem.append(RD_CursorPosition("54","842"));
    tem.append(RD_SelectDefineTextElement("0","5","  1mV"));
    tem.append(RD_StartRecording(REPORT));
    //tem.append(INDEX_1mV_DATA);
    data_rec.append(QByteArray::fromHex(tem.toLatin1()));
    quint16 gain=0;
  //  Data.RecSetting.RecInfo.Sensitivity=SENSITIVITY_10;
    switch(Data.RecSetting.RecInfo.Sensitivity)
    {
    case SENSITIVITY_2_5: gain=2;break;
    case SENSITIVITY_5:   gain=5;break;
    case SENSITIVITY_10:  gain=10;break;
    case SENSITIVITY_20:  gain=20;break;
    default:              gain=10;
    };
    data_rec.append(mV_print(gain));
    rec_speed_int=25;
    data_rec.append(space_Qbyte(10));
    size=size+data_rec.size();
    Timer_Data_Log_real.start();

}
void Recorder::line_feed()
{
    QByteArray buff=0;
  // QString tem=NULL;
//   for(char i=0;i<10;i++)
//   {
//        tem.append(RD_LINE_FEED());
//   }
//   data_rec.append(QByteArray::fromHex(tem.toLatin1()));
//   size=size+data_rec.size();
// buff.append(0x0A);
// buff.append(0x0A);
//  buff.append(0x0A);

          buff.append(0x02);
          _PortRecorder.write(buff,buff.length()) ;
            buff.clear();
            buff.append(0x02);
            _PortRecorder.write(buff,buff.length()) ;
              buff.clear();
   for(quint16 i=0; i<480;i++)
   {
       buff.append(0x20);

   }
   buff.append(0x03);
 //  _PortRecorder.clear(QSerialPort::AllDirections );
_PortRecorder.write(buff,buff.length()) ;



 //  Timer_Data_Log_real.start();
}
void Recorder::writetoFile(const QByteArray &data){
    QFile file("/root/rec.txt");
    // Trying to open in WriteOnly and Text mode
    if(!file.open(QFile::WriteOnly |
                  QFile::Text))
    {
        qDebug() << " Could not open file for writing";
        return;
    }else {
        qDebug() << "writetoFile";
    }

    // To write text, we use operator<<(),
    // which is overloaded to take
    // a QTextStream on the left
    // and data types (including QString) on the right

    QTextStream out(&file);
    for(int i=0;i<data.size ();++i)
        out << data[i]<<",";
    file.flush();
    file.close();

}
void Recorder::OFFSET_SET()
{
    float OFFSET_tmp[13];
    float OFFSET_tmp_plus[4];
    float OFFSET_Min[12];
    float OFFSET_Max[12];
    float OFFSET_Pace[12];
    float temp_up;
    float temp_down;
    //float Down_margin;
    float Sum_i ;
    quint8 lead=0;
    quint16 MAX_SPACE;
    quint16 Count_loop;
    float Plus_Lead_Margin;

    ECG_SIG_TYPE GROUP_OFFSET[4];
    ECG_SIG_TYPE Scale_A,Scale_B,Scale_C,Scale_D,Scale_Plus;
    if(Data.RecSetting.UserSettingInfo.SmartRecord==STATUS_ON)
   {
    for(quint8 i=0;i<4;i++)
    {
        GROUP_OFFSET[i]=0;
    }

    if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_12 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_12)
    {
        MAX_SPACE = 300 ;
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6)
    {
        MAX_SPACE = 600 ;
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_1 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_1)
    {
        MAX_SPACE = 515 ;
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_2 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_2)
    {
        MAX_SPACE = 450 ;
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_3 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_3)
    {
        MAX_SPACE = 400 ;
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_1 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_1)
    {
        MAX_SPACE = 900 ;
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_2 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_2)
    {
        MAX_SPACE = 720 ;
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_3 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_3)
    {
        MAX_SPACE = 600 ;
    }

    for(quint8 i=0;i<=ECG_LEAD_AVF;i++)
    {

        if((qAbs(Data.MinMaxSignal.MinSignal[i])>(8*qAbs(Data.MinMaxSignal.MaxSignal[i])))
            && (qAbs(Data.MinMaxSignal.MinSignal[i]-Data.MinMaxSignal.MeanSignal[i]) > 8*qAbs(Data.MinMaxSignal.MaxSignal[i]-Data.MinMaxSignal.MeanSignal[i])))
        {
            OFFSET_Min[i] = -4*qAbs(Data.MinMaxSignal.MaxSignal[i]-Data.MinMaxSignal.MeanSignal[i]) ;
            OFFSET_Max[i] = 2*qAbs(Data.MinMaxSignal.MaxSignal[i]-Data.MinMaxSignal.MeanSignal[i]) ;
            OFFSET_Pace[i] = -1 ; //Negative_Pace
        }
        else if((8*qAbs(Data.MinMaxSignal.MinSignal[i])<qAbs(Data.MinMaxSignal.MaxSignal[i]))
                && (8*qAbs(Data.MinMaxSignal.MinSignal[i]-Data.MinMaxSignal.MeanSignal[i]) < qAbs(Data.MinMaxSignal.MaxSignal[i]-Data.MinMaxSignal.MeanSignal[i])))
        {
            OFFSET_Max[i] = 4*qAbs(Data.MinMaxSignal.MinSignal[i]-Data.MinMaxSignal.MeanSignal[i]) ;
            OFFSET_Min[i] = -2*qAbs(Data.MinMaxSignal.MinSignal[i]-Data.MinMaxSignal.MeanSignal[i]) ;
            OFFSET_Pace[i] = +1 ; //Positive_Pace
        }
        else
        {
            OFFSET_Max[i] = Data.MinMaxSignal.MaxSignal[i];
            OFFSET_Min[i] = Data.MinMaxSignal.MinSignal[i];
            OFFSET_Pace[i] = 0 ; //No_Pace
        }

        MAXSubtractionMIN[i] = OFFSET_Max[i] - OFFSET_Min[i] ;

        if(MAXSubtractionMIN[i]<MIN_SPACE)
        {
            MAXSubtractionMIN[i]=MIN_SPACE;
            OFFSET_Max[i] = MIN_SPACE*(qAbs(Data.MinMaxSignal.MaxSignal[i])/(qAbs(Data.MinMaxSignal.MaxSignal[i])+qAbs(Data.MinMaxSignal.MinSignal[i]))) ;
            OFFSET_Min[i] = -MIN_SPACE*(qAbs(Data.MinMaxSignal.MinSignal[i])/(qAbs(Data.MinMaxSignal.MaxSignal[i])+qAbs(Data.MinMaxSignal.MinSignal[i]))) ;
        }
        else if(MAXSubtractionMIN[i]>MAX_SPACE)
        {
            MAXSubtractionMIN[i]=MAX_SPACE;
            OFFSET_Max[i] = MAX_SPACE*(qAbs(Data.MinMaxSignal.MaxSignal[i])/(qAbs(Data.MinMaxSignal.MaxSignal[i])+qAbs(Data.MinMaxSignal.MinSignal[i]))) ;
            OFFSET_Min[i] = -MAX_SPACE*(qAbs(Data.MinMaxSignal.MinSignal[i])/(qAbs(Data.MinMaxSignal.MaxSignal[i])+qAbs(Data.MinMaxSignal.MinSignal[i]))) ;
        }
    }

    if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_12 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_12)
    {
        for(quint8 i=0;i<=ECG_LEAD_AVF;i++)
        {
            GROUP_OFFSET[0]=GROUP_OFFSET[0]+MAXSubtractionMIN[i];
        }
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_1 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_2 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_2 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_3 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_3)
    {
        for(quint8 i=0;i<=ECG_LEAD_AVF;i++)
        {
            if(i<=ECG_LEAD_II) {GROUP_OFFSET[0]=GROUP_OFFSET[0]+MAXSubtractionMIN[i];}
            else if(i<=ECG_LEAD_V6) {GROUP_OFFSET[1]=GROUP_OFFSET[1]+MAXSubtractionMIN[i];}
            else if(i<=ECG_LEAD_AVF){GROUP_OFFSET[0]=GROUP_OFFSET[0]+MAXSubtractionMIN[i];}
        }
    }

    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_1 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_2 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_2 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_3 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_3)
    {
        for(quint8 i=0;i<=ECG_LEAD_AVF;i++)
        {
            if(i<=ECG_LEAD_II) {GROUP_OFFSET[0]=GROUP_OFFSET[0]+MAXSubtractionMIN[i];}
            else if(i<=ECG_LEAD_V3) {GROUP_OFFSET[2]=GROUP_OFFSET[2]+MAXSubtractionMIN[i];}
            else if(i<=ECG_LEAD_V6) {GROUP_OFFSET[3]=GROUP_OFFSET[3]+MAXSubtractionMIN[i];}
            else if(i<=ECG_LEAD_III){GROUP_OFFSET[0]=GROUP_OFFSET[0]+MAXSubtractionMIN[i];}
            else if(i<=ECG_LEAD_AVF){GROUP_OFFSET[1]=GROUP_OFFSET[1]+MAXSubtractionMIN[i];}
        }
    }

    if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_12       || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_12)
    {

        Scale_A = Paper_Width/GROUP_OFFSET[0];

        for(quint8 i=1;i<=12;i++)
        {
            if(i==1)lead=ECG_LEAD_I;
            else if(i==2)lead=ECG_LEAD_II;
            else if(i==3)lead=ECG_LEAD_III;
            else if(i==4)lead=ECG_LEAD_AVR;
            else if(i==5)lead=ECG_LEAD_AVL;
            else if(i==6)lead=ECG_LEAD_AVF;
            else if(i==7)lead=ECG_LEAD_V1;
            else if(i==8)lead=ECG_LEAD_V2;
            else if(i==9)lead=ECG_LEAD_V3;
            else if(i==10)lead=ECG_LEAD_V4;
            else if(i==11)lead=ECG_LEAD_V5;
            else if(i==12)lead=ECG_LEAD_V6;

            ScaledMAXSubtractionMIN[i-1] = Scale_A * MAXSubtractionMIN[lead];
        }

        Sum_i = 0 ;
        for(quint8 i=12;i>0;i--)
        {
            if(i==1)lead=ECG_LEAD_I;
            else if(i==2)lead=ECG_LEAD_II;
            else if(i==3)lead=ECG_LEAD_III;
            else if(i==4)lead=ECG_LEAD_AVR;
            else if(i==5)lead=ECG_LEAD_AVL;
            else if(i==6)lead=ECG_LEAD_AVF;
            else if(i==7)lead=ECG_LEAD_V1;
            else if(i==8)lead=ECG_LEAD_V2;
            else if(i==9)lead=ECG_LEAD_V3;
            else if(i==10)lead=ECG_LEAD_V4;
            else if(i==11)lead=ECG_LEAD_V5;
            else if(i==12)lead=ECG_LEAD_V6;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];

        }

        V6_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[12]));
        V5_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[11]));
        V4_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[10]));
        V3_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[9]));
        V2_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[8]));
        V1_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[7]));
        AVF_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[6]));
        AVL_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[5]));
        AVR_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[4]));
        III_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[3]));
        II_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[2]));
        I_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[1]));

    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6   || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6)
    {

        Scale_A = Paper_Width/GROUP_OFFSET[0];
        Scale_B = Paper_Width/GROUP_OFFSET[1];

        for(quint8 i=1;i<=12;i++)
        {
            if(i==1)lead=ECG_LEAD_I;
            else if(i==2)lead=ECG_LEAD_II;
            else if(i==3)lead=ECG_LEAD_III;
            else if(i==4)lead=ECG_LEAD_AVR;
            else if(i==5)lead=ECG_LEAD_AVL;
            else if(i==6)lead=ECG_LEAD_AVF;
            else if(i==7)lead=ECG_LEAD_V1;
            else if(i==8)lead=ECG_LEAD_V2;
            else if(i==9)lead=ECG_LEAD_V3;
            else if(i==10)lead=ECG_LEAD_V4;
            else if(i==11)lead=ECG_LEAD_V5;
            else if(i==12)lead=ECG_LEAD_V6;

            if(i<=6) ScaledMAXSubtractionMIN[i-1] = Scale_A * MAXSubtractionMIN[lead];
            else if(i<=12) ScaledMAXSubtractionMIN[i-1] = Scale_B * MAXSubtractionMIN[lead];
        }

        Sum_i = 0 ;
        for(quint8 i=6;i>0;i--)
        {
            if(i==1)lead=ECG_LEAD_I;
            else if(i==2)lead=ECG_LEAD_II;
            else if(i==3)lead=ECG_LEAD_III;
            else if(i==4)lead=ECG_LEAD_AVR;
            else if(i==5)lead=ECG_LEAD_AVL;
            else if(i==6)lead=ECG_LEAD_AVF;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];

        }


        Sum_i = 0 ;
        for(quint8 i=12;i>6;i--)
        {
            if(i==7)     lead=ECG_LEAD_V1;
            else if(i==8)lead=ECG_LEAD_V2;
            else if(i==9)lead=ECG_LEAD_V3;
            else if(i==10)lead=ECG_LEAD_V4;
            else if(i==11)lead=ECG_LEAD_V5;
            else if(i==12)lead=ECG_LEAD_V6;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];

        }


        AVF_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[6]));
        AVL_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[5]));
        AVR_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[4]));
        III_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[3]));
        II_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[2]));
        I_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[1]));

        V6_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[12]));
        V5_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[11]));
        V4_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[10]));
        V3_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[9]));
        V2_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[8]));
        V1_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[7]));

    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_1)
    {
        if(GROUP_OFFSET[0]>=GROUP_OFFSET[1])
        {
            Plus_Lead_Margin = MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]/(GROUP_OFFSET[0]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]);
        }
        else
        {
            Plus_Lead_Margin = MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]/(GROUP_OFFSET[1]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]);
        }

        if(Plus_Lead_Margin<(80/Paper_Width))
        {
            Plus_Lead_Margin=(80/Paper_Width);
        }

        { // plus offset

        Scale_Plus = Paper_Width*Plus_Lead_Margin/MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]];
        Plus_Lead_ScaledMAXSubtractionMIN[0] = Scale_Plus * MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]];

        Sum_i = 0 ;
        for(quint8 i=1;i>0;i--)
        {

            OFFSET_tmp_plus[i] = Plus_Lead_ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = Plus_Lead_ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp_plus[i] + qAbs(OFFSET_Max[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));
            temp_down   = (OFFSET_tmp_plus[i] - qAbs(OFFSET_Min[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = Plus_Lead_ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp_plus[i] + qAbs(OFFSET_Max[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));
                temp_down   = (OFFSET_tmp_plus[i] - qAbs(OFFSET_Min[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp_plus[i]++ ;
                    else                                OFFSET_tmp_plus[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp_plus[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp_plus[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp_plus[i]-- ;
                    else                                OFFSET_tmp_plus[i]++ ;
                }

                if(OFFSET_tmp_plus[i]<=0 || OFFSET_tmp_plus[i]>=Plus_Lead_ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp_plus[i] = Plus_Lead_ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp_plus[i] = Sum_i + OFFSET_tmp_plus[i] ;
            Sum_i += Plus_Lead_ScaledMAXSubtractionMIN[i-1];

        }

        } //end of plus

        Scale_A = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[0];
        Scale_B = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[1];

        for(quint8 i=1;i<=12;i++)
        {
            if(i==1)lead=ECG_LEAD_I;
            else if(i==2)lead=ECG_LEAD_II;
            else if(i==3)lead=ECG_LEAD_III;
            else if(i==4)lead=ECG_LEAD_AVR;
            else if(i==5)lead=ECG_LEAD_AVL;
            else if(i==6)lead=ECG_LEAD_AVF;
            else if(i==7)lead=ECG_LEAD_V1;
            else if(i==8)lead=ECG_LEAD_V2;
            else if(i==9)lead=ECG_LEAD_V3;
            else if(i==10)lead=ECG_LEAD_V4;
            else if(i==11)lead=ECG_LEAD_V5;
            else if(i==12)lead=ECG_LEAD_V6;

            if(i<=6) ScaledMAXSubtractionMIN[i-1] = Scale_A * MAXSubtractionMIN[lead];
            else if(i<=12) ScaledMAXSubtractionMIN[i-1] = Scale_B * MAXSubtractionMIN[lead];
        }

        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=6;i>0;i--)
        {
            if(i==1)lead=ECG_LEAD_I;
            else if(i==2)lead=ECG_LEAD_II;
            else if(i==3)lead=ECG_LEAD_III;
            else if(i==4)lead=ECG_LEAD_AVR;
            else if(i==5)lead=ECG_LEAD_AVL;
            else if(i==6)lead=ECG_LEAD_AVF;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];

        }


        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=12;i>6;i--)
        {
            if(i==7)     lead=ECG_LEAD_V1;
            else if(i==8)lead=ECG_LEAD_V2;
            else if(i==9)lead=ECG_LEAD_V3;
            else if(i==10)lead=ECG_LEAD_V4;
            else if(i==11)lead=ECG_LEAD_V5;
            else if(i==12)lead=ECG_LEAD_V6;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];

        }


        AVF_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[6]));
        AVL_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[5]));
        AVR_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[4]));
        III_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[3]));
        II_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[2]));
        I_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[1]));

        V6_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[12]));
        V5_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[11]));
        V4_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[10]));
        V3_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[9]));
        V2_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[8]));
        V1_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[7]));

        Pluse_OFFSET=QString::number(static_cast<int>(OFFSET_tmp_plus[1]));
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_2 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_2)
    {
        if(GROUP_OFFSET[0]>=GROUP_OFFSET[1])
        {
            Plus_Lead_Margin = (MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]])/(GROUP_OFFSET[0]+(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]));
        }
        else
        {
            Plus_Lead_Margin = (MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]])/(GROUP_OFFSET[1]+(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]));
        }

        if(Plus_Lead_Margin<(160/Paper_Width))
        {
            Plus_Lead_Margin=(160/Paper_Width);
        }

        { // plus offset

        Scale_Plus = Paper_Width*Plus_Lead_Margin/(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]);
        Plus_Lead_ScaledMAXSubtractionMIN[0] = Scale_Plus * MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]];
        Plus_Lead_ScaledMAXSubtractionMIN[1] = Scale_Plus * MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]];

        Sum_i = 0 ;
        for(quint8 i=2;i>0;i--)
        {

            OFFSET_tmp_plus[i] = Plus_Lead_ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = Plus_Lead_ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp_plus[i] + qAbs(OFFSET_Max[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));
            temp_down   = (OFFSET_tmp_plus[i] - qAbs(OFFSET_Min[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = Plus_Lead_ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp_plus[i] + qAbs(OFFSET_Max[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));
                temp_down   = (OFFSET_tmp_plus[i] - qAbs(OFFSET_Min[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp_plus[i]++ ;
                    else                                OFFSET_tmp_plus[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp_plus[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp_plus[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp_plus[i]-- ;
                    else                                OFFSET_tmp_plus[i]++ ;
                }

                if(OFFSET_tmp_plus[i]<=0 || OFFSET_tmp_plus[i]>=Plus_Lead_ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp_plus[i] = Plus_Lead_ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp_plus[i] = Sum_i + OFFSET_tmp_plus[i] ;
            Sum_i += Plus_Lead_ScaledMAXSubtractionMIN[i-1];

        }

        } //end of plus

        Scale_A = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[0];
        Scale_B = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[1];

        for(quint8 i=1;i<=12;i++)
        {
            if(i==1)lead=ECG_LEAD_I;
            else if(i==2)lead=ECG_LEAD_II;
            else if(i==3)lead=ECG_LEAD_III;
            else if(i==4)lead=ECG_LEAD_AVR;
            else if(i==5)lead=ECG_LEAD_AVL;
            else if(i==6)lead=ECG_LEAD_AVF;
            else if(i==7)lead=ECG_LEAD_V1;
            else if(i==8)lead=ECG_LEAD_V2;
            else if(i==9)lead=ECG_LEAD_V3;
            else if(i==10)lead=ECG_LEAD_V4;
            else if(i==11)lead=ECG_LEAD_V5;
            else if(i==12)lead=ECG_LEAD_V6;

            if(i<=6) ScaledMAXSubtractionMIN[i-1] = Scale_A * MAXSubtractionMIN[lead];
            else if(i<=12) ScaledMAXSubtractionMIN[i-1] = Scale_B * MAXSubtractionMIN[lead];
        }

        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=6;i>0;i--)
        {
            if(i==1)lead=ECG_LEAD_I;
            else if(i==2)lead=ECG_LEAD_II;
            else if(i==3)lead=ECG_LEAD_III;
            else if(i==4)lead=ECG_LEAD_AVR;
            else if(i==5)lead=ECG_LEAD_AVL;
            else if(i==6)lead=ECG_LEAD_AVF;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];

        }


        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=12;i>6;i--)
        {
            if(i==7)     lead=ECG_LEAD_V1;
            else if(i==8)lead=ECG_LEAD_V2;
            else if(i==9)lead=ECG_LEAD_V3;
            else if(i==10)lead=ECG_LEAD_V4;
            else if(i==11)lead=ECG_LEAD_V5;
            else if(i==12)lead=ECG_LEAD_V6;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];

        }


        AVF_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[6]));
        AVL_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[5]));
        AVR_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[4]));
        III_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[3]));
        II_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[2]));
        I_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[1]));

        V6_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[12]));
        V5_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[11]));
        V4_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[10]));
        V3_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[9]));
        V2_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[8]));
        V1_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[7]));

        Pluse_OFFSET=QString::number(static_cast<int>(OFFSET_tmp_plus[1]));
        Pluse1_OFFSET=QString::number(static_cast<int>(OFFSET_tmp_plus[2]));
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_3 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_3)
    {
        if(GROUP_OFFSET[0]>=GROUP_OFFSET[1])
        {
            Plus_Lead_Margin = (MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[2]])/(GROUP_OFFSET[0]+(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[2]]));
        }
        else
        {
            Plus_Lead_Margin = (MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[2]])/(GROUP_OFFSET[1]+(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[2]]));
        }

        if(Plus_Lead_Margin<(240/Paper_Width))
        {
            Plus_Lead_Margin=(240/Paper_Width);
        }

        { // plus offset

        Scale_Plus = Paper_Width*Plus_Lead_Margin/(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[2]]);
        Plus_Lead_ScaledMAXSubtractionMIN[0] = Scale_Plus * MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]];
        Plus_Lead_ScaledMAXSubtractionMIN[1] = Scale_Plus * MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]];
        Plus_Lead_ScaledMAXSubtractionMIN[2] = Scale_Plus * MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[2]];

        Sum_i = 0 ;
        for(quint8 i=3;i>0;i--)
        {

            OFFSET_tmp_plus[i] = Plus_Lead_ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = Plus_Lead_ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp_plus[i] + qAbs(OFFSET_Max[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));
            temp_down   = (OFFSET_tmp_plus[i] - qAbs(OFFSET_Min[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = Plus_Lead_ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp_plus[i] + qAbs(OFFSET_Max[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));
                temp_down   = (OFFSET_tmp_plus[i] - qAbs(OFFSET_Min[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp_plus[i]++ ;
                    else                                OFFSET_tmp_plus[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp_plus[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp_plus[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp_plus[i]-- ;
                    else                                OFFSET_tmp_plus[i]++ ;
                }

                if(OFFSET_tmp_plus[i]<=0 || OFFSET_tmp_plus[i]>=Plus_Lead_ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp_plus[i] = Plus_Lead_ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp_plus[i] = Sum_i + OFFSET_tmp_plus[i] ;
            Sum_i += Plus_Lead_ScaledMAXSubtractionMIN[i-1];

        }

        } //end of plus

        Scale_A = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[0];
        Scale_B = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[1];

        for(quint8 i=1;i<=12;i++)
        {
            if(i==1)lead=ECG_LEAD_I;
            else if(i==2)lead=ECG_LEAD_II;
            else if(i==3)lead=ECG_LEAD_III;
            else if(i==4)lead=ECG_LEAD_AVR;
            else if(i==5)lead=ECG_LEAD_AVL;
            else if(i==6)lead=ECG_LEAD_AVF;
            else if(i==7)lead=ECG_LEAD_V1;
            else if(i==8)lead=ECG_LEAD_V2;
            else if(i==9)lead=ECG_LEAD_V3;
            else if(i==10)lead=ECG_LEAD_V4;
            else if(i==11)lead=ECG_LEAD_V5;
            else if(i==12)lead=ECG_LEAD_V6;

            if(i<=6) ScaledMAXSubtractionMIN[i-1] = Scale_A * MAXSubtractionMIN[lead];
            else if(i<=12) ScaledMAXSubtractionMIN[i-1] = Scale_B * MAXSubtractionMIN[lead];
        }

        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=6;i>0;i--)
        {
            if(i==1)lead=ECG_LEAD_I;
            else if(i==2)lead=ECG_LEAD_II;
            else if(i==3)lead=ECG_LEAD_III;
            else if(i==4)lead=ECG_LEAD_AVR;
            else if(i==5)lead=ECG_LEAD_AVL;
            else if(i==6)lead=ECG_LEAD_AVF;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];

        }


        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=12;i>6;i--)
        {
            if(i==7)     lead=ECG_LEAD_V1;
            else if(i==8)lead=ECG_LEAD_V2;
            else if(i==9)lead=ECG_LEAD_V3;
            else if(i==10)lead=ECG_LEAD_V4;
            else if(i==11)lead=ECG_LEAD_V5;
            else if(i==12)lead=ECG_LEAD_V6;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];

        }


        AVF_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[6]));
        AVL_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[5]));
        AVR_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[4]));
        III_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[3]));
        II_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[2]));
        I_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[1]));

        V6_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[12]));
        V5_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[11]));
        V4_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[10]));
        V3_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[9]));
        V2_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[8]));
        V1_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[7]));

        Pluse_OFFSET=QString::number(static_cast<int>(OFFSET_tmp_plus[1]));
        Pluse1_OFFSET=QString::number(static_cast<int>(OFFSET_tmp_plus[2]));
        Pluse2_OFFSET=QString::number(static_cast<int>(OFFSET_tmp_plus[3]));
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_1)
    {
        if(GROUP_OFFSET[0]>=GROUP_OFFSET[1] && GROUP_OFFSET[0]>=GROUP_OFFSET[2] && GROUP_OFFSET[0]>=GROUP_OFFSET[3])
        {
            Plus_Lead_Margin = (MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]])/(GROUP_OFFSET[0]+(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]));
        }
        else if(GROUP_OFFSET[1]>=GROUP_OFFSET[0] && GROUP_OFFSET[1]>=GROUP_OFFSET[2] && GROUP_OFFSET[1]>=GROUP_OFFSET[3])
        {
            Plus_Lead_Margin = (MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]])/(GROUP_OFFSET[1]+(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]));
        }
        else if(GROUP_OFFSET[2]>=GROUP_OFFSET[0] && GROUP_OFFSET[2]>=GROUP_OFFSET[1] && GROUP_OFFSET[2]>=GROUP_OFFSET[3])
        {
            Plus_Lead_Margin = (MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]])/(GROUP_OFFSET[2]+(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]));
        }
        else if(GROUP_OFFSET[3]>=GROUP_OFFSET[0] && GROUP_OFFSET[3]>=GROUP_OFFSET[1] && GROUP_OFFSET[3]>=GROUP_OFFSET[2])
        {
            Plus_Lead_Margin = (MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]])/(GROUP_OFFSET[3]+(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]));
        }
        else
        {
            Plus_Lead_Margin = 0.25;
        }

        if(Plus_Lead_Margin<(80/Paper_Width))
        {
            Plus_Lead_Margin=(80/Paper_Width);
        }

        { // plus offset

        Scale_Plus = Paper_Width*Plus_Lead_Margin/(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]);
        Plus_Lead_ScaledMAXSubtractionMIN[0] = Scale_Plus * MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]];

        Sum_i = 0 ;
        for(quint8 i=1;i>0;i--)
        {

            OFFSET_tmp_plus[i] = Plus_Lead_ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = Plus_Lead_ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp_plus[i] + qAbs(OFFSET_Max[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));
            temp_down   = (OFFSET_tmp_plus[i] - qAbs(OFFSET_Min[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = Plus_Lead_ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp_plus[i] + qAbs(OFFSET_Max[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));
                temp_down   = (OFFSET_tmp_plus[i] - qAbs(OFFSET_Min[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp_plus[i]++ ;
                    else                                OFFSET_tmp_plus[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp_plus[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp_plus[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp_plus[i]-- ;
                    else                                OFFSET_tmp_plus[i]++ ;
                }

                if(OFFSET_tmp_plus[i]<=0 || OFFSET_tmp_plus[i]>=Plus_Lead_ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp_plus[i] = Plus_Lead_ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp_plus[i] = Sum_i + OFFSET_tmp_plus[i] ;
            Sum_i += Plus_Lead_ScaledMAXSubtractionMIN[i-1];

        }

        } //end of plus

        Scale_A = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[0];
        Scale_B = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[1];
        Scale_C = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[2];
        Scale_D = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[3];
        for(quint8 i=1;i<=12;i++)
        {
            if(i==1)lead=ECG_LEAD_I;
            else if(i==2)lead=ECG_LEAD_II;
            else if(i==3)lead=ECG_LEAD_III;
            else if(i==4)lead=ECG_LEAD_AVR;
            else if(i==5)lead=ECG_LEAD_AVL;
            else if(i==6)lead=ECG_LEAD_AVF;
            else if(i==7)lead=ECG_LEAD_V1;
            else if(i==8)lead=ECG_LEAD_V2;
            else if(i==9)lead=ECG_LEAD_V3;
            else if(i==10)lead=ECG_LEAD_V4;
            else if(i==11)lead=ECG_LEAD_V5;
            else if(i==12)lead=ECG_LEAD_V6;

            if(i<=3) ScaledMAXSubtractionMIN[i-1] = Scale_A * MAXSubtractionMIN[lead];
            else if(i<=6) ScaledMAXSubtractionMIN[i-1] = Scale_B * MAXSubtractionMIN[lead];
            else if(i<=9) ScaledMAXSubtractionMIN[i-1] = Scale_C * MAXSubtractionMIN[lead];
            else if(i<=12) ScaledMAXSubtractionMIN[i-1] = Scale_D * MAXSubtractionMIN[lead];
        }

        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=3;i>0;i--)
        {
            if(i==1)lead=ECG_LEAD_I;
            else if(i==2)lead=ECG_LEAD_II;
            else if(i==3)lead=ECG_LEAD_III;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];
        }

        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=6;i>3;i--)
        {
            if(i==4)lead=ECG_LEAD_AVR;
            else if(i==5)lead=ECG_LEAD_AVL;
            else if(i==6)lead=ECG_LEAD_AVF;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];
        }

        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=9;i>6;i--)
        {
            if(i==7)     lead=ECG_LEAD_V1;
            else if(i==8)lead=ECG_LEAD_V2;
            else if(i==9)lead=ECG_LEAD_V3;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];
        }

        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=12;i>9;i--)
        {
            if(i==10)lead=ECG_LEAD_V4;
            else if(i==11)lead=ECG_LEAD_V5;
            else if(i==12)lead=ECG_LEAD_V6;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];
        }

        V6_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[12]));
        V5_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[11]));
        V4_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[10]));
        V3_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[9]));
        V2_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[8]));
        V1_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[7]));
        AVF_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[6]));
        AVL_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[5]));
        AVR_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[4]));
        III_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[3]));
        II_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[2]));
        I_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[1]));


        Pluse_OFFSET=QString::number(static_cast<int>(OFFSET_tmp_plus[1]));
    }

    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_2 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_2)
    {
        if(GROUP_OFFSET[0]>=GROUP_OFFSET[1] && GROUP_OFFSET[0]>=GROUP_OFFSET[2] && GROUP_OFFSET[0]>=GROUP_OFFSET[3])
        {
            Plus_Lead_Margin = (MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]])/(GROUP_OFFSET[0]+(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]));
        }
        else if(GROUP_OFFSET[1]>=GROUP_OFFSET[0] && GROUP_OFFSET[1]>=GROUP_OFFSET[2] && GROUP_OFFSET[1]>=GROUP_OFFSET[3])
        {
            Plus_Lead_Margin = (MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]])/(GROUP_OFFSET[1]+(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]));
        }
        else if(GROUP_OFFSET[2]>=GROUP_OFFSET[0] && GROUP_OFFSET[2]>=GROUP_OFFSET[1] && GROUP_OFFSET[2]>=GROUP_OFFSET[3])
        {
            Plus_Lead_Margin = (MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]])/(GROUP_OFFSET[2]+(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]));
        }
        else if(GROUP_OFFSET[3]>=GROUP_OFFSET[0] && GROUP_OFFSET[3]>=GROUP_OFFSET[1] && GROUP_OFFSET[3]>=GROUP_OFFSET[2])
        {
            Plus_Lead_Margin = (MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]])/(GROUP_OFFSET[3]+(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]));
        }
        else
        {
            Plus_Lead_Margin = 0.4;
        }

        if(Plus_Lead_Margin<(160/Paper_Width))
        {
            Plus_Lead_Margin=(160/Paper_Width);
        }

        { // plus offset

        Scale_Plus = Paper_Width*Plus_Lead_Margin/(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]);
        Plus_Lead_ScaledMAXSubtractionMIN[0] = Scale_Plus * MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]];
        Plus_Lead_ScaledMAXSubtractionMIN[1] = Scale_Plus * MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]];

        Sum_i = 0 ;
        for(quint8 i=2;i>0;i--)
        {

            OFFSET_tmp_plus[i] = Plus_Lead_ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = Plus_Lead_ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp_plus[i] + qAbs(OFFSET_Max[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));
            temp_down   = (OFFSET_tmp_plus[i] - qAbs(OFFSET_Min[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = Plus_Lead_ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp_plus[i] + qAbs(OFFSET_Max[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));
                temp_down   = (OFFSET_tmp_plus[i] - qAbs(OFFSET_Min[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp_plus[i]++ ;
                    else                                OFFSET_tmp_plus[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp_plus[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp_plus[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp_plus[i]-- ;
                    else                                OFFSET_tmp_plus[i]++ ;
                }

                if(OFFSET_tmp_plus[i]<=0 || OFFSET_tmp_plus[i]>=Plus_Lead_ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp_plus[i] = Plus_Lead_ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp_plus[i] = Sum_i + OFFSET_tmp_plus[i] ;
            Sum_i += Plus_Lead_ScaledMAXSubtractionMIN[i-1];

        }

        } //end of plus

        Scale_A = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[0];
        Scale_B = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[1];
        Scale_C = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[2];
        Scale_D = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[3];
        for(quint8 i=1;i<=12;i++)
        {
            if(i==1)lead=ECG_LEAD_I;
            else if(i==2)lead=ECG_LEAD_II;
            else if(i==3)lead=ECG_LEAD_III;
            else if(i==4)lead=ECG_LEAD_AVR;
            else if(i==5)lead=ECG_LEAD_AVL;
            else if(i==6)lead=ECG_LEAD_AVF;
            else if(i==7)lead=ECG_LEAD_V1;
            else if(i==8)lead=ECG_LEAD_V2;
            else if(i==9)lead=ECG_LEAD_V3;
            else if(i==10)lead=ECG_LEAD_V4;
            else if(i==11)lead=ECG_LEAD_V5;
            else if(i==12)lead=ECG_LEAD_V6;

            if(i<=3) ScaledMAXSubtractionMIN[i-1] = Scale_A * MAXSubtractionMIN[lead];
            else if(i<=6) ScaledMAXSubtractionMIN[i-1] = Scale_B * MAXSubtractionMIN[lead];
            else if(i<=9) ScaledMAXSubtractionMIN[i-1] = Scale_C * MAXSubtractionMIN[lead];
            else if(i<=12) ScaledMAXSubtractionMIN[i-1] = Scale_D * MAXSubtractionMIN[lead];
        }

        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=3;i>0;i--)
        {
            if(i==1)lead=ECG_LEAD_I;
            else if(i==2)lead=ECG_LEAD_II;
            else if(i==3)lead=ECG_LEAD_III;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];
        }

        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=6;i>3;i--)
        {
            if(i==4)lead=ECG_LEAD_AVR;
            else if(i==5)lead=ECG_LEAD_AVL;
            else if(i==6)lead=ECG_LEAD_AVF;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];
        }

        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=9;i>6;i--)
        {
            if(i==7)     lead=ECG_LEAD_V1;
            else if(i==8)lead=ECG_LEAD_V2;
            else if(i==9)lead=ECG_LEAD_V3;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];
        }

        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=12;i>9;i--)
        {
            if(i==10)lead=ECG_LEAD_V4;
            else if(i==11)lead=ECG_LEAD_V5;
            else if(i==12)lead=ECG_LEAD_V6;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];
        }

        V6_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[12]));
        V5_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[11]));
        V4_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[10]));
        V3_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[9]));
        V2_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[8]));
        V1_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[7]));
        AVF_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[6]));
        AVL_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[5]));
        AVR_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[4]));
        III_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[3]));
        II_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[2]));
        I_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[1]));


        Pluse_OFFSET=QString::number(static_cast<int>(OFFSET_tmp_plus[1]));
        Pluse1_OFFSET=QString::number(static_cast<int>(OFFSET_tmp_plus[2]));
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_3 ||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_3)
    {
        if(GROUP_OFFSET[0]>=GROUP_OFFSET[1] && GROUP_OFFSET[0]>=GROUP_OFFSET[2] && GROUP_OFFSET[0]>=GROUP_OFFSET[3])
        {
            Plus_Lead_Margin = (MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[2]])/(GROUP_OFFSET[0]+(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[2]]));
        }
        else if(GROUP_OFFSET[1]>=GROUP_OFFSET[0] && GROUP_OFFSET[1]>=GROUP_OFFSET[2] && GROUP_OFFSET[1]>=GROUP_OFFSET[3])
        {
            Plus_Lead_Margin = (MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[2]])/(GROUP_OFFSET[1]+(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[2]]));
        }
        else if(GROUP_OFFSET[2]>=GROUP_OFFSET[0] && GROUP_OFFSET[2]>=GROUP_OFFSET[1] && GROUP_OFFSET[2]>=GROUP_OFFSET[3])
        {
            Plus_Lead_Margin = (MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[2]])/(GROUP_OFFSET[2]+(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[2]]));
        }
        else if(GROUP_OFFSET[3]>=GROUP_OFFSET[0] && GROUP_OFFSET[3]>=GROUP_OFFSET[1] && GROUP_OFFSET[3]>=GROUP_OFFSET[2])
        {
            Plus_Lead_Margin = (MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[2]])/(GROUP_OFFSET[3]+(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[2]]));
        }
        else
        {
            Plus_Lead_Margin = 0.5;
        }

        if(Plus_Lead_Margin<(240/Paper_Width))
        {
            Plus_Lead_Margin=(240/Paper_Width);
        }

        { // plus offset

        Scale_Plus = Paper_Width*Plus_Lead_Margin/(MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]]+MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[2]]);
        Plus_Lead_ScaledMAXSubtractionMIN[0] = Scale_Plus * MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[0]];
        Plus_Lead_ScaledMAXSubtractionMIN[1] = Scale_Plus * MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[1]];
        Plus_Lead_ScaledMAXSubtractionMIN[2] = Scale_Plus * MAXSubtractionMIN[Data.RecSetting.PrintModinfo.RhythmLead[2]];

        Sum_i = 0 ;
        for(quint8 i=3;i>0;i--)
        {

            OFFSET_tmp_plus[i] = Plus_Lead_ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = Plus_Lead_ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp_plus[i] + qAbs(OFFSET_Max[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));
            temp_down   = (OFFSET_tmp_plus[i] - qAbs(OFFSET_Min[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = Plus_Lead_ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp_plus[i] + qAbs(OFFSET_Max[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));
                temp_down   = (OFFSET_tmp_plus[i] - qAbs(OFFSET_Min[Data.RecSetting.PrintModinfo.RhythmLead[i-1]]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp_plus[i]++ ;
                    else                                OFFSET_tmp_plus[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp_plus[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp_plus[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp_plus[i]-- ;
                    else                                OFFSET_tmp_plus[i]++ ;
                }

                if(OFFSET_tmp_plus[i]<=0 || OFFSET_tmp_plus[i]>=Plus_Lead_ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp_plus[i] = Plus_Lead_ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp_plus[i] = Sum_i + OFFSET_tmp_plus[i] ;
            Sum_i += Plus_Lead_ScaledMAXSubtractionMIN[i-1];

        }

        } //end of plus

        Scale_A = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[0];
        Scale_B = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[1];
        Scale_C = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[2];
        Scale_D = Paper_Width*(1-Plus_Lead_Margin)/GROUP_OFFSET[3];
        for(quint8 i=1;i<=12;i++)
        {
            if(i==1)lead=ECG_LEAD_I;
            else if(i==2)lead=ECG_LEAD_II;
            else if(i==3)lead=ECG_LEAD_III;
            else if(i==4)lead=ECG_LEAD_AVR;
            else if(i==5)lead=ECG_LEAD_AVL;
            else if(i==6)lead=ECG_LEAD_AVF;
            else if(i==7)lead=ECG_LEAD_V1;
            else if(i==8)lead=ECG_LEAD_V2;
            else if(i==9)lead=ECG_LEAD_V3;
            else if(i==10)lead=ECG_LEAD_V4;
            else if(i==11)lead=ECG_LEAD_V5;
            else if(i==12)lead=ECG_LEAD_V6;

            if(i<=3) ScaledMAXSubtractionMIN[i-1] = Scale_A * MAXSubtractionMIN[lead];
            else if(i<=6) ScaledMAXSubtractionMIN[i-1] = Scale_B * MAXSubtractionMIN[lead];
            else if(i<=9) ScaledMAXSubtractionMIN[i-1] = Scale_C * MAXSubtractionMIN[lead];
            else if(i<=12) ScaledMAXSubtractionMIN[i-1] = Scale_D * MAXSubtractionMIN[lead];
        }

        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=3;i>0;i--)
        {
            if(i==1)lead=ECG_LEAD_I;
            else if(i==2)lead=ECG_LEAD_II;
            else if(i==3)lead=ECG_LEAD_III;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];
        }

        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=6;i>3;i--)
        {
            if(i==4)lead=ECG_LEAD_AVR;
            else if(i==5)lead=ECG_LEAD_AVL;
            else if(i==6)lead=ECG_LEAD_AVF;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];
        }

        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=9;i>6;i--)
        {
            if(i==7)     lead=ECG_LEAD_V1;
            else if(i==8)lead=ECG_LEAD_V2;
            else if(i==9)lead=ECG_LEAD_V3;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];
        }

        Sum_i = Paper_Width*(Plus_Lead_Margin) ;
        for(quint8 i=12;i>9;i--)
        {
            if(i==10)lead=ECG_LEAD_V4;
            else if(i==11)lead=ECG_LEAD_V5;
            else if(i==12)lead=ECG_LEAD_V6;

            OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
            temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
            temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

            Count_loop = 0 ;
            while(qAbs(temp_up-temp_down)>2)
            {
                Count_loop++;
                temp_up     = ScaledMAXSubtractionMIN[i-1] - (OFFSET_tmp[i] + qAbs(OFFSET_Max[lead]));
                temp_down   = (OFFSET_tmp[i] - qAbs(OFFSET_Min[lead]));

                if(temp_up>=0 && temp_down>=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]++ ;
                    else                                OFFSET_tmp[i]-- ;
                }
                else if(temp_up<=0 && temp_down>=0)     OFFSET_tmp[i]-- ;
                else if(temp_up>=0 && temp_down<=0)     OFFSET_tmp[i]++ ;
                else if(temp_up<=0 && temp_down<=0)
                {
                    if(qAbs(temp_up)>qAbs(temp_down))   OFFSET_tmp[i]-- ;
                    else                                OFFSET_tmp[i]++ ;
                }

                if(OFFSET_tmp[i]<=0 || OFFSET_tmp[i]>=ScaledMAXSubtractionMIN[i-1] || Count_loop>1000)
                {
                    OFFSET_tmp[i] = ScaledMAXSubtractionMIN[i-1]/2;
                    break;
                }
            }

            OFFSET_tmp[i] = Sum_i + OFFSET_tmp[i] ;
            Sum_i += ScaledMAXSubtractionMIN[i-1];
        }

        V6_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[12]));
        V5_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[11]));
        V4_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[10]));
        V3_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[9]));
        V2_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[8]));
        V1_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[7]));
        AVF_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[6]));
        AVL_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[5]));
        AVR_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[4]));
        III_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[3]));
        II_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[2]));
        I_OFFSET=QString::number(static_cast<int>(OFFSET_tmp[1]));


        Pluse_OFFSET=QString::number(static_cast<int>(OFFSET_tmp_plus[1]));
        Pluse1_OFFSET=QString::number(static_cast<int>(OFFSET_tmp_plus[2]));
        Pluse2_OFFSET=QString::number(static_cast<int>(OFFSET_tmp_plus[3]));
    }

}
    else
    {


    //12ch
    //Data.RecSetting.PrintModinfo.Mode=RECORDMODE_AUTO_12;
    if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_12 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_12|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_1|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_2|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_3)
    {
        //       V6_OFFSET="86";
        //       V5_OFFSET="412";
        //       V4_OFFSET="652";
        //       V3_OFFSET="892";
        //       V2_OFFSET="1132";
        //       V1_OFFSET="1372";
        //       AVF_OFFSET="86";
        //       AVL_OFFSET="412";
        //       AVR_OFFSET="652";
        //       III_OFFSET="892";
        //        II_OFFSET="1132";
        //         I_OFFSET="1372";
        V6_OFFSET="68";
        V5_OFFSET="200";
        V4_OFFSET="332";
        V3_OFFSET="464";
        V2_OFFSET="596";
        V1_OFFSET="728";
        AVF_OFFSET="860";
        AVL_OFFSET="992";
        AVR_OFFSET="1124";
        III_OFFSET="1256";
        II_OFFSET="1388";
        I_OFFSET="1520";
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6)
    {

        V6_OFFSET="135";
        V5_OFFSET="402";
        V4_OFFSET="669";
        V3_OFFSET="936";
        V2_OFFSET="1203";
        V1_OFFSET="1470";
        AVF_OFFSET="135";
        AVL_OFFSET="402";
        AVR_OFFSET="669";
        III_OFFSET="936";
        II_OFFSET="1203";
        I_OFFSET="1470";
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_1)
    {
        V6_OFFSET="348";
        V5_OFFSET="576";
        V4_OFFSET="804";
        V3_OFFSET="1032";
        V2_OFFSET="1260";
        V1_OFFSET="1488";

        AVF_OFFSET="348";
        AVL_OFFSET="576";
        AVR_OFFSET="804";
        III_OFFSET="1032";
        II_OFFSET="1260";
        I_OFFSET="1488";

        Pluse_OFFSET="120";


    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_2 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_2)
    {
        V6_OFFSET="496";
        V5_OFFSET="696";
        V4_OFFSET="896";
        V3_OFFSET="1096";
        V2_OFFSET="1296";
        V1_OFFSET="1496";

        AVF_OFFSET="496";
        AVL_OFFSET="696";
        AVR_OFFSET="896";
        III_OFFSET="1096";
        II_OFFSET="1296";
        I_OFFSET="1496";


        Pluse1_OFFSET="96";
        Pluse_OFFSET="296";


    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_3 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_3)
    {
        V6_OFFSET="608";
        V5_OFFSET="784";
        V4_OFFSET="960";
        V3_OFFSET="1136";
        V2_OFFSET="1312";
        V1_OFFSET="1488";

        AVF_OFFSET="608";
        AVL_OFFSET="784";
        AVR_OFFSET="960";
        III_OFFSET="1136";
        II_OFFSET="1312";
        I_OFFSET="1488";

        Pluse2_OFFSET="80";
        Pluse1_OFFSET="256";
        Pluse_OFFSET="432";


    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_1)
    {

        V6_OFFSET="600";
        V5_OFFSET="1000";
        V4_OFFSET="1400";

        V3_OFFSET="600";
        V2_OFFSET="1000";
        V1_OFFSET="1400";

        AVF_OFFSET="600";
        AVL_OFFSET="1000";
        AVR_OFFSET="1400";

        III_OFFSET="600";  //"637";
        II_OFFSET="1000";  //"1062";
        I_OFFSET="1400";  //"1487";

        Pluse_OFFSET="200"; //"212";
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_2 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_2)
    {

        V6_OFFSET="800";
        V5_OFFSET="1120";
        V4_OFFSET="1440";

        V3_OFFSET="800";
        V2_OFFSET="1120";
        V1_OFFSET="1440";

        AVF_OFFSET="800";
        AVL_OFFSET="1120";
        AVR_OFFSET="1440";

        III_OFFSET="800";  //"850";
        II_OFFSET="1120";  //"1190";
        I_OFFSET="1440";  //"1500";

        Pluse1_OFFSET="160";  //"170";
        Pluse_OFFSET="480";  //"510";
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_3 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_3)
    {

        V6_OFFSET="936";
        V5_OFFSET="1203";
        V4_OFFSET="1470";

        V3_OFFSET="936";
        V2_OFFSET="1203";
        V1_OFFSET="1470";

        AVF_OFFSET="936";
        AVL_OFFSET="1203";
        AVR_OFFSET="1470";

        III_OFFSET="936";
        II_OFFSET="1203";
        I_OFFSET="1470";

        Pluse2_OFFSET="135";
        Pluse1_OFFSET="402";
        Pluse_OFFSET="669";
    }
}
if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_1||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_2||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_3)
{

        switch(Data.RecSetting.PrintModinfo.LenOfRhythmRec)
        {
        case LEN_30_SEC:  TimeRhythm=30 ;break;
        case LEN_60_SEC:  TimeRhythm=60 ;break;
        case LEN_90_SEC:   TimeRhythm=90 ;break;
        case LEN_120_SEC: TimeRhythm=120;break;
        case LEN_150_SEC: TimeRhythm=150;break;
       case LEN_180_SEC: TimeRhythm=180;break;
       };
    switch(Data.RecSetting.RecInfo.PaperSpeed)
    {
    case PAPER_SPEED_6_25:  {rec_speed="6.25";break;}
    case PAPER_SPEED_12_5:  {rec_speed="12.5";break;}
    case PAPER_SPEED_25:    {rec_speed="25.0";break;}
    case PAPER_SPEED_50:    {rec_speed="50.0";break;}
    default:                {rec_speed="25.0";}
    };
         if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_1)      choose_mode="RHYTHM_1";
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_2)      choose_mode="RHYTHM_2";
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_3)      choose_mode="RHYTHM_3";
    if(rec_speed=="6.25")
    {
        if(choose_mode=="RHYTHM_1")
        {

                if(TimeRhythm==30||TimeRhythm==60||TimeRhythm==90)
                {
                    line=4;

                }

                else if(TimeRhythm==120||TimeRhythm==150||TimeRhythm==180)
                {
                    line=6;

                }




        }
        else if(choose_mode=="RHYTHM_2")
        {
            if(TimeRhythm==30||TimeRhythm==60||TimeRhythm==90)
            {
                line=8;


            }

             else if(TimeRhythm==120||TimeRhythm==150||TimeRhythm==180)
            {
                line=12;

            }

        }
        else if(choose_mode=="RHYTHM_3")
        {
            line=12;

        }
    }
    else if(rec_speed=="12.5")
    {
        if(choose_mode=="RHYTHM_1")
        {
          if(TimeRhythm==30||TimeRhythm==60||TimeRhythm==90)
            {
                line=6;

            }

             else if(TimeRhythm==120||TimeRhythm==150||TimeRhythm==180)
            {
                line=8;

            }


        }
        else if(choose_mode=="RHYTHM_2")
        {
            if(TimeRhythm==30||TimeRhythm==60||TimeRhythm==90)
              {
                  line=8;

              }

               else if(TimeRhythm==120||TimeRhythm==150||TimeRhythm==180)
              {
                  line=12;

              }



        }
        else if(choose_mode=="RHYTHM_3")
        {
            line=12;

        }
    }
    else if(rec_speed=="25.0")
    {
        if(choose_mode=="RHYTHM_1")
        {
            if(TimeRhythm==30||TimeRhythm==60)
            {
                line=8;


            }

            else if(TimeRhythm==90||TimeRhythm==120||TimeRhythm==150||TimeRhythm==180)
            {
                line=12;

            }

        }
        else if(choose_mode=="RHYTHM_2")
        {
     line=12;


        }
        else if(choose_mode=="RHYTHM_3")
        {
            line=12;

        }
    }
    else if(rec_speed=="50.0")
    {
        line=12;
    }

if(line==4)
{

            AVR_OFFSET="200";

            III_OFFSET="600";
            II_OFFSET="1000";
            I_OFFSET="1400";
}
else if(line==6)
{


            AVF_OFFSET="133";
            AVL_OFFSET="399";
            AVR_OFFSET="665";

            III_OFFSET="931";
            II_OFFSET="1197";
            I_OFFSET="1463";
}
else if(line==8)
{

            V2_OFFSET="100";
            V1_OFFSET="300";

            AVF_OFFSET="500";
            AVL_OFFSET="700";
            AVR_OFFSET="900";

            III_OFFSET="1100";
            II_OFFSET="1300";
            I_OFFSET="1500";
}
else if(line==12)
{
            V6_OFFSET="66";
            V5_OFFSET="199";
            V4_OFFSET="332";

            V3_OFFSET="465";
            V2_OFFSET="598";
            V1_OFFSET="731";

            AVF_OFFSET="864";
            AVL_OFFSET="997";
            AVR_OFFSET="1130";

            III_OFFSET="1263";
            II_OFFSET="1396";
            I_OFFSET="1529";
}

}
    if (I_OFFSET.toInt()<25)  I_OFFSET="25";
    if (II_OFFSET.toInt()<25) II_OFFSET="25";
    if (III_OFFSET.toInt()<25)III_OFFSET="25";
    if (AVR_OFFSET.toInt()<25)AVR_OFFSET="25";
    if (AVL_OFFSET.toInt()<25)AVL_OFFSET="25";
    if (AVF_OFFSET.toInt()<25)AVF_OFFSET="25";
    if (V1_OFFSET.toInt()<25) V1_OFFSET="25";
    if (V2_OFFSET.toInt()<25) V2_OFFSET="25";
    if (V3_OFFSET.toInt()<25) V3_OFFSET="25";
    if (V4_OFFSET.toInt()<25) V4_OFFSET="25";
    if (V5_OFFSET.toInt()<25) V5_OFFSET="25";
    if (V6_OFFSET.toInt()<25) V6_OFFSET="25";
    if (Pluse_OFFSET.toInt()<25) Pluse_OFFSET="25";
    if (Pluse1_OFFSET.toInt()<25) Pluse1_OFFSET="25";
    if (Pluse2_OFFSET.toInt()<25) Pluse2_OFFSET="25";


    //Aalizadeh --- Head_Paper_Offset(64) vahed be bala shift midahim
    I_OFFSET=QString::number(static_cast<int>(I_OFFSET.toInt()+Head_Paper_Offset));
    II_OFFSET=QString::number(static_cast<int>(II_OFFSET.toInt()+Head_Paper_Offset));
    III_OFFSET=QString::number(static_cast<int>(III_OFFSET.toInt()+Head_Paper_Offset));
    AVR_OFFSET=QString::number(static_cast<int>(AVR_OFFSET.toInt()+Head_Paper_Offset));
    AVL_OFFSET=QString::number(static_cast<int>(AVL_OFFSET.toInt()+Head_Paper_Offset));
    AVF_OFFSET=QString::number(static_cast<int>(AVF_OFFSET.toInt()+Head_Paper_Offset));
    V1_OFFSET=QString::number(static_cast<int>(V1_OFFSET.toInt()+Head_Paper_Offset));
    V2_OFFSET=QString::number(static_cast<int>(V2_OFFSET.toInt()+Head_Paper_Offset));
    V3_OFFSET=QString::number(static_cast<int>(V3_OFFSET.toInt()+Head_Paper_Offset));
    V4_OFFSET=QString::number(static_cast<int>(V4_OFFSET.toInt()+Head_Paper_Offset));
    V5_OFFSET=QString::number(static_cast<int>(V5_OFFSET.toInt()+Head_Paper_Offset));
    V6_OFFSET=QString::number(static_cast<int>(V6_OFFSET.toInt()+Head_Paper_Offset));
    Pluse_OFFSET=QString::number(static_cast<int>(Pluse_OFFSET.toInt()+Head_Paper_Offset));
    Pluse1_OFFSET=QString::number(static_cast<int>(Pluse1_OFFSET.toInt()+Head_Paper_Offset));
    Pluse2_OFFSET=QString::number(static_cast<int>(Pluse2_OFFSET.toInt()+Head_Paper_Offset));


    I_OFFSET_Annotation=QString::number(static_cast<int>(I_OFFSET.toInt()-Center_Annotation));
    II_OFFSET_Annotation=QString::number(static_cast<int>(II_OFFSET.toInt()-Center_Annotation));
    III_OFFSET_Annotation=QString::number(static_cast<int>(III_OFFSET.toInt()-Center_Annotation));
    AVR_OFFSET_Annotation=QString::number(static_cast<int>(AVR_OFFSET.toInt()-Center_Annotation));
    AVL_OFFSET_Annotation=QString::number(static_cast<int>(AVL_OFFSET.toInt()-Center_Annotation));
    AVF_OFFSET_Annotation=QString::number(static_cast<int>(AVF_OFFSET.toInt()-Center_Annotation));
    V1_OFFSET_Annotation=QString::number(static_cast<int>(V1_OFFSET.toInt()-Center_Annotation));
    V2_OFFSET_Annotation=QString::number(static_cast<int>(V2_OFFSET.toInt()-Center_Annotation));
    V3_OFFSET_Annotation=QString::number(static_cast<int>(V3_OFFSET.toInt()-Center_Annotation));
    V4_OFFSET_Annotation=QString::number(static_cast<int>(V4_OFFSET.toInt()-Center_Annotation));
    V5_OFFSET_Annotation=QString::number(static_cast<int>(V5_OFFSET.toInt()-Center_Annotation));
    V6_OFFSET_Annotation=QString::number(static_cast<int>(V6_OFFSET.toInt()-Center_Annotation));
    Pluse_OFFSET_Annotation=QString::number(static_cast<int>(Pluse_OFFSET.toInt()-Center_Annotation));
    Pluse1_OFFSET_Annotation=QString::number(static_cast<int>(Pluse1_OFFSET.toInt()-Center_Annotation));
    Pluse2_OFFSET_Annotation=QString::number(static_cast<int>(Pluse2_OFFSET.toInt()-Center_Annotation));

}




void Recorder::Start_Rec()
{
//Data.RecSetting.RecStatus=REC_STATUS_RHYTHM;
//    _FileDataIn.close();
//    QString path = "/home/";
//    _FileDataIn.setFileName(path+"DataOuttt"+ QString::number( namefile++) +".txt");
//    _FileDataIn.open(QFile::WriteOnly);
    //counter_recorder=0;
    mesurment_flag=0;
line=0;
stop_key_rec=0;
    space=0;
    delay_fo_end=0;
    measurment_status=false;
quint32 end_time=0;
quint32 end_time_review=0;
quint32 changeGroupTime=0;
change_group=0;
    //data_rec.clear();
    //#if (RECORDER_DEVICE==BOARD)
    // file.open(QIODevice::ReadOnly);


    //#endif
    //  file.open(QIODevice::ReadOnly);
    //_OutData.HardwareError=true ;
    //  QProcess1.execute("/bin/sh -c \"echo 1 > /sys/class/gpio/pioB16/value\"");

    // QProcess1.execute("/bin/sh -c \"echo 0 > /sys/class/gpio/pioB16/value\"");

    //    file1.seek(0);
    //    file1.write("1");
    //    file1.close();

    //    file1.open(QIODevice::ReadOnly);
    //    file1.seek(0);
    //    file1.write("0");
    //    file1.close();

    ReferenceLead[0]=Data.RecSetting.PrintModinfo.RhythmLead[0];
    ReferenceLead[1]=Data.RecSetting.PrintModinfo.RhythmLead[1];
    ReferenceLead[2]=Data.RecSetting.PrintModinfo.RhythmLead[2];
    if(ReferenceLead[0]>=ECG_LEAD_NUM_SIZE||ReferenceLead[0]==NULL)ReferenceLead[0]=0;
    if(ReferenceLead[1]>=ECG_LEAD_NUM_SIZE||ReferenceLead[1]==NULL)ReferenceLead[1]=0;
    if(ReferenceLead[2]>=ECG_LEAD_NUM_SIZE||ReferenceLead[2]==NULL)ReferenceLead[2]=0;
    //ReferenceLead[1]=9;
    //ReferenceLead[2]=10;

    //Data.RecSetting.PrintModinfo.Mode=RECORDMODE_AUTO_6 ;
    OFFSET_SET();
    //V6_OFFSET="100";
    //V5_OFFSET="500";
    //V4_OFFSET="700";
    //V3_OFFSET="900";
    //V2_OFFSET="1000";
    //V1_OFFSET="1200";
    //AVF_OFFSET="100";
    //AVL_OFFSET="500";
    //AVR_OFFSET="700";
    //III_OFFSET="900";
    // II_OFFSET="1000";
    //  I_OFFSET="1200";


    //I_OFFSET_Annotation="1200";
    //II_OFFSET_Annotation="1000";
    //III_OFFSET_Annotation="900";
    //        AVR_OFFSET_Annotation="700";
    //        AVL_OFFSET_Annotation="500";
    //        AVF_OFFSET_Annotation="100";
    //        V1_OFFSET_Annotation="1200";
    //        V2_OFFSET_Annotation="1000";
    //        V3_OFFSET_Annotation="900";
    //        V4_OFFSET_Annotation="700";
    //        V5_OFFSET_Annotation="500";
    //        V6_OFFSET_Annotation="100";

    for(quint8 i=0;i<ECG_LEAD_NUM_SIZE;i++)
    {
        buffer_sync[i].clear();
        index_sync[i]=SYNC_OFFSET;
        //_OutData.CountRec[i]=0;
    }

    con=0;
    size=0;
    send_group_state=0;
    start_recording=0;
    // Data.RecSetting.RecStatus=REC_STATUS_NORMAL;
    // Data.RecSetting.PrintModinfo.Mode=RECORDMODE_AUTO_6;

    if(Data.RecSetting.RecStatus==REC_STATUS_REVIEW || Data.RecSetting.RecStatus==REC_STATUS_COPY )Review_mode=true;
    else Review_mode=false;
    if(Data.RecSetting.RecStatus!=REC_STATUS_REVIEW &&  (Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_1_1||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_1||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_2||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_3||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_3||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_12||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_2||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_1))
    {
        log_start=true;
    }
    RythmLead[0].clear();
    RythmLead[1].clear();
    RythmLead[2].clear();
    RythmLead_index=0;
    state_lead=0;
    data_rec.clear();
    buffer_rhythm[0].clear();
    buffer_rhythm[1].clear();
    buffer_rhythm[2].clear();
    buffer_rhythm_by_lead[0].clear();
    buffer_rhythm_by_lead[1].clear();
    buffer_rhythm_by_lead[2].clear();
    buffer_rhythm_by_lead[3].clear();
    buffer_rhythm_by_lead[4].clear();
    buffer_rhythm_by_lead[5].clear();
    buffer_rhythm_by_lead[6].clear();
    buffer_rhythm_by_lead[7].clear();
    buffer_rhythm_by_lead[8].clear();
    buffer_rhythm_by_lead[9].clear();
    buffer_rhythm_by_lead[10].clear();
    buffer_rhythm_by_lead[11].clear();

    first=1;

    if(Data.RecSetting.UserSettingInfo.Measurment!=MEAS_DISABLE
         && (REC_STATUS_PERIODIC == Data.RecSetting.RecStatus || REC_STATUS_NORMAL ==Data.RecSetting.RecStatus)
         && (Data.RecSetting.PrintModinfo.Mode >= RECORDMODE_AUTO_1_1 &&Data.RecSetting.PrintModinfo.Mode<= RECORDMODE_AUTO_12)
         && (Data.RecSetting.PrintModinfo.RecState==REC_STATE_SYNC))
    {
       measurment_status=true;
    }
else if((REC_STATUS_COPY == Data.RecSetting.RecStatus || REC_STATUS_REVIEW ==Data.RecSetting.RecStatus)&&Data.RecSetting.PrintModinfo.RealRecState==REC_STATE_SYNC
            &&Data.RecSetting.UserSettingInfo.Measurment!=MEAS_DISABLE&& (Data.RecSetting.PrintModinfo.Mode >= RECORDMODE_AUTO_1_1 &&Data.RecSetting.PrintModinfo.Mode<= RECORDMODE_AUTO_12))
    {
      measurment_status=true;
    }

//    if(Data.RecSetting.UserSettingInfo.Measurment!=MEAS_DISABLE)
//    {
//         measurment_status=true;
//    }

    // Data.RecSetting.RecInfo.PaperSpeed=PAPER_SPEED_25;
    switch(Data.RecSetting.RecInfo.PaperSpeed)
    {
    case PAPER_SPEED_6_25:  {rec_speed="6.25";rec_speed_int=6;space_length=speed62_space_length;break;}
    case PAPER_SPEED_12_5:  {rec_speed="12.5";rec_speed_int=12;space_length=speed125_space_length;break;}
    case PAPER_SPEED_25:    {rec_speed="25.0";rec_speed_int=25;space_length=speed250_space_length;break;}
    case PAPER_SPEED_50:    {rec_speed="50.0";rec_speed_int=50;space_length=speed500_space_length;break;}
    default:                {rec_speed="25.0";rec_speed_int=25;space_length=speed250_space_length;}
    };

    // ReadyReadStatus();
    printHeader();
    //Data.RecSetting.PrintModinfo.Mode=RECORDMODE_AUTO_3_1;
    //Data.RecSetting.RecInfo.RecTime=REC_TIME_6;
    RecTime=Data.RecSetting.RecInfo.RecTime+3;

    //    switch(Data.RecSetting.PrintModinfo.RhythmLead[0])
    //        {
    //        case ECG_LEAD_I:   ReferenceLead[0]=0;break;
    //        case ECG_LEAD_II: =ReferenceLead[0]=1;break;
    //        case ECG_LEAD_III: ReferenceLead[0]=2;break;
    //        case ECG_LEAD_AVR: ReferenceLead[0]=3;break;
    //        case ECG_LEAD_AVL: ReferenceLead[0]=4;break;
    //        case ECG_LEAD_AVF: ReferenceLead[0]=5;break;
    //        case ECG_LEAD_V1:  ReferenceLead[0]=6;break;
    //        case ECG_LEAD_V2:  ReferenceLead[0]=7;break;
    //        case ECG_LEAD_V3:  ReferenceLead[0]=8;break;
    //        case ECG_LEAD_V4:  ReferenceLead[0]=9;break;
    //        case ECG_LEAD_V5:  ReferenceLead[0]=10;break;
    //        case ECG_LEAD_V6:  ReferenceLead[0]=11;break;
    //        default:           ReferenceLead[0]=2;
    //        };

    if(2<Data.RecSetting.RecInfo.RecTime+3 && Data.RecSetting.RecInfo.RecTime+3<13)
    {
        rec_time_draw=Data.RecSetting.RecInfo.RecTime+3;
    }
    else
    {
        rec_time_draw=5 ;
    }
    REC_State=REC_ISSTART;
    //Data.RecSetting.PrintModinfo.Mode=RECORDMODE_AUTO_12;
    switch(Data.RecSetting.PrintModinfo.Mode)
    {
    case RECORDMODE_MANUAL_1_1:   choose_mode="MANUAL 1+1";Automode=false;break; //Annotation(1,1,1);
    case RECORDMODE_MANUAL_3:     choose_mode="MANUAL 3";  Automode=false;break;//Annotation(3,1,0);
    case RECORDMODE_MANUAL_3_1:   choose_mode="MANUAL 3+1";Automode=false;break; //Annotation(3,1,1);
    case RECORDMODE_MANUAL_3_2:   choose_mode="MANUAL 3+2";Automode=false;break;
    case RECORDMODE_MANUAL_3_3:   choose_mode="MANUAL 3+3";Automode=false;break;
    case RECORDMODE_MANUAL_6_1:   choose_mode="MANUAL 6+1";Automode=false;break;
    case RECORDMODE_MANUAL_6_2:   choose_mode="MANUAL 6+2";Automode=false;break;
    case RECORDMODE_MANUAL_6_3:   choose_mode="MANUAL 6+3";Automode=false;break;
    case RECORDMODE_AUTO_1_1:     choose_mode="AUTO 1+1"; Annotation(1,1,1);Automode=true;SendGroup(1,1);break;
    case RECORDMODE_MANUAL_6:     choose_mode="MANUAL 6";  Automode=false;break;//Annotation(1,1,1);
    case RECORDMODE_AUTO_3:       choose_mode="AUTO 3";    Annotation(3,1,0);Automode=true;SendGroup(3,1);break;
    case RECORDMODE_AUTO_3_1:     choose_mode="AUTO 3+1";  Annotation(3,1,1);Automode=true;SendGroup(3,1);break;
    case RECORDMODE_AUTO_3_2:     choose_mode="AUTO 3+2";  Annotation(3,1,2);Automode=true;SendGroup(3,1);break;
    case RECORDMODE_AUTO_3_3:     choose_mode="AUTO 3+3";  Annotation(3,1,3);Automode=true;SendGroup(3,1);break;
    case RECORDMODE_AUTO_6:       choose_mode="AUTO 6";    Annotation(6,1,0);Automode=true;SendGroup(6,1);break;
    case RECORDMODE_AUTO_6_3:     choose_mode="AUTO 6+3";  Annotation(6,1,3);Automode=true;SendGroup(6,1);break;
    case RECORDMODE_AUTO_6_2:     choose_mode="AUTO 6+2";  Annotation(6,1,2);Automode=true;SendGroup(6,1);break;
    case RECORDMODE_AUTO_6_1:     choose_mode="AUTO 6+1";  Annotation(6,1,1);Automode=true;SendGroup(6,1);break;
    case RECORDMODE_RHYTHM_1:       choose_mode="RHYTHM_1";      rhythm();Automode=true;break;
        case RECORDMODE_RHYTHM_2:       choose_mode="RHYTHM_2";      rhythm();Automode=true;break;
        case RECORDMODE_RHYTHM_3:       choose_mode="RHYTHM_3";      rhythm();Automode=true;break;
    case RECORDMODE_AUTO_12:      choose_mode="AUTO 12";    Annotation(12,0,0);Automode=true;break;SendGroup(12,1);
    case RECORDMODE_MANUAL_12:      choose_mode="MANUAL 12";    Automode=false;break;//SendGroup(6,1);
    default:                      choose_mode="Error";
    };
    if(Automode==true && Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM_1 && Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM_2 && Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM_3)
    {
        end_time=0;

    if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_1||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_2||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_3)
    {
                 if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=6800;
            else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=6000;
            else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=9200;
            else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=9000;

    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_1||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_2||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_3)
    {
        if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=3300;
    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=3600;
    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=4500;
    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=4700;
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_12)
    {
        if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=1500;
    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=1800;
    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=2200;
    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=2400;
    }
    end_time*=RecTime;
    if(Data.RecSetting.UserSettingInfo.Header==STATUS_ON)
    {
        if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=20000;
    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=18000;
    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=18000;
    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=16000;
      changeGroupTime+=8000;
    }
    else
    {
        if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=17000;
    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=14000;
    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=14000;
    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=12000;
        changeGroupTime+=5300;
    }
    if(Data.RecSetting.UserSettingInfo.Measurment==MEAS_DISABLE)end_time+=0;
   else if(Data.RecSetting.UserSettingInfo.Measurment==MEAS_GLOBAL)end_time+=14000;
   else if(Data.RecSetting.UserSettingInfo.Measurment==MEAS_DETAILS)end_time+=20000;



    if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25) changeGroupTime=((RecTime+2)*1700)+changeGroupTime;
else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)changeGroupTime=((RecTime+1)*1750)+changeGroupTime;
else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)changeGroupTime=((RecTime+0.5)*2300)+changeGroupTime;
else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)changeGroupTime=((RecTime)*2500)+changeGroupTime;
send_group_change.start(changeGroupTime);

send_msg_end.start(end_time-7000);
}
    else if( Automode==true && (Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM_1 || Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM_2 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_3))
    {
      end_time=0;
      end_time_review=0;
        if(Data.RecSetting.PrintModinfo.LenOfRhythmRec==LEN_30_SEC)
        {
            if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_1 )
            {
                     if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=30000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=18000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=16000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=11000;

            }
            else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_2)
                {
                         if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=30000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=22000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=20000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=16000;
                }
                else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_3)
                    {
                             if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=30000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=22000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=25000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=23000;
                    }
              end_time+=30000;
              end_time_review+=30000;
        }
        else if(Data.RecSetting.PrintModinfo.LenOfRhythmRec==LEN_60_SEC)
        {
            if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_1 )
            {
                     if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=44000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=27000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=25000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=17000;
            }
            else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_2)
                {
                         if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=44000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=36000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=31000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=29000;
                }
                else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_3)
                    {
                             if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=44000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=34000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=43000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=40000;
                    }
              end_time+=60000;
              end_time_review+=60000;
        }
        else if(Data.RecSetting.PrintModinfo.LenOfRhythmRec==LEN_90_SEC)
        {
            if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_1 )
            {
                     if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=57000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=35000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=25000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=21000;
            }
            else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_2)
                {
                         if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=57000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=47000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=43000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=40000;
                }
                else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_3)
                    {
                             if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=57000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=47000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=61000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=60000;
                    }
  end_time+=90000;
  end_time_review+=90000;
        }

        else if(Data.RecSetting.PrintModinfo.LenOfRhythmRec==LEN_120_SEC)
        {
            if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_1 )
            {
                     if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=52000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=34000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=30000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=29000;
            }
            else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_2)
                {
                         if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=52000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=43000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=54000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=53000;
                }
                else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_3)
                    {
                             if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=69000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=59000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=79000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=78000;
                    }
  end_time+=120000;
  end_time_review+=120000;
        }
        else if(Data.RecSetting.PrintModinfo.LenOfRhythmRec==LEN_150_SEC)
        {
            if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_1 )
            {
                     if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=60000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=41000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=36000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=35000;
            }
            else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_2)
                {
                         if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=60000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=52000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=66000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=66000;
                }
                else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_3)
                    {
                             if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=82000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=74000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=96000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=96000;
                    }
  end_time+=150000;
  end_time_review+=150000;
        }
        else if(Data.RecSetting.PrintModinfo.LenOfRhythmRec==LEN_180_SEC)
        {
            if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_1 )
            {
                     if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=67000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=46000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=42000;
                else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=41000;
            }
            else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_2)
                {
                         if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=67000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=58000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=77000;
                    else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=76000;
                }
                else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_3)
                    {
                             if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=93000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=85000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=114000;
                        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=113000;
                    }
  end_time+=180000;
  end_time_review+=180000;
        }


        if(Data.RecSetting.UserSettingInfo.Header==STATUS_ON)
        {
            if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=6000;
        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=6000;
        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=6000;
        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=6000;
        }
        else
        {
            if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_6_25)end_time+=2000;
        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_12_5)end_time+=2000;
        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_25)end_time+=2000;
        else if(Data.RecSetting.RecInfo.PaperSpeed==PAPER_SPEED_50)end_time+=2000;
        }




  if( Review_mode!=true) send_msg_end.start(end_time-7000);
  else send_msg_end.start((end_time-7000)-end_time_review);
    }

    // Auto6_Part1();
    //_delay.start();




    if( _OutData.OpenDoor==false && _OutData.PaperOut==false )//_OutData.HardwareError==false &&
    {

        //  Timer_Data_Log_real.start();
        // Timer_Draw_real.start();
        Group_LEAD_draw=1;
        sendisrecording();
        //Data.RecSetting.RecStatus=REC_STATUS_NORMAL;
        //Data.RecSetting.RecStatus=REC_STATUS_RHYTHM;
        if((choose_mode!="RHYTHM_1"&&choose_mode!="RHYTHM_2"&&choose_mode!="RHYTHM_3") && (Data.RecSetting.RecStatus==REC_STATUS_NORMAL || Data.RecSetting.RecStatus==REC_STATUS_PERIODIC ||Data.RecSetting.RecStatus==REC_STATUS_PERIODIC_RHYTHM) && Automode==true)
        {
            _delay.start();
        }
        else if((choose_mode=="RHYTHM_1"||choose_mode=="RHYTHM_2"||choose_mode=="RHYTHM_3" )&& (Data.RecSetting.RecStatus==REC_STATUS_RHYTHM || Data.RecSetting.RecStatus==REC_STATUS_PERIODIC_RHYTHM) && Automode==true )
        {
            _RhythmDelay.setInterval((TimeRhythm)*1000);
            _RhythmDelay.start();
            log_start=true;
        }
        else if((Data.RecSetting.RecStatus==REC_STATUS_REVIEW || Data.RecSetting.RecStatus==REC_STATUS_COPY) && Automode==true)
        {
            Review_mode=true;
            log_start=false;
            if((choose_mode!="RHYTHM_1"&&choose_mode!="RHYTHM_2"&&choose_mode!="RHYTHM_3" ))Review();
          else RHYTHM_Review();
           //else RhythmDelay_timeout();
            Timer_Data_Log_real.start();
            //send_group_Timer.start();
        }
        else if((Data.RecSetting.RecStatus==REC_STATUS_NORMAL || Data.RecSetting.RecStatus==REC_STATUS_PERIODIC ||Data.RecSetting.RecStatus==REC_STATUS_PERIODIC_RHYTHM) && Automode==false)
        {
            REC_State=REC_ISSTART;
            log_start=true;
            _delay.start();
            // manual();
        }
        else if(Data.RecSetting.RecStatus==REC_STATUS_TEST)
        {

            REC_Test();
        }
    }

}

/************************************************************************************//*!**
* @fn    void Recorder::getData(RecData receive)
* @berif ...
*
* @par
* ...
*
* @author        Mohamamd shokri
* @version       1.0
* @date          ...
*
* @param[in]     ...         ...
* @param[out]    ...         ...
*
* @return        None
*
******************************************************************************************/
void Recorder::rhythm()
{
    QString annotationField[12];//=NULL;
    QString tem=NULL;
    QString lead_rhythm[3];
    QString lengh_annot=NULL;
    line=0;
    switch(Data.RecSetting.PrintModinfo.LenOfRhythmRec)
    {
    case LEN_30_SEC:  TimeRhythm=30 ;break;
    case LEN_60_SEC:  TimeRhythm=60 ;break;
    case LEN_90_SEC:   TimeRhythm=90 ;break;
    case LEN_120_SEC: TimeRhythm=120;break;
    case LEN_150_SEC: TimeRhythm=150;break;
   case LEN_180_SEC: TimeRhythm=180;break;
   };
        if(ReferenceLead[0]==0)lead_rhythm[0]="(I)   ";
   else if(ReferenceLead[0]==1)lead_rhythm[0]="(II)  ";
   else if(ReferenceLead[0]==2)lead_rhythm[0]="(V1)  ";
   else if(ReferenceLead[0]==3)lead_rhythm[0]="(V2)  ";
   else if(ReferenceLead[0]==4)lead_rhythm[0]="(V3)  ";
   else if(ReferenceLead[0]==5)lead_rhythm[0]="(V4)  ";
   else if(ReferenceLead[0]==6)lead_rhythm[0]="(V5)  ";
   else if(ReferenceLead[0]==7)lead_rhythm[0]="(V6)  ";
   else if(ReferenceLead[0]==8)lead_rhythm[0]="(III) ";
   else if(ReferenceLead[0]==9)lead_rhythm[0]="(aVR) ";
   else if(ReferenceLead[0]==10)lead_rhythm[0]="(aVL) ";
   else if(ReferenceLead[0]==11)lead_rhythm[0]="(aVF) ";

        if(ReferenceLead[1]==0)lead_rhythm[1]="(I)   ";
   else if(ReferenceLead[1]==1)lead_rhythm[1]="(II)  ";
   else if(ReferenceLead[1]==2)lead_rhythm[1]="(V1)  ";
   else if(ReferenceLead[1]==3)lead_rhythm[1]="(V2)  ";
   else if(ReferenceLead[1]==4)lead_rhythm[1]="(V3)  ";
   else if(ReferenceLead[1]==5)lead_rhythm[1]="(V4)  ";
   else if(ReferenceLead[1]==6)lead_rhythm[1]="(V5)  ";
   else if(ReferenceLead[1]==7)lead_rhythm[1]="(V6)  ";
   else if(ReferenceLead[1]==8)lead_rhythm[1]="(III) ";
   else if(ReferenceLead[1]==9)lead_rhythm[1]="(aVR) ";
   else if(ReferenceLead[1]==10)lead_rhythm[1]="(aVL) ";
   else if(ReferenceLead[1]==11)lead_rhythm[1]="(aVF) ";

        if(ReferenceLead[2]==0)lead_rhythm[2]="(I)   ";
   else if(ReferenceLead[2]==1)lead_rhythm[2]="(II)  ";
   else if(ReferenceLead[2]==2)lead_rhythm[2]="(V1)  ";
   else if(ReferenceLead[2]==3)lead_rhythm[2]="(V2)  ";
   else if(ReferenceLead[2]==4)lead_rhythm[2]="(V3)  ";
   else if(ReferenceLead[2]==5)lead_rhythm[2]="(V4)  ";
   else if(ReferenceLead[2]==6)lead_rhythm[2]="(V5)  ";
   else if(ReferenceLead[2]==7)lead_rhythm[2]="(V6)  ";
   else if(ReferenceLead[2]==8)lead_rhythm[2]="(III) ";
   else if(ReferenceLead[2]==9)lead_rhythm[2]="(aVR) ";
   else if(ReferenceLead[2]==10)lead_rhythm[2]="(aVL) ";
   else if(ReferenceLead[2]==11)lead_rhythm[2]="(aVF) ";


    if(rec_speed=="6.25")
    {
        if(choose_mode=="RHYTHM_1")
        {

                if(TimeRhythm==30)
                {
                    lengh_annot="15";
                    line=4;
                annotationField[0]=lead_rhythm[0]+"00-7.5S  ";
                annotationField[1]=lead_rhythm[0]+"7.5-15S  ";
                annotationField[2]=lead_rhythm[0]+"15-22.5S ";
                annotationField[3]=lead_rhythm[0]+"22.5-30S ";
                }
                else if(TimeRhythm==60)
                {
                      lengh_annot="13";
                    line=4;
                    annotationField[0]=lead_rhythm[0]+"00-15S ";
                    annotationField[1]=lead_rhythm[0]+"15-30S ";
                    annotationField[2]=lead_rhythm[0]+"30-45S ";
                    annotationField[3]=lead_rhythm[0]+"45-60S ";
                }
                else if(TimeRhythm==90)
                {
                    lengh_annot="15";
                    line=4;
                    annotationField[0]=lead_rhythm[0]+"00-22.5S ";
                    annotationField[1]=lead_rhythm[0]+"22.5-45S ";
                    annotationField[2]=lead_rhythm[0]+"45-67.5S ";
                    annotationField[3]=lead_rhythm[0]+"67.5-90S ";
                }
                else if(TimeRhythm==120)
                {
                    lengh_annot="15";
                    line=6;
                    annotationField[0]=lead_rhythm[0]+"00-20S   ";
                    annotationField[1]=lead_rhythm[0]+"20-40S   ";
                    annotationField[2]=lead_rhythm[0]+"40-60S   ";
                    annotationField[3]=lead_rhythm[0]+"60-80S   ";
                    annotationField[4]=lead_rhythm[0]+"80-100S  ";
                    annotationField[5]=lead_rhythm[0]+"100-120S ";
                }
                else if(TimeRhythm==150)
                {
                    lengh_annot="15";
                    line=6;
                    annotationField[0]=lead_rhythm[0]+"00-25S   ";
                    annotationField[1]=lead_rhythm[0]+"25-50S   ";
                    annotationField[2]=lead_rhythm[0]+"50-75S   ";
                    annotationField[3]=lead_rhythm[0]+"75-100S  ";
                    annotationField[4]=lead_rhythm[0]+"100-125S ";
                    annotationField[5]=lead_rhythm[0]+"125-150S ";
                }
                else if(TimeRhythm==180)
                {
                    lengh_annot="15";
                    line=6;
                    annotationField[0]=lead_rhythm[0]+"00-30S   ";
                    annotationField[1]=lead_rhythm[0]+"30-60S   ";
                    annotationField[2]=lead_rhythm[0]+"60-90S   ";
                    annotationField[3]=lead_rhythm[0]+"90-120S  ";
                    annotationField[4]=lead_rhythm[0]+"120-150S ";
                    annotationField[5]=lead_rhythm[0]+"150-180S ";
                }



        }
        else if(choose_mode=="RHYTHM_2")
        {
            if(TimeRhythm==30)
            {
                lengh_annot="15";
                line=8;
            annotationField[0]=lead_rhythm[0]+"00-7.5S  ";
            annotationField[1]=lead_rhythm[0]+"7.5-15S  ";
            annotationField[2]=lead_rhythm[0]+"15-22.5S ";
            annotationField[3]=lead_rhythm[0]+"22.5-30S ";
            annotationField[4]=lead_rhythm[1]+"00-7.5S  ";
            annotationField[5]=lead_rhythm[1]+"7.5-15S  ";
            annotationField[6]=lead_rhythm[1]+"15-22.5S ";
            annotationField[7]=lead_rhythm[1]+"22.5-30S ";

            }
            else if(TimeRhythm==60)
            {
                lengh_annot="13";
                line=8;
                annotationField[0]=lead_rhythm[0]+"00-15S ";
                annotationField[1]=lead_rhythm[0]+"15-30S ";
                annotationField[2]=lead_rhythm[0]+"30-45S ";
                annotationField[3]=lead_rhythm[0]+"45-60S ";
                annotationField[4]=lead_rhythm[1]+"00-15S ";
                annotationField[5]=lead_rhythm[1]+"15-30S ";
                annotationField[6]=lead_rhythm[1]+"30-45S ";
                annotationField[7]=lead_rhythm[1]+"45-60S ";
            }
            else if(TimeRhythm==90)
            {
                lengh_annot="15";
                line=8;
                annotationField[0]=lead_rhythm[0]+"00-22.5S ";
                annotationField[1]=lead_rhythm[0]+"22.5-45S ";
                annotationField[2]=lead_rhythm[0]+"45-67.5S ";
                annotationField[3]=lead_rhythm[0]+"67.5-90S ";
                annotationField[4]=lead_rhythm[1]+"00-22.5S ";
                annotationField[5]=lead_rhythm[1]+"22.5-45S ";
                annotationField[6]=lead_rhythm[1]+"45-67.5S ";
                annotationField[7]=lead_rhythm[1]+"67.5-90S ";
            }
            else if(TimeRhythm==120)
            {
                lengh_annot="15";
                line=12;
                annotationField[0]=lead_rhythm[0]+"00-20S   ";
                annotationField[1]=lead_rhythm[0]+"20-40S   ";
                annotationField[2]=lead_rhythm[0]+"40-60S   ";
                annotationField[3]=lead_rhythm[0]+"60-80S   ";
                annotationField[4]=lead_rhythm[0]+"80-100S  ";
                annotationField[5]=lead_rhythm[0]+"100-120S ";
                annotationField[6]=lead_rhythm[1]+"00-20S   ";
                annotationField[7]=lead_rhythm[1]+"20-40S   ";
                annotationField[8]=lead_rhythm[1]+"40-60S   ";
                annotationField[9]=lead_rhythm[1]+"60-80S   ";
                annotationField[10]=lead_rhythm[1]+"80-100S  ";
                annotationField[11]=lead_rhythm[1]+"100-120S ";
            }
            else if(TimeRhythm==150)
            {
                lengh_annot="15";
                line=12;
                annotationField[0]=lead_rhythm[0]+"00-25S   ";
                annotationField[1]=lead_rhythm[0]+"25-50S   ";
                annotationField[2]=lead_rhythm[0]+"50-75S   ";
                annotationField[3]=lead_rhythm[0]+"75-100S  ";
                annotationField[4]=lead_rhythm[0]+"100-125S ";
                annotationField[5]=lead_rhythm[0]+"125-150S ";
                annotationField[6]=lead_rhythm[1]+"00-25S   ";
                annotationField[7]=lead_rhythm[1]+"25-50S   ";
                annotationField[8]=lead_rhythm[1]+"50-75S   ";
                annotationField[9]=lead_rhythm[1]+"75-100S  ";
                annotationField[10]=lead_rhythm[1]+"100-125S ";
                annotationField[11]=lead_rhythm[1]+"125-150S ";
            }
            else if(TimeRhythm==180)
            {
                lengh_annot="15";
                line=12;
                annotationField[0]=lead_rhythm[0]+"00-30S   ";
                annotationField[1]=lead_rhythm[0]+"30-60S   ";
                annotationField[2]=lead_rhythm[0]+"60-90S   ";
                annotationField[3]=lead_rhythm[0]+"90-120S  ";
                annotationField[4]=lead_rhythm[0]+"120-150S ";
                annotationField[5]=lead_rhythm[0]+"150-180S ";
                annotationField[6]=lead_rhythm[1]+"00-30S   ";
                annotationField[7]=lead_rhythm[1]+"30-60S   ";
                annotationField[8]=lead_rhythm[1]+"60-90S   ";
                annotationField[9]=lead_rhythm[1]+"90-120S  ";
                annotationField[10]=lead_rhythm[1]+"120-150S ";
                annotationField[11]=lead_rhythm[1]+"150-180S ";
            }
        }
        else if(choose_mode=="RHYTHM_3")
        {

            line=12;
            if(TimeRhythm==30)
            {
lengh_annot="15";
            annotationField[0]=lead_rhythm[0]+"00-7.5S  ";
            annotationField[1]=lead_rhythm[0]+"7.5-15S  ";
            annotationField[2]=lead_rhythm[0]+"15-22.5S ";
            annotationField[3]=lead_rhythm[0]+"22.5-30S ";
            annotationField[4]=lead_rhythm[1]+"00-7.5S  ";
            annotationField[5]=lead_rhythm[1]+"7.5-15S  ";
            annotationField[6]=lead_rhythm[1]+"15-22.5S ";
            annotationField[7]=lead_rhythm[1]+"22.5-30S ";
            annotationField[8]=lead_rhythm[2]+"00-7.5S  ";
            annotationField[9]=lead_rhythm[2]+"7.5-15S  ";
            annotationField[10]=lead_rhythm[2]+"15-22.5S ";
            annotationField[11]=lead_rhythm[2]+"22.5-30S ";
            }
            else if(TimeRhythm==60)
            {
                lengh_annot="13";
                annotationField[0]=lead_rhythm[0]+"00-15S ";
                annotationField[1]=lead_rhythm[0]+"15-30S ";
                annotationField[2]=lead_rhythm[0]+"30-45S ";
                annotationField[3]=lead_rhythm[0]+"45-60S ";
                annotationField[4]=lead_rhythm[1]+"00-15S ";
                annotationField[5]=lead_rhythm[1]+"15-30S ";
                annotationField[6]=lead_rhythm[1]+"30-45S ";
                annotationField[7]=lead_rhythm[1]+"45-60S ";
                annotationField[8]=lead_rhythm[2]+"00-15S ";
                annotationField[9]=lead_rhythm[2]+"15-30S ";
                annotationField[10]=lead_rhythm[2]+"30-45S ";
                annotationField[11]=lead_rhythm[2]+"45-60S ";
            }
            else if(TimeRhythm==90)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-22.5S ";
                annotationField[1]=lead_rhythm[0]+"22.5-45S ";
                annotationField[2]=lead_rhythm[0]+"45-67.5S ";
                annotationField[3]=lead_rhythm[0]+"67.5-90S ";
                annotationField[4]=lead_rhythm[1]+"00-22.5S ";
                annotationField[5]=lead_rhythm[1]+"22.5-45S ";
                annotationField[6]=lead_rhythm[1]+"45-67.5S ";
                annotationField[7]=lead_rhythm[1]+"67.5-90S ";
                annotationField[8]=lead_rhythm[2]+"00-22.5S ";
                annotationField[9]=lead_rhythm[2]+"22.5-45S ";
                annotationField[10]=lead_rhythm[2]+"45-67.5S ";
                annotationField[11]=lead_rhythm[2]+"67.5-90S ";
            }
            else if(TimeRhythm==120)
            {
                lengh_annot="14";
                annotationField[0]=lead_rhythm[0]+"00-30S  ";
                annotationField[1]=lead_rhythm[0]+"30-60S  ";
                annotationField[2]=lead_rhythm[0]+"60-90S  ";
                annotationField[3]=lead_rhythm[0]+"90-120S ";
                annotationField[4]=lead_rhythm[1]+"00-30S  ";
                annotationField[5]=lead_rhythm[1]+"30-60S  ";
                annotationField[6]=lead_rhythm[1]+"60-90S  ";
                annotationField[7]=lead_rhythm[1]+"90-120S ";
                annotationField[8]=lead_rhythm[2]+"00-30S  ";
                annotationField[9]=lead_rhythm[2]+"30-60S  ";
                annotationField[10]=lead_rhythm[2]+"60-90S  ";
                annotationField[11]=lead_rhythm[2]+"90-120S ";
            }
            else if(TimeRhythm==150)
            {
                lengh_annot="17";
                annotationField[0]=lead_rhythm[0]+"00-37.5S   ";
                annotationField[1]=lead_rhythm[0]+"37.5-75s   ";
                annotationField[2]=lead_rhythm[0]+"75-112.5S  ";
                annotationField[3]=lead_rhythm[0]+"112.5-150S ";
                annotationField[4]=lead_rhythm[1]+"00-37.5S   ";
                annotationField[5]=lead_rhythm[1]+"37.5-75s   ";
                annotationField[6]=lead_rhythm[1]+"75-112.5S  ";
                annotationField[7]=lead_rhythm[1]+"112.5-150S ";
                annotationField[8]=lead_rhythm[2]+"00-37.5S   ";
                annotationField[9]=lead_rhythm[2]+"37.5-75s   ";
                annotationField[10]=lead_rhythm[2]+"75-112.5S  ";
                annotationField[11]=lead_rhythm[2]+"112.5-150S ";
            }
            else if(TimeRhythm==180)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-45S   ";
                annotationField[1]=lead_rhythm[0]+"45-90S   ";
                annotationField[2]=lead_rhythm[0]+"90-135S  ";
                annotationField[3]=lead_rhythm[0]+"135-180S ";
                annotationField[4]=lead_rhythm[1]+"00-45S   ";
                annotationField[5]=lead_rhythm[1]+"45-90S   ";
                annotationField[6]=lead_rhythm[1]+"90-135S  ";
                annotationField[7]=lead_rhythm[1]+"135-180S ";
                annotationField[8]=lead_rhythm[2]+"00-45S   ";
                annotationField[9]=lead_rhythm[2]+"45-90S   ";
                annotationField[10]=lead_rhythm[2]+"90-135S  ";
                annotationField[11]=lead_rhythm[2]+"135-180S ";
            }
        }
    }
    else if(rec_speed=="12.5")
    {
        if(choose_mode=="RHYTHM_1")
        {
            if(TimeRhythm==30)
            {
                lengh_annot="13";
                line=6;
            annotationField[0]=lead_rhythm[0]+"00-05S ";
            annotationField[1]=lead_rhythm[0]+"05-10S ";
            annotationField[2]=lead_rhythm[0]+"10-15S ";
            annotationField[3]=lead_rhythm[0]+"15-20S ";
            annotationField[4]=lead_rhythm[0]+"20-25S ";
            annotationField[5]=lead_rhythm[0]+"25-30S ";
            }
            else if(TimeRhythm==60)
            {
                lengh_annot="13";
                line=6;
                annotationField[0]=lead_rhythm[0]+"00-10S ";
                annotationField[1]=lead_rhythm[0]+"10-20S ";
                annotationField[2]=lead_rhythm[0]+"20-30S ";
                annotationField[3]=lead_rhythm[0]+"30-40S ";
                annotationField[4]=lead_rhythm[0]+"40-50S ";
                annotationField[5]=lead_rhythm[0]+"50-60S ";
            }
            else if(TimeRhythm==90)
            {
                lengh_annot="13";
                line=6;
                annotationField[0]=lead_rhythm[0]+"00-15S ";
                annotationField[1]=lead_rhythm[0]+"15-30S ";
                annotationField[2]=lead_rhythm[0]+"30-45S ";
                annotationField[3]=lead_rhythm[0]+"45-60S ";
                annotationField[4]=lead_rhythm[0]+"60-75S ";
                annotationField[5]=lead_rhythm[0]+"75-90S ";
            }
            else if(TimeRhythm==120)
            {
                lengh_annot="15";
                line=8;
                annotationField[0]=lead_rhythm[0]+"00-15S   ";
                annotationField[1]=lead_rhythm[0]+"15-30S   ";
                annotationField[2]=lead_rhythm[0]+"30-45S   ";
                annotationField[3]=lead_rhythm[0]+"45-60S   ";
                annotationField[4]=lead_rhythm[0]+"60-75S   ";
                annotationField[5]=lead_rhythm[0]+"75-90S   ";
                annotationField[6]=lead_rhythm[0]+"90-105S  ";
                annotationField[7]=lead_rhythm[0]+"105-120S ";
            }
            else if(TimeRhythm==150)
            {
                lengh_annot="20";
                line=8;
                annotationField[0]=lead_rhythm[0]+"00-18.75S     ";
                annotationField[1]=lead_rhythm[0]+"18.75-37.5S   ";
                annotationField[2]=lead_rhythm[0]+"37.5-56.25S   ";
                annotationField[3]=lead_rhythm[0]+"56.25-75S     ";
                annotationField[4]=lead_rhythm[0]+"75-93.75S     ";
                annotationField[5]=lead_rhythm[0]+"93.75-112.5S  ";
                annotationField[6]=lead_rhythm[0]+"112.5-131.25S ";
                annotationField[7]=lead_rhythm[0]+"131.25-150S   ";
            }
            else if(TimeRhythm==180)
            {
                lengh_annot="17";
                line=8;
                annotationField[0]=lead_rhythm[0]+"00-22.5S   ";
                annotationField[1]=lead_rhythm[0]+"22.5-45S   ";
                annotationField[2]=lead_rhythm[0]+"45-67.5S   ";
                annotationField[3]=lead_rhythm[0]+"67.5-90S   ";
                annotationField[4]=lead_rhythm[0]+"90-112.5S  ";
                annotationField[5]=lead_rhythm[0]+"112.5-135  ";
                annotationField[6]=lead_rhythm[0]+"135-157.5S ";
                annotationField[7]=lead_rhythm[0]+"157.5-180S ";
            }

        }
        else if(choose_mode=="RHYTHM_2")
        {
            if(TimeRhythm==30)
            {
                lengh_annot="15";
                line=8;
            annotationField[0]=lead_rhythm[0]+"00-7.5S  ";
            annotationField[1]=lead_rhythm[0]+"7.5-15S  ";
            annotationField[2]=lead_rhythm[0]+"15-22.5S ";
            annotationField[3]=lead_rhythm[0]+"22.5-30S ";
            annotationField[4]=lead_rhythm[1]+"00-7.5S  ";
            annotationField[5]=lead_rhythm[1]+"7.5-15S  ";
            annotationField[6]=lead_rhythm[1]+"15-22.5S ";
            annotationField[7]=lead_rhythm[1]+"22.5-30S ";


            }
            else if(TimeRhythm==60)
            {
                lengh_annot="13";
                line=8;
                annotationField[0]=lead_rhythm[0]+"00-15S ";
                annotationField[1]=lead_rhythm[0]+"15-30S ";
                annotationField[2]=lead_rhythm[0]+"30-45S ";
                annotationField[3]=lead_rhythm[0]+"45-60S ";
                annotationField[4]=lead_rhythm[1]+"00-15S ";
                annotationField[5]=lead_rhythm[1]+"15-30S ";
                annotationField[6]=lead_rhythm[1]+"30-45S ";
                annotationField[7]=lead_rhythm[1]+"45-60S ";

            }
            else if(TimeRhythm==90)
            {
                lengh_annot="15";
                line=8;
                annotationField[0]=lead_rhythm[0]+"00-22.5S ";
                annotationField[1]=lead_rhythm[0]+"22.5-45S ";
                annotationField[2]=lead_rhythm[0]+"45-67.5S ";
                annotationField[3]=lead_rhythm[0]+"67.5-90S ";
                annotationField[4]=lead_rhythm[1]+"00-22.5S ";
                annotationField[5]=lead_rhythm[1]+"22.5-45S ";
                annotationField[6]=lead_rhythm[1]+"45-67.5S ";
                annotationField[7]=lead_rhythm[1]+"67.5-90S ";

            }
            else if(TimeRhythm==120)
            {
                lengh_annot="15";
                line=12;
                annotationField[0]=lead_rhythm[0]+"00-20S   ";
                annotationField[1]=lead_rhythm[0]+"20-40S   ";
                annotationField[2]=lead_rhythm[0]+"40-60S   ";
                annotationField[3]=lead_rhythm[0]+"60-80S   ";
                annotationField[4]=lead_rhythm[0]+"80-100S  ";
                annotationField[5]=lead_rhythm[0]+"100-120S ";
                annotationField[6]=lead_rhythm[1]+"00-20S   ";
                annotationField[7]=lead_rhythm[1]+"20-40S   ";
                annotationField[8]=lead_rhythm[1]+"40-60S   ";
                annotationField[9]=lead_rhythm[1]+"60-80S   ";
                annotationField[10]=lead_rhythm[1]+"80-100S  ";
                annotationField[11]=lead_rhythm[1]+"100-120S ";

            }
            else if(TimeRhythm==150)
            {
                lengh_annot="15";
                line=12;
                annotationField[0]=lead_rhythm[0]+"00-25S   ";
                annotationField[1]=lead_rhythm[0]+"25-50S   ";
                annotationField[2]=lead_rhythm[0]+"50-75S   ";
                annotationField[3]=lead_rhythm[0]+"75-100S  ";
                annotationField[4]=lead_rhythm[0]+"100-125S ";
                annotationField[5]=lead_rhythm[0]+"125-150S ";
                annotationField[6]=lead_rhythm[1]+"00-25S   ";
                annotationField[7]=lead_rhythm[1]+"25-50S   ";
                annotationField[8]=lead_rhythm[1]+"50-75S   ";
                annotationField[9]=lead_rhythm[1]+"75-100S  ";
                annotationField[10]=lead_rhythm[1]+"100-125S ";
                annotationField[11]=lead_rhythm[1]+"125-150S ";

            }
            else if(TimeRhythm==180)
            {
                lengh_annot="15";
                line=12;
                annotationField[0]=lead_rhythm[0]+"00-30S   ";
                annotationField[1]=lead_rhythm[0]+"30-60S   ";
                annotationField[2]=lead_rhythm[0]+"60-90S   ";
                annotationField[3]=lead_rhythm[0]+"90-120S  ";
                annotationField[4]=lead_rhythm[0]+"120-150S ";
                annotationField[5]=lead_rhythm[0]+"150-180S ";
                annotationField[6]=lead_rhythm[1]+"00-30S   ";
                annotationField[7]=lead_rhythm[1]+"30-60S   ";
                annotationField[8]=lead_rhythm[1]+"60-90S   ";
                annotationField[9]=lead_rhythm[1]+"90-120S  ";
                annotationField[10]=lead_rhythm[1]+"120-150S ";
                annotationField[11]=lead_rhythm[1]+"150-180S ";


            }
        }
        else if(choose_mode=="RHYTHM_3")
        {
            line=12;
            if(TimeRhythm==30)
            {
                lengh_annot="15";
            annotationField[0]=lead_rhythm[0]+"00-7.5S  ";
            annotationField[1]=lead_rhythm[0]+"7.5-15S  ";
            annotationField[2]=lead_rhythm[0]+"15-22.5S ";
            annotationField[3]=lead_rhythm[0]+"22.5-30S ";
            annotationField[4]=lead_rhythm[1]+"00-7.5S  ";
            annotationField[5]=lead_rhythm[1]+"7.5-15S  ";
            annotationField[6]=lead_rhythm[1]+"15-22.5S ";
            annotationField[7]=lead_rhythm[1]+"22.5-30S ";
            annotationField[8]=lead_rhythm[2]+"00-7.5S  ";
            annotationField[9]=lead_rhythm[2]+"7.5-15S  ";
            annotationField[10]=lead_rhythm[2]+"15-22.5S ";
            annotationField[11]=lead_rhythm[2]+"22.5-30S ";

            }
            else if(TimeRhythm==60)
            {
                lengh_annot="13";
                annotationField[0]=lead_rhythm[0]+"00-15S ";
                annotationField[1]=lead_rhythm[0]+"15-30S ";
                annotationField[2]=lead_rhythm[0]+"30-45S ";
                annotationField[3]=lead_rhythm[0]+"45-60S ";
                annotationField[4]=lead_rhythm[1]+"00-15S ";
                annotationField[5]=lead_rhythm[1]+"15-30S ";
                annotationField[6]=lead_rhythm[1]+"30-45S ";
                annotationField[7]=lead_rhythm[1]+"45-60S ";
                annotationField[8]=lead_rhythm[2]+"00-15S ";
                annotationField[9]=lead_rhythm[2]+"15-30S ";
                annotationField[10]=lead_rhythm[2]+"30-45S ";
                annotationField[11]=lead_rhythm[2]+"45-60S ";


            }
            else if(TimeRhythm==90)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-22.5S ";
                annotationField[1]=lead_rhythm[0]+"22.5-45S ";
                annotationField[2]=lead_rhythm[0]+"45-67.5S ";
                annotationField[3]=lead_rhythm[0]+"67.5-90S ";
                annotationField[4]=lead_rhythm[1]+"00-22.5S ";
                annotationField[5]=lead_rhythm[1]+"22.5-45S ";
                annotationField[6]=lead_rhythm[1]+"45-67.5S ";
                annotationField[7]=lead_rhythm[1]+"67.5-90S ";
                annotationField[8]=lead_rhythm[2]+"00-22.5S ";
                annotationField[9]=lead_rhythm[2]+"22.5-45S ";
                annotationField[10]=lead_rhythm[2]+"45-67.5S ";
                annotationField[11]=lead_rhythm[2]+"67.5-90S ";


            }
            else if(TimeRhythm==120)
            {
                lengh_annot="14";
                annotationField[0]=lead_rhythm[0]+"00-30S  ";
                annotationField[1]=lead_rhythm[0]+"30-60S  ";
                annotationField[2]=lead_rhythm[0]+"60-90S  ";
                annotationField[3]=lead_rhythm[0]+"90-120S ";
                annotationField[4]=lead_rhythm[1]+"00-30S  ";
                annotationField[5]=lead_rhythm[1]+"30-60S  ";
                annotationField[6]=lead_rhythm[1]+"60-90S  ";
                annotationField[7]=lead_rhythm[1]+"90-120S ";
                annotationField[8]=lead_rhythm[2]+"00-30S  ";
                annotationField[9]=lead_rhythm[2]+"30-60S  ";
                annotationField[10]=lead_rhythm[2]+"60-90S  ";
                annotationField[11]=lead_rhythm[2]+"90-120S ";


            }
            else if(TimeRhythm==150)
            {
                lengh_annot="17";
                annotationField[0]=lead_rhythm[0]+"00-37.5S   ";
                annotationField[1]=lead_rhythm[0]+"37.5-75S   ";
                annotationField[2]=lead_rhythm[0]+"75-112.5S  ";
                annotationField[3]=lead_rhythm[0]+"112.5-150S ";
                annotationField[4]=lead_rhythm[1]+"00-37.5S   ";
                annotationField[5]=lead_rhythm[1]+"37.5-75S   ";
                annotationField[6]=lead_rhythm[1]+"75-112.5S  ";
                annotationField[7]=lead_rhythm[1]+"112.5-150S ";
                annotationField[8]=lead_rhythm[2]+"00-37.5S   ";
                annotationField[9]=lead_rhythm[2]+"37.5-75S   ";
                annotationField[10]=lead_rhythm[2]+"75-112.5S  ";
                annotationField[11]=lead_rhythm[2]+"112.5-150S ";


            }
            else if(TimeRhythm==180)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-45S   ";
                annotationField[1]=lead_rhythm[0]+"45-90S   ";
                annotationField[2]=lead_rhythm[0]+"90-135S  ";
                annotationField[3]=lead_rhythm[0]+"135-180S ";
                annotationField[4]=lead_rhythm[1]+"00-45S   ";
                annotationField[5]=lead_rhythm[1]+"45-90S   ";
                annotationField[6]=lead_rhythm[1]+"90-135S  ";
                annotationField[7]=lead_rhythm[1]+"135-180S ";
                annotationField[8]=lead_rhythm[2]+"00-45S   ";
                annotationField[9]=lead_rhythm[2]+"45-90S   ";
                annotationField[10]=lead_rhythm[2]+"90-135S  ";
                annotationField[11]=lead_rhythm[2]+"135-180S ";


            }
        }
    }
    else if(rec_speed=="25.0")
    {
        if(choose_mode=="RHYTHM_1")
        {
            if(TimeRhythm==30)
            {
                lengh_annot="18";
                line=8;
            annotationField[0]=lead_rhythm[0]+"00-3.75S    ";
            annotationField[1]=lead_rhythm[0]+"3.75-7.5    ";
            annotationField[2]=lead_rhythm[0]+"7.5-11.25S  ";
            annotationField[3]=lead_rhythm[0]+"11.25-15S   ";
            annotationField[4]=lead_rhythm[0]+"15-18.75S   ";
            annotationField[5]=lead_rhythm[0]+"18.75-22.5S ";
            annotationField[6]=lead_rhythm[0]+"22.5-26.25S ";
            annotationField[7]=lead_rhythm[0]+"226.25-30S  ";

            }
            else if(TimeRhythm==60)
            {
                lengh_annot="15";
                line=8;
                annotationField[0]=lead_rhythm[0]+"00-7.5S  ";
                annotationField[1]=lead_rhythm[0]+"7.5-15S  ";
                annotationField[2]=lead_rhythm[0]+"15-22.5S ";
                annotationField[3]=lead_rhythm[0]+"22.5-30S ";
                annotationField[4]=lead_rhythm[0]+"30-37.5S ";
                annotationField[5]=lead_rhythm[0]+"37.5-45S ";
                annotationField[6]=lead_rhythm[0]+"45-52.5S ";
                annotationField[7]=lead_rhythm[0]+"52.5-60S ";
            }
            else if(TimeRhythm==90)
            {
                lengh_annot="15";
                line=12;
                annotationField[0]=lead_rhythm[0]+"00-7.5S  ";
                annotationField[1]=lead_rhythm[0]+"7.5-15S  ";
                annotationField[2]=lead_rhythm[0]+"15-22.5S ";
                annotationField[3]=lead_rhythm[0]+"22.5-30S ";
                annotationField[4]=lead_rhythm[0]+"30-37.5S ";
                annotationField[5]=lead_rhythm[0]+"37.5-45S ";
                annotationField[6]=lead_rhythm[0]+"45-52.5S ";
                annotationField[7]=lead_rhythm[0]+"52.5-60S ";
                annotationField[8]=lead_rhythm[0]+"60-67.5S ";
                annotationField[9]=lead_rhythm[0]+"67.5-75S ";
                annotationField[10]=lead_rhythm[0]+"75-82.5S ";
                annotationField[11]=lead_rhythm[0]+"82.5-90S ";
            }
            else if(TimeRhythm==120)
            {
                lengh_annot="15";
                line=12;
                annotationField[0]=lead_rhythm[0]+"00-10S   ";
                annotationField[1]=lead_rhythm[0]+"10-20S   ";
                annotationField[2]=lead_rhythm[0]+"20-30S   ";
                annotationField[3]=lead_rhythm[0]+"30-40S   ";
                annotationField[4]=lead_rhythm[0]+"40-50S   ";
                annotationField[5]=lead_rhythm[0]+"50-60S   ";
                annotationField[6]=lead_rhythm[0]+"60-70S   ";
                annotationField[7]=lead_rhythm[0]+"70-80S   ";
                annotationField[8]=lead_rhythm[0]+"80-90S   ";
                annotationField[9]=lead_rhythm[0]+"90-100S  ";
                annotationField[10]=lead_rhythm[0]+"100-110S ";
                annotationField[11]=lead_rhythm[0]+"110-120S ";
            }
            else if(TimeRhythm==150)
            {
                lengh_annot="17";
                line=12;
                annotationField[0]=lead_rhythm[0]+"00-12.5S   ";
                annotationField[1]=lead_rhythm[0]+"12.5-25S   ";
                annotationField[2]=lead_rhythm[0]+"25-37.5S   ";
                annotationField[3]=lead_rhythm[0]+"37.5-50S   ";
                annotationField[4]=lead_rhythm[0]+"50-62.5S   ";
                annotationField[5]=lead_rhythm[0]+"62.5-75S   ";
                annotationField[6]=lead_rhythm[0]+"75-87.5S   ";
                annotationField[7]=lead_rhythm[0]+"87.5-100S  ";
                annotationField[8]=lead_rhythm[0]+"100-112.5S ";
                annotationField[9]=lead_rhythm[0]+"112.5-125S ";
                annotationField[10]=lead_rhythm[0]+"125-137.5S ";
                annotationField[11]=lead_rhythm[0]+"137.5-150S ";

            }
            else if(TimeRhythm==180)
            {
                lengh_annot="15";
                line=12;
                annotationField[0]=lead_rhythm[0]+"00-15S   ";
                annotationField[1]=lead_rhythm[0]+"15-30S   ";
                annotationField[2]=lead_rhythm[0]+"30-45S   ";
                annotationField[3]=lead_rhythm[0]+"45-60S   ";
                annotationField[4]=lead_rhythm[0]+"60-75S   ";
                annotationField[5]=lead_rhythm[0]+"75-90S   ";
                annotationField[6]=lead_rhythm[0]+"90-105S  ";
                annotationField[7]=lead_rhythm[0]+"105-120S ";
                annotationField[8]=lead_rhythm[0]+"120-135S ";
                annotationField[9]=lead_rhythm[0]+"135-150S ";
                annotationField[10]=lead_rhythm[0]+"150-165S ";
                annotationField[11]=lead_rhythm[0]+"165-180S ";
            }
        }
        else if(choose_mode=="RHYTHM_2")
        {
     line=12;
            if(TimeRhythm==30)
            {
                lengh_annot="13";
                annotationField[0]=lead_rhythm[0]+"00-05S ";
                annotationField[1]=lead_rhythm[0]+"05-10S ";
                annotationField[2]=lead_rhythm[0]+"10-15S ";
                annotationField[3]=lead_rhythm[0]+"15-20S ";
                annotationField[4]=lead_rhythm[0]+"20-25S ";
                annotationField[5]=lead_rhythm[0]+"25-30S ";
                annotationField[6]=lead_rhythm[1]+"00-05S ";
                annotationField[7]=lead_rhythm[1]+"05-10S ";
                annotationField[8]=lead_rhythm[1]+"10-15S ";
                annotationField[9]=lead_rhythm[1]+"15-20S ";
                annotationField[10]=lead_rhythm[1]+"20-25S ";
                annotationField[11]=lead_rhythm[1]+"25-30S ";


            }
            else if(TimeRhythm==60)
            {
                lengh_annot="13";
                annotationField[0]=lead_rhythm[0]+"00-10S ";
                annotationField[1]=lead_rhythm[0]+"10-20S ";
                annotationField[2]=lead_rhythm[0]+"20-30S ";
                annotationField[3]=lead_rhythm[0]+"30-40S ";
                annotationField[4]=lead_rhythm[0]+"40-50S ";
                annotationField[5]=lead_rhythm[0]+"50-60S ";
                annotationField[6]=lead_rhythm[1]+"00-10S ";
                annotationField[7]=lead_rhythm[1]+"10-20S ";
                annotationField[8]=lead_rhythm[1]+"20-30S ";
                annotationField[9]=lead_rhythm[1]+"30-40S ";
                annotationField[10]=lead_rhythm[1]+"40-50S ";
                annotationField[11]=lead_rhythm[1]+"50-60S ";

            }
            else if(TimeRhythm==90)
            {
                lengh_annot="13";
                annotationField[0]=lead_rhythm[0]+"00-15S ";
                annotationField[1]=lead_rhythm[0]+"15-30S ";
                annotationField[2]=lead_rhythm[0]+"30-45S ";
                annotationField[3]=lead_rhythm[0]+"45-60S ";
                annotationField[4]=lead_rhythm[0]+"60-75S ";
                annotationField[5]=lead_rhythm[0]+"75-90S ";
                annotationField[6]=lead_rhythm[1]+"00-15S ";
                annotationField[7]=lead_rhythm[1]+"15-30S ";
                annotationField[8]=lead_rhythm[1]+"30-45S ";
                annotationField[9]=lead_rhythm[1]+"45-60S ";
                annotationField[10]=lead_rhythm[1]+"60-75S ";
                annotationField[11]=lead_rhythm[1]+"75-90S ";
            }


            else if(TimeRhythm==120)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-20S   ";
                annotationField[1]=lead_rhythm[0]+"20-40S   ";
                annotationField[2]=lead_rhythm[0]+"40-60S   ";
                annotationField[3]=lead_rhythm[0]+"60-80S   ";
                annotationField[4]=lead_rhythm[0]+"80-100S  ";
                annotationField[5]=lead_rhythm[0]+"100-120S ";
                annotationField[6]=lead_rhythm[1]+"00-20S   ";
                annotationField[7]=lead_rhythm[1]+"20-40S   ";
                annotationField[8]=lead_rhythm[1]+"40-60S   ";
                annotationField[9]=lead_rhythm[1]+"60-80S   ";
                annotationField[10]=lead_rhythm[1]+"80-100S  ";
                annotationField[11]=lead_rhythm[1]+"100-120S ";
            }
            else if(TimeRhythm==150)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-25S   ";
                annotationField[1]=lead_rhythm[0]+"25-50S   ";
                annotationField[2]=lead_rhythm[0]+"50-75S   ";
                annotationField[3]=lead_rhythm[0]+"75-100S  ";
                annotationField[4]=lead_rhythm[0]+"100-125S ";
                annotationField[5]=lead_rhythm[0]+"125-150S ";
                annotationField[6]=lead_rhythm[1]+"00-25S   ";
                annotationField[7]=lead_rhythm[1]+"25-50S   ";
                annotationField[8]=lead_rhythm[1]+"50-75S   ";
                annotationField[9]=lead_rhythm[1]+"75-100S  ";
                annotationField[10]=lead_rhythm[1]+"100-125S ";
                annotationField[11]=lead_rhythm[1]+"125-150S ";

            }
            else if(TimeRhythm==180)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-30S   ";
                annotationField[1]=lead_rhythm[0]+"30-60S   ";
                annotationField[2]=lead_rhythm[0]+"60-90S   ";
                annotationField[3]=lead_rhythm[0]+"90-120S  ";
                annotationField[4]=lead_rhythm[0]+"120-150S ";
                annotationField[5]=lead_rhythm[0]+"150-180S ";
                annotationField[6]=lead_rhythm[1]+"00-30S   ";
                annotationField[7]=lead_rhythm[1]+"30-60S   ";
                annotationField[8]=lead_rhythm[1]+"60-90S   ";
                annotationField[9]=lead_rhythm[1]+"90-120S  ";
                annotationField[10]=lead_rhythm[1]+"120-150S ";
                annotationField[11]=lead_rhythm[1]+"150-180S ";
            }

        }
        else if(choose_mode=="RHYTHM_3")
        {

            line=12;
            if(TimeRhythm==30)
            {
                lengh_annot="15";
            annotationField[0]=lead_rhythm[0]+"00-7.5S  ";
            annotationField[1]=lead_rhythm[0]+"7.5-15S  ";
            annotationField[2]=lead_rhythm[0]+"15-22.5S ";
            annotationField[3]=lead_rhythm[0]+"22.5-30S ";
            annotationField[4]=lead_rhythm[1]+"00-7.5S  ";
            annotationField[5]=lead_rhythm[1]+"7.5-15S  ";
            annotationField[6]=lead_rhythm[1]+"15-22.5S ";
            annotationField[7]=lead_rhythm[1]+"22.5-30S ";
            annotationField[8]=lead_rhythm[2]+"00-7.5S  ";
            annotationField[9]=lead_rhythm[2]+"7.5-15S  ";
            annotationField[10]=lead_rhythm[2]+"15-22.5S ";
            annotationField[11]=lead_rhythm[2]+"22.5-30S ";

            }
            else if(TimeRhythm==60)
            {
                lengh_annot="13";
                annotationField[0]=lead_rhythm[0]+"00-15S ";
                annotationField[1]=lead_rhythm[0]+"15-30S ";
                annotationField[2]=lead_rhythm[0]+"30-45S ";
                annotationField[3]=lead_rhythm[0]+"45-60S ";
                annotationField[4]=lead_rhythm[1]+"00-15S ";
                annotationField[5]=lead_rhythm[1]+"15-30S ";
                annotationField[6]=lead_rhythm[1]+"30-45S ";
                annotationField[7]=lead_rhythm[1]+"45-60S ";
                annotationField[8]=lead_rhythm[2]+"00-15S ";
                annotationField[9]=lead_rhythm[2]+"15-30S ";
                annotationField[10]=lead_rhythm[2]+"30-45S ";
                annotationField[11]=lead_rhythm[2]+"45-60S ";


            }
            else if(TimeRhythm==90)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-22.5S ";
                annotationField[1]=lead_rhythm[0]+"22.5-45S ";
                annotationField[2]=lead_rhythm[0]+"45-67.5S ";
                annotationField[3]=lead_rhythm[0]+"67.5-90S ";
                annotationField[4]=lead_rhythm[1]+"00-22.5S ";
                annotationField[5]=lead_rhythm[1]+"22.5-45S ";
                annotationField[6]=lead_rhythm[1]+"45-67.5S ";
                annotationField[7]=lead_rhythm[1]+"67.5-90S ";
                annotationField[8]=lead_rhythm[2]+"00-22.5S ";
                annotationField[9]=lead_rhythm[2]+"22.5-45S ";
                annotationField[10]=lead_rhythm[2]+"45-67.5S ";
                annotationField[11]=lead_rhythm[2]+"67.5-90S ";


            }
            else if(TimeRhythm==120)
            {
                lengh_annot="14";
                annotationField[0]=lead_rhythm[0]+"00-30S  ";
                annotationField[1]=lead_rhythm[0]+"30-60S  ";
                annotationField[2]=lead_rhythm[0]+"60-90S  ";
                annotationField[3]=lead_rhythm[0]+"90-120S ";
                annotationField[4]=lead_rhythm[1]+"00-30S  ";
                annotationField[5]=lead_rhythm[1]+"30-60S  ";
                annotationField[6]=lead_rhythm[1]+"60-90S  ";
                annotationField[7]=lead_rhythm[1]+"90-120S ";
                annotationField[8]=lead_rhythm[2]+"00-30S  ";
                annotationField[9]=lead_rhythm[2]+"30-60S  ";
                annotationField[10]=lead_rhythm[2]+"60-90S  ";
                annotationField[11]=lead_rhythm[2]+"90-120S ";


            }
            else if(TimeRhythm==150)
            {
                lengh_annot="17";
                annotationField[0]=lead_rhythm[0]+"00-37.5S   ";
                annotationField[1]=lead_rhythm[0]+"37.5-75S   ";
                annotationField[2]=lead_rhythm[0]+"75-112.5S  ";
                annotationField[3]=lead_rhythm[0]+"112.5-150S ";
                annotationField[4]=lead_rhythm[1]+"00-37.5S   ";
                annotationField[5]=lead_rhythm[1]+"37.5-75S   ";
                annotationField[6]=lead_rhythm[1]+"75-112.5S  ";
                annotationField[7]=lead_rhythm[1]+"112.5-150S ";
                annotationField[8]=lead_rhythm[2]+"00-37.5S   ";
                annotationField[9]=lead_rhythm[2]+"37.5-75S   ";
                annotationField[10]=lead_rhythm[2]+"75-112.5S  ";
                annotationField[11]=lead_rhythm[2]+"112.5-150S ";


            }
            else if(TimeRhythm==180)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-45S   ";
                annotationField[1]=lead_rhythm[0]+"45-90S   ";
                annotationField[2]=lead_rhythm[0]+"90-135S  ";
                annotationField[3]=lead_rhythm[0]+"135-180S ";
                annotationField[4]=lead_rhythm[1]+"00-45S   ";
                annotationField[5]=lead_rhythm[1]+"45-90S   ";
                annotationField[6]=lead_rhythm[1]+"90-135S  ";
                annotationField[7]=lead_rhythm[1]+"135-180S ";
                annotationField[8]=lead_rhythm[2]+"00-45S   ";
                annotationField[9]=lead_rhythm[2]+"45-90S   ";
                annotationField[10]=lead_rhythm[2]+"90-135S  ";
                annotationField[11]=lead_rhythm[2]+"135-180S ";


            }
        }
    }
    else if(rec_speed=="50.0")
    {
        line=12;
        if(choose_mode=="RHYTHM_1")
        {
            if(TimeRhythm==30)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-2.5S  ";
                annotationField[1]=lead_rhythm[0]+"2.5-5S   ";
                annotationField[2]=lead_rhythm[0]+"5-7.5S   ";
                annotationField[3]=lead_rhythm[0]+"7.5-10S  ";
                annotationField[4]=lead_rhythm[0]+"10-12.5S ";
                annotationField[5]=lead_rhythm[0]+"12.5-15S ";
                annotationField[6]=lead_rhythm[0]+"15-17.5S ";
                annotationField[7]=lead_rhythm[0]+"17.5-20S ";
                annotationField[8]=lead_rhythm[0]+"20-22.5S ";
                annotationField[9]=lead_rhythm[0]+"22.5-25S ";
                annotationField[10]=lead_rhythm[0]+"25-27.5S ";
                annotationField[11]=lead_rhythm[0]+"27.5-30S ";

            }
            else if(TimeRhythm==60)
            {
                lengh_annot="13";
                annotationField[0]=lead_rhythm[0]+"00-5S  ";
                annotationField[1]=lead_rhythm[0]+"5-10S  ";
                annotationField[2]=lead_rhythm[0]+"10-15S ";
                annotationField[3]=lead_rhythm[0]+"15-20S ";
                annotationField[4]=lead_rhythm[0]+"20-25S ";
                annotationField[5]=lead_rhythm[0]+"25-30S ";
                annotationField[6]=lead_rhythm[0]+"30-35S ";
                annotationField[7]=lead_rhythm[0]+"35-40S ";
                annotationField[8]=lead_rhythm[0]+"40-45S ";
                annotationField[9]=lead_rhythm[0]+"45-50S ";
                annotationField[10]=lead_rhythm[0]+"50-55S ";
                annotationField[11]=lead_rhythm[0]+"55-60S ";

            }
            else if(TimeRhythm==90)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-7.5S  ";
                annotationField[1]=lead_rhythm[0]+"7.5-15S  ";
                annotationField[2]=lead_rhythm[0]+"15-22.5S ";
                annotationField[3]=lead_rhythm[0]+"22.5-30S ";
                annotationField[4]=lead_rhythm[0]+"30-37.5S ";
                annotationField[5]=lead_rhythm[0]+"37.5-45S ";
                annotationField[6]=lead_rhythm[0]+"45-52.5S ";
                annotationField[7]=lead_rhythm[0]+"52.5-60S ";
                annotationField[8]=lead_rhythm[0]+"60-67.5S ";
                annotationField[9]=lead_rhythm[0]+"67.5-75S ";
                annotationField[10]=lead_rhythm[0]+"75-82.5S ";
                annotationField[11]=lead_rhythm[0]+"82.5-90S ";
            }
            else if(TimeRhythm==120)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-10S   ";
                annotationField[1]=lead_rhythm[0]+"10-20S   ";
                annotationField[2]=lead_rhythm[0]+"20-30S   ";
                annotationField[3]=lead_rhythm[0]+"30-40S   ";
                annotationField[4]=lead_rhythm[0]+"40-50S   ";
                annotationField[5]=lead_rhythm[0]+"50-60S   ";
                annotationField[6]=lead_rhythm[0]+"60-70S   ";
                annotationField[7]=lead_rhythm[0]+"70-80S   ";
                annotationField[8]=lead_rhythm[0]+"80-90S   ";
                annotationField[9]=lead_rhythm[0]+"90-100S  ";
                annotationField[10]=lead_rhythm[0]+"100-110S ";
                annotationField[11]=lead_rhythm[0]+"110-120S ";
            }
            else if(TimeRhythm==150)
            {
                lengh_annot="17";
                annotationField[0]=lead_rhythm[0]+"00-12.5S   ";
                annotationField[1]=lead_rhythm[0]+"12.5-25S   ";
                annotationField[2]=lead_rhythm[0]+"25-37.5S   ";
                annotationField[3]=lead_rhythm[0]+"37.5-50S   ";
                annotationField[4]=lead_rhythm[0]+"50-62.5S   ";
                annotationField[5]=lead_rhythm[0]+"62.5-75S   ";
                annotationField[6]=lead_rhythm[0]+"75-87.5S   ";
                annotationField[7]=lead_rhythm[0]+"87.5-100S  ";
                annotationField[8]=lead_rhythm[0]+"100-112.5S ";
                annotationField[9]=lead_rhythm[0]+"112.5-125S ";
                annotationField[10]=lead_rhythm[0]+"125-137.5S ";
                annotationField[11]=lead_rhythm[0]+"137.5-150S ";

            }
            else if(TimeRhythm==180)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-15S   ";
                annotationField[1]=lead_rhythm[0]+"15-30S   ";
                annotationField[2]=lead_rhythm[0]+"30-45S   ";
                annotationField[3]=lead_rhythm[0]+"45-60S   ";
                annotationField[4]=lead_rhythm[0]+"60-75S   ";
                annotationField[5]=lead_rhythm[0]+"75-90S   ";
                annotationField[6]=lead_rhythm[0]+"90-105S  ";
                annotationField[7]=lead_rhythm[0]+"105-120S ";
                annotationField[8]=lead_rhythm[0]+"120-135S ";
                annotationField[9]=lead_rhythm[0]+"135-150S ";
                annotationField[10]=lead_rhythm[0]+"150-165S ";
                annotationField[11]=lead_rhythm[0]+"165-180S ";
            }
        }
        else if(choose_mode=="RHYTHM_2")
        {
            if(TimeRhythm==30)
            {
                lengh_annot="13";
                annotationField[0]=lead_rhythm[0]+"00-05S ";
                annotationField[1]=lead_rhythm[0]+"05-10S ";
                annotationField[2]=lead_rhythm[0]+"10-15S ";
                annotationField[3]=lead_rhythm[0]+"15-20S ";
                annotationField[4]=lead_rhythm[0]+"20-25S ";
                annotationField[5]=lead_rhythm[0]+"25-30S ";
                annotationField[6]=lead_rhythm[1]+"00-05S ";
                annotationField[7]=lead_rhythm[1]+"05-10S ";
                annotationField[8]=lead_rhythm[1]+"10-15S ";
                annotationField[9]=lead_rhythm[1]+"15-20S ";
                annotationField[10]=lead_rhythm[1]+"20-25S ";
                annotationField[11]=lead_rhythm[1]+"25-30S ";


            }
            else if(TimeRhythm==60)
            {
                lengh_annot="13";
                annotationField[0]=lead_rhythm[0]+"00-10S ";
                annotationField[1]=lead_rhythm[0]+"10-20S ";
                annotationField[2]=lead_rhythm[0]+"20-30S ";
                annotationField[3]=lead_rhythm[0]+"30-40S ";
                annotationField[4]=lead_rhythm[0]+"40-50S ";
                annotationField[5]=lead_rhythm[0]+"50-60S ";
                annotationField[6]=lead_rhythm[1]+"00-10S ";
                annotationField[7]=lead_rhythm[1]+"10-20S ";
                annotationField[8]=lead_rhythm[1]+"20-30S ";
                annotationField[9]=lead_rhythm[1]+"30-40S ";
                annotationField[10]=lead_rhythm[1]+"40-50S ";
                annotationField[11]=lead_rhythm[1]+"50-60S ";

            }
            else if(TimeRhythm==90)
            {
                lengh_annot="13";
                annotationField[0]=lead_rhythm[0]+"00-15S ";
                annotationField[1]=lead_rhythm[0]+"15-30S ";
                annotationField[2]=lead_rhythm[0]+"30-45S ";
                annotationField[3]=lead_rhythm[0]+"45-60S ";
                annotationField[4]=lead_rhythm[0]+"60-75S ";
                annotationField[5]=lead_rhythm[0]+"75-90S ";
                annotationField[6]=lead_rhythm[1]+"00-15S ";
                annotationField[7]=lead_rhythm[1]+"15-30S ";
                annotationField[8]=lead_rhythm[1]+"30-45S ";
                annotationField[9]=lead_rhythm[1]+"45-60S ";
                annotationField[10]=lead_rhythm[1]+"60-75S ";
                annotationField[11]=lead_rhythm[1]+"75-90S ";
            }


            else if(TimeRhythm==120)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-20S   ";
                annotationField[1]=lead_rhythm[0]+"20-40S   ";
                annotationField[2]=lead_rhythm[0]+"40-60S   ";
                annotationField[3]=lead_rhythm[0]+"60-80S   ";
                annotationField[4]=lead_rhythm[0]+"80-100S  ";
                annotationField[5]=lead_rhythm[0]+"100-120S ";
                annotationField[6]=lead_rhythm[1]+"00-20S   ";
                annotationField[7]=lead_rhythm[1]+"20-40S   ";
                annotationField[8]=lead_rhythm[1]+"40-60S   ";
                annotationField[9]=lead_rhythm[1]+"60-80S   ";
                annotationField[10]=lead_rhythm[1]+"80-100S  ";
                annotationField[11]=lead_rhythm[1]+"100-120S ";
            }
            else if(TimeRhythm==150)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-25S   ";
                annotationField[1]=lead_rhythm[0]+"25-50S   ";
                annotationField[2]=lead_rhythm[0]+"50-75S   ";
                annotationField[3]=lead_rhythm[0]+"75-100S  ";
                annotationField[4]=lead_rhythm[0]+"100-125S ";
                annotationField[5]=lead_rhythm[0]+"125-150S ";
                annotationField[6]=lead_rhythm[1]+"00-25S   ";
                annotationField[7]=lead_rhythm[1]+"25-50S   ";
                annotationField[8]=lead_rhythm[1]+"50-75S   ";
                annotationField[9]=lead_rhythm[1]+"75-100S  ";
                annotationField[10]=lead_rhythm[1]+"100-125S ";
                annotationField[11]=lead_rhythm[1]+"125-150S ";

            }
            else if(TimeRhythm==180)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-30S   ";
                annotationField[1]=lead_rhythm[0]+"30-60S   ";
                annotationField[2]=lead_rhythm[0]+"60-90S   ";
                annotationField[3]=lead_rhythm[0]+"90-120S  ";
                annotationField[4]=lead_rhythm[0]+"120-150S ";
                annotationField[5]=lead_rhythm[0]+"150-180S ";
                annotationField[6]=lead_rhythm[1]+"00-30S   ";
                annotationField[7]=lead_rhythm[1]+"30-60S   ";
                annotationField[8]=lead_rhythm[1]+"60-90S   ";
                annotationField[9]=lead_rhythm[1]+"90-120S  ";
                annotationField[10]=lead_rhythm[1]+"120-150S ";
                annotationField[11]=lead_rhythm[1]+"150-180S ";
            }
        }
        else if(choose_mode=="RHYTHM_3")
        {
            if(TimeRhythm==30)
            {
                lengh_annot="15";
            annotationField[0]=lead_rhythm[0]+"00-7.5S  ";
            annotationField[1]=lead_rhythm[0]+"7.5-15S  ";
            annotationField[2]=lead_rhythm[0]+"15-22.5S ";
            annotationField[3]=lead_rhythm[0]+"22.5-30S ";
            annotationField[4]=lead_rhythm[1]+"00-7.5S  ";
            annotationField[5]=lead_rhythm[1]+"7.5-15S  ";
            annotationField[6]=lead_rhythm[1]+"15-22.5S ";
            annotationField[7]=lead_rhythm[1]+"22.5-30S ";
            annotationField[8]=lead_rhythm[2]+"00-7.5S  ";
            annotationField[9]=lead_rhythm[2]+"7.5-15S  ";
            annotationField[10]=lead_rhythm[2]+"15-22.5S ";
            annotationField[11]=lead_rhythm[2]+"22.5-30S ";

            }
            else if(TimeRhythm==60)
            {
                lengh_annot="13";
                annotationField[0]=lead_rhythm[0]+"00-15S ";
                annotationField[1]=lead_rhythm[0]+"15-30S ";
                annotationField[2]=lead_rhythm[0]+"30-45S ";
                annotationField[3]=lead_rhythm[0]+"45-60S ";
                annotationField[4]=lead_rhythm[1]+"00-15S ";
                annotationField[5]=lead_rhythm[1]+"15-30S ";
                annotationField[6]=lead_rhythm[1]+"30-45S ";
                annotationField[7]=lead_rhythm[1]+"45-60S ";
                annotationField[8]=lead_rhythm[2]+"00-15S ";
                annotationField[9]=lead_rhythm[2]+"15-30S ";
                annotationField[10]=lead_rhythm[2]+"30-45S ";
                annotationField[11]=lead_rhythm[2]+"45-60S ";


            }
            else if(TimeRhythm==90)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-22.5S ";
                annotationField[1]=lead_rhythm[0]+"22.5-45S ";
                annotationField[2]=lead_rhythm[0]+"45-67.5S ";
                annotationField[3]=lead_rhythm[0]+"67.5-90S ";
                annotationField[4]=lead_rhythm[1]+"00-22.5S ";
                annotationField[5]=lead_rhythm[1]+"22.5-45S ";
                annotationField[6]=lead_rhythm[1]+"45-67.5S ";
                annotationField[7]=lead_rhythm[1]+"67.5-90S ";
                annotationField[8]=lead_rhythm[2]+"00-22.5S ";
                annotationField[9]=lead_rhythm[2]+"22.5-45S ";
                annotationField[10]=lead_rhythm[2]+"45-67.5S ";
                annotationField[11]=lead_rhythm[2]+"67.5-90S ";


            }
            else if(TimeRhythm==120)
            {
                lengh_annot="14";
                annotationField[0]=lead_rhythm[0]+"00-30S  ";
                annotationField[1]=lead_rhythm[0]+"30-60S  ";
                annotationField[2]=lead_rhythm[0]+"60-90S  ";
                annotationField[3]=lead_rhythm[0]+"90-120S ";
                annotationField[4]=lead_rhythm[1]+"00-30S  ";
                annotationField[5]=lead_rhythm[1]+"30-60S  ";
                annotationField[6]=lead_rhythm[1]+"60-90S  ";
                annotationField[7]=lead_rhythm[1]+"90-120S ";
                annotationField[8]=lead_rhythm[2]+"00-30S  ";
                annotationField[9]=lead_rhythm[2]+"30-60S  ";
                annotationField[10]=lead_rhythm[2]+"60-90S  ";
                annotationField[11]=lead_rhythm[2]+"90-120S ";


            }
            else if(TimeRhythm==150)
            {
                lengh_annot="17";
                annotationField[0]=lead_rhythm[0]+"00-37.5S   ";
                annotationField[1]=lead_rhythm[0]+"37.5-75S   ";
                annotationField[2]=lead_rhythm[0]+"75-112.5S  ";
                annotationField[3]=lead_rhythm[0]+"112.5-150S ";
                annotationField[4]=lead_rhythm[1]+"00-37.5S   ";
                annotationField[5]=lead_rhythm[1]+"37.5-75S   ";
                annotationField[6]=lead_rhythm[1]+"75-112.5S  ";
                annotationField[7]=lead_rhythm[1]+"112.5-150S ";
                annotationField[8]=lead_rhythm[2]+"00-37.5S   ";
                annotationField[9]=lead_rhythm[2]+"37.5-75S   ";
                annotationField[10]=lead_rhythm[2]+"75-112.5S  ";
                annotationField[11]=lead_rhythm[2]+"112.5-150S ";


            }
            else if(TimeRhythm==180)
            {
                lengh_annot="15";
                annotationField[0]=lead_rhythm[0]+"00-45S   ";
                annotationField[1]=lead_rhythm[0]+"45-90S   ";
                annotationField[2]=lead_rhythm[0]+"90-135S  ";
                annotationField[3]=lead_rhythm[0]+"135-180S ";
                annotationField[4]=lead_rhythm[1]+"00-45S   ";
                annotationField[5]=lead_rhythm[1]+"45-90S   ";
                annotationField[6]=lead_rhythm[1]+"90-135S  ";
                annotationField[7]=lead_rhythm[1]+"135-180S ";
                annotationField[8]=lead_rhythm[2]+"00-45S   ";
                annotationField[9]=lead_rhythm[2]+"45-90S   ";
                annotationField[10]=lead_rhythm[2]+"90-135S  ";
                annotationField[11]=lead_rhythm[2]+"135-180S ";


            }
        }
    }



    tem.append(RD_StopRecording(BUFFERED));
    tem.append(RD_ClearPage());
    tem.append(RD_TimeUnits_TimeAxisScale_SampleThrouput(SECONDS,rec_speed,"2400"));

    if (line>=12) tem.append(RD_SetTrace(";",true,"0",THIN,"1","400"));
    else  tem.append(RD_SetTrace(";",false,"0",THIN,"1","400"));
    if (line>=11) tem.append(RD_SetTrace(":",true,"0",THIN,"1","400"));
    else  tem.append(RD_SetTrace(":",false,"0",THIN,"1","400"));
    if (line>=10) tem.append(RD_SetTrace("9",true,"0",THIN,"1","400"));
    else  tem.append(RD_SetTrace("9",false,"0",THIN,"1","400"));
    if (line>=9) tem.append(RD_SetTrace("8",true,"0",THIN,"1","400"));
    else  tem.append(RD_SetTrace("8",false,"0",THIN,"1","400"));
    if (line>=8) tem.append(RD_SetTrace("7",true,"0",THIN,"1","400"));
    else  tem.append(RD_SetTrace("7",false,"0",THIN,"1","400"));
    if (line>=7) tem.append(RD_SetTrace("6",true,"0",THIN,"1","400"));
    else  tem.append(RD_SetTrace("6",false,"0",THIN,"1","400"));
    if (line>=6) tem.append(RD_SetTrace("5",true,"0",THIN,"1","400"));
    else  tem.append(RD_SetTrace("5",false,"0",THIN,"1","400"));
    if (line>=5) tem.append(RD_SetTrace("4",true,"0",THIN,"1","400"));
    else  tem.append(RD_SetTrace("4",false,"0",THIN,"1","400"));
    if(line>=4)  tem.append(RD_SetTrace("3",true,"0",THIN,"1","400"));
    else  tem.append(RD_SetTrace("3",false,"0",THIN,"1","400"));
    if(line>=3)  tem.append(RD_SetTrace("2",true,"0",THIN,"1","400"));
    else  tem.append(RD_SetTrace("2",false,"0",THIN,"1","400"));
    if(line>=2)  tem.append(RD_SetTrace("1",true,"0",THIN,"1","400"));
    else  tem.append(RD_SetTrace("1",false,"0",THIN,"1","400"));
    if(line>=1)  tem.append(RD_SetTrace("0",true,"0",THIN,"1","400"));
    else  tem.append(RD_SetTrace("0",false,"0",THIN,"1","400"));
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_StartRecording(REPORT));
    data_rec.append(QByteArray::fromHex(tem.toLatin1()));
    size=size+tem.size();















//    switch(Data.RecSetting.PrintModinfo.LenOfRhythmRec)
//    {
//    case LEN_30_SEC:  TimeRhythm=60 ;annotationField[0]="00-05S  ";annotationField[1]="05-10S  ";annotationField[2]="10-15S  ";annotationField[3]="15-20S  ";annotationField[4]="20-25S  ";annotationField[5]="25-30S  ";annotationField[6]="30-35S  ";annotationField[7]="35-40S  ";annotationField[8]="40-45S  ";annotationField[9]="45-50S  ";annotationField[10]="50-55S  ";annotationField[11]="55-60S  ";break;
//    case LEN_60_SEC:  TimeRhythm=60 ;annotationField[0]="00-05S  ";annotationField[1]="05-10S  ";annotationField[2]="10-15S  ";annotationField[3]="15-20S  ";annotationField[4]="20-25S  ";annotationField[5]="25-30S  ";annotationField[6]="30-35S  ";annotationField[7]="35-40S  ";annotationField[8]="40-45S  ";annotationField[9]="45-50S  ";annotationField[10]="50-55S  ";annotationField[11]="55-60S  ";break;
//    case LEN_90_SEC:   TimeRhythm=120 ;annotationField[0]="00-10S  ";annotationField[1]="10-20S  ";annotationField[2]="20-30S  ";annotationField[3]="30-40S  ";annotationField[4]="40-50S  ";annotationField[5]="50-60S  ";annotationField[6]="60-70S  ";annotationField[7]="70-80S  ";annotationField[8]="80-90S  ";annotationField[9]="90-100S  ";annotationField[10]="100-110S  ";annotationField[11]="110-120S  ";break;
//    case LEN_120_SEC: TimeRhythm=120;annotationField[0]="00-10S  ";annotationField[1]="10-20S  ";annotationField[2]="20-30S  ";annotationField[3]="30-40S  ";annotationField[4]="40-50S  ";annotationField[5]="50-60S  ";annotationField[6]="60-70S  ";annotationField[7]="70-80S  ";annotationField[8]="80-90S  ";annotationField[9]="90-100S  ";annotationField[10]="100-110S  ";annotationField[11]="110-120S  ";break;
//    case LEN_150_SEC: TimeRhythm=180;annotationField[0]="00-15S  ";annotationField[1]="15-30S  ";annotationField[2]="30-45S  ";annotationField[3]="45-60S  ";annotationField[4]="60-75S  ";annotationField[5]="75-90S  ";annotationField[6]="90-105S  ";annotationField[7]="105-120S  ";annotationField[8]="120-135S  ";annotationField[9]="135-150S  ";annotationField[10]="150-165S  ";annotationField[11]="165-180S  ";break;
//    case LEN_180_SEC: TimeRhythm=180;annotationField[0]="00-15S  ";annotationField[1]="15-30S  ";annotationField[2]="30-45S  ";annotationField[3]="45-60S  ";annotationField[4]="60-75S  ";annotationField[5]="75-90S  ";annotationField[6]="90-105S  ";annotationField[7]="105-120S  ";annotationField[8]="120-135S  ";annotationField[9]="135-150S  ";annotationField[10]="150-165S  ";annotationField[11]="165-180S  ";break;
//    };


    tem.clear();
    if(line>=4)
    {
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_SelectDefineTextElement("128",lengh_annot,annotationField[0]));
    tem.append(RD_TTEXTVerticalPosition(I_OFFSET_Annotation)); //This position is for before TextElement
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_SelectDefineTextElement("129",lengh_annot,annotationField[1]));
    tem.append(RD_TTEXTVerticalPosition(II_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_SelectDefineTextElement("130",lengh_annot,annotationField[2]));
    tem.append(RD_TTEXTVerticalPosition(III_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_SelectDefineTextElement("131",lengh_annot,annotationField[3]));
    tem.append(RD_TTEXTVerticalPosition(AVR_OFFSET_Annotation)); //+ 115 //This position is for before TextElement

    }
    if(line>=6)
    {
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_SelectDefineTextElement("132",lengh_annot,annotationField[4]));
    tem.append(RD_TTEXTVerticalPosition(AVL_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_SelectDefineTextElement("133",lengh_annot,annotationField[5]));
    tem.append(RD_TTEXTVerticalPosition(AVF_OFFSET_Annotation)); //+ 115 //This position is for before TextElement

    }
    if(line>=8)
    {
 tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
        tem.append(RD_SelectDefineTextElement("134",lengh_annot,annotationField[6]));
    tem.append(RD_TTEXTVerticalPosition(V1_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_SelectDefineTextElement("135",lengh_annot,annotationField[7]));
    tem.append(RD_TTEXTVerticalPosition(V2_OFFSET_Annotation)); //+ 115 //This position is for before TextElement

    }
    if(line>=12)
    {

     tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_SelectDefineTextElement("136",lengh_annot,annotationField[8]));
    tem.append(RD_TTEXTVerticalPosition(V3_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_SelectDefineTextElement("137",lengh_annot,annotationField[9]));
    tem.append(RD_TTEXTVerticalPosition(V4_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_SelectDefineTextElement("138",lengh_annot,annotationField[10]));
    tem.append(RD_TTEXTVerticalPosition(V5_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
    tem.append(RD_FontOrientation(HORIZONTAL));tem.append(RD_FontOrientation(HORIZONTAL));
    tem.append(RD_SelectDefineTextElement("139",lengh_annot,annotationField[11]));
    tem.append(RD_TTEXTVerticalPosition(V6_OFFSET_Annotation)); //+ 115 //This position is for before TextElement
    }
    data_rec.append(QByteArray::fromHex(tem.toLatin1()));
    size=size+tem.size();
    tem.append(29);
    tem.append(24);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);
    data_rec.append(tem.toLatin1());
    size=size+tem.size();

    tem.append(29);
    tem.append(24);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);

    tem.append(0xc0);
    tem.append(64);
    data_rec.append(tem.toLatin1());
    size=size+tem.size();

    data_rec.append(space_Qbyte(38));
}
void Recorder::Timer_checklead_timeout()
{
    Timer_checklead.stop();
    //Type_CheckLead();
}

void Recorder::_delay_for_reset_timeout()
{
    _delay_for_reset.stop();
   //Header_maker();
   //print_info1();
   Start_Rec();


}

void Recorder::getData(RecInData In)
{
    //    if(In.RecSetting.IsReview)
    //    {
    //      Review(In);
    //        return;
    //    }
    Data=In;

    if( log_start==true)
    {
        data_log_Real();
    }
    //    else if( REC_State==REC_ISSTART && start_recording==1 && Group_LEAD_draw!=1 && Data.RecSetting.PrintModinfo.RecState==REC_STATE_SYNC  && (choose_mode=="AUTO 3+1"||choose_mode=="AUTO 1+1") )
    // {





    //           QVector<qint16> buffer[ECG_LEAD_NUM_SIZE];
    //           qint8 lb=0;
    //           qint8 hb=0;
    //           qint16 RythmLead_buff=0;
    //           bool pos_neg=false;
    //           float tempFloat=0;
    //           buffer[ReferenceLead[0]].clear();
    //          // if(Data.LeadsBuff[ReferenceLead[0]].size()>200)Data.LeadsBuff[ReferenceLead[0]].clear();
    //         for(quint32 x=0;x<Data.LeadsBuff[ReferenceLead[0]].size();x++)
    //         {

    //             tempFloat=Data.LeadsBuff[ReferenceLead[0]].at(x);
    //             if(tempFloat==0XFFFF)
    //             {
    //                 if(pos_neg==false)
    //                 {
    //                     buffer[ReferenceLead[0]].append(valid_data[ReferenceLead[0]]+20);
    //                     pos_neg=true;
    //                 }
    //                 else
    //                 {
    //                     buffer[ReferenceLead[0]].append(valid_data[ReferenceLead[0]]-20);
    //                     pos_neg=false;
    //                 }
    //             }
    //             else
    //             {
    //                 buffer[ReferenceLead[0]].append((int)tempFloat);
    //                 valid_data[ReferenceLead[0]]=(int)tempFloat;
    //             }
    //             //buffer[i].append((int)tempFloat);
    //         }


    //         for(int x=0;x<buffer[ReferenceLead[0]].size();x++)
    //         {



    //             RythmLead_buff=buffer[ReferenceLead[0]].at(x);
    //             RythmLead_buff=(RythmLead_buff+Pluse_OFFSET.toInt());

    //             hb=RythmLead_buff >>8;
    //             hb=hb & 0x00FF;
    //             RythmLead.append(hb);
    //             lb=RythmLead_buff & 0x00FF;
    //             RythmLead.append(lb);

    //         }


    // }
    if(In.RecSetting.IsNew)
    {
        if(In.RecSetting.IsNextLead==false && In.RecSetting.IsPrevLead==false && false == In.RecSetting.IsStartRec && In.RecSetting.IsCalib==false && In.RecSetting.IsRecTest==false)
        {
            //    Timer_Data_Log_real.stop();
            // writetoFile(data_rec);
            Timer_Draw_real.stop();
            Timer_Data_Log_real.stop();
            log_start=false;
            con=0;
            size=0;
            stop_key_rec=1;
            data_rec.clear();
            // space_Qstring(45,false);
            _delay.stop();


            //send_group_Timer.stop();
            //ZF
            // tem.append();
            _PortRecorder.clear(QSerialPort::AllDirections );
            _PortRecorder.clear(QSerialPort::AllDirections );

            //    data_rec.append(QByteArray::fromHex(RD_StopRecording(IMMEDIATE).toLatin1()));
            //     size=size+data_rec.size();
            REC_State=REC_ISEND;
#if defined(Q_PROCESSOR_ARM)

            QProcess1.execute("/bin/sh -c \"raspi-gpio set 25 dh\"");

            QProcess1.execute("/bin/sh -c \"raspi-gpio set 25 dl\"");
            _PortRecorder.clear(QSerialPort::AllDirections );
#else
            QString tem=NULL;
            QByteArray tem1=NULL;
            tem.append(RD_Reset(post));
            tem1.append(QByteArray::fromHex(tem.toLatin1()));
            _PortRecorder.write(tem1,tem1.length()) ;
#endif
            _delay_line_feed.start(2000);


            send_group_Timer.stop();
send_group_change.stop();


            if(choose_mode=="AUTO 3"||choose_mode=="AUTO 3+1"||choose_mode=="AUTO 3+2"||choose_mode=="AUTO 3+3"||choose_mode=="MANUAL 3"||choose_mode=="MANUAL 3+1")
            {



                SendGroup(3,1);

            }
            else if(choose_mode=="AUTO 6+3"||choose_mode=="AUTO 6+2"||choose_mode=="AUTO 6+1"||choose_mode=="AUTO 6"||choose_mode=="MANUAL 6")
            {


                SendGroup(6,1);



            }
            else if(choose_mode=="AUTO 1+1"||choose_mode=="MANUAL 1+1")
            {

                SendGroup(1,1);
            }
            else if(choose_mode=="AUTO 12"||choose_mode=="MANUAL 12")
            {

                SendGroup(12,1);
            }
            sendisend();
        }
    }
    if(false == In.RecSetting.IsNew)
    {
        return;
    }

    if(In.RecSetting.IsNew)
    {
        if((In.RecSetting.IsNextLead==true || In.RecSetting.IsPrevLead==true) && REC_State==RECORDING)
        {

            manual();

        }
        //        else if(  REC_State==RECORDING)
        //        {
        //            manual(In);
        //        }

        // qDebug()<<"recorder***************************************************";
         else if(true == In.RecSetting.IsStartRec )
        {

            // In.RecSetting.IsStartRec = true;  //temp condition for test
            qDebug()<<"update................";
            //#if (RECORDER_DEVICE==BOARD)
            // Start_Rec();
            //#elif (RECORDER_DEVICE==PC)
           // QString tem=NULL;
         //   QByteArray tem1=NULL;
           // tem.append(RD_Reset(post));
           // tem1.append(QByteArray::fromHex(tem.toLatin1()));
           // _PortRecorder.write(tem1,tem1.length()) ;
        //   QProcess1.execute("/bin/sh -c \"echo 1 > /sys/class/gpio/pioB16/value\"");

        //    QProcess1.execute("/bin/sh -c \"echo 0 > /sys/class/gpio/pioB16/value\"");
            rec_msg.clear();
#if defined(Q_PROCESSOR_ARM)

QProcess1.execute("/bin/sh -c \"raspi-gpio set 25 dh\"");

QProcess1.execute("/bin/sh -c \"raspi-gpio set 25 dl\"");
#else
QString tem=NULL;
          QByteArray tem1=NULL;
         tem.append(RD_Reset(post));
           tem1.append(QByteArray::fromHex(tem.toLatin1()));
          _PortRecorder.write(tem1,tem1.length()) ;
#endif

         _delay_for_reset.setInterval(1000);
           _delay_for_reset.start();
          //#endif





        }
        else if(In.RecSetting.IsCalib)
        {
         REC_CALIB=true;
           Start_calib();





        }
        else if(false == In.RecSetting.IsStartRec && REC_State!=REC_ISEND )
        {
        //    Timer_Data_Log_real.stop();
Timer_Draw_real.stop();
Timer_Data_Log_real.stop();
log_start=false;
            con=0;
            size=0;
            stop_key_rec=1;
            data_rec.clear();
           // space_Qstring(45,false);
            _delay.stop();


            send_group_Timer.stop();
            //ZF
           // tem.append();
_PortRecorder.clear(QSerialPort::AllDirections );
_PortRecorder.clear(QSerialPort::AllDirections );

        //    data_rec.append(QByteArray::fromHex(RD_StopRecording(IMMEDIATE).toLatin1()));
       //     size=size+data_rec.size();
            REC_State=REC_ISEND;
#if defined(Q_PROCESSOR_ARM)

QProcess1.execute("/bin/sh -c \"raspi-gpio set 25 dh\"");

QProcess1.execute("/bin/sh -c \"raspi-gpio set 25 dl\"");
_PortRecorder.clear(QSerialPort::AllDirections );
#else
QString tem=NULL;
          QByteArray tem1=NULL;
         tem.append(RD_Reset(post));
           tem1.append(QByteArray::fromHex(tem.toLatin1()));
          _PortRecorder.write(tem1,tem1.length()) ;
#endif
          _delay_line_feed.start(1000);

            send_group_Timer.stop();

            if(choose_mode=="AUTO 3"||choose_mode=="AUTO 3+1"||choose_mode=="AUTO 3+2"||choose_mode=="AUTO 3+3"||choose_mode=="MANUAL 3"||choose_mode=="MANUAL 3+1")
            {



                SendGroup(3,1);

            }
            else if(choose_mode=="AUTO 6+3"||choose_mode=="AUTO 6+2"||choose_mode=="AUTO 6+1"||choose_mode=="AUTO 6"||choose_mode=="MANUAL 6")
            {


                SendGroup(6,1);



            }
            else if(choose_mode=="AUTO 1+1"||choose_mode=="MANUAL 1+1")
            {

                SendGroup(1,1);
            }
            else if(choose_mode=="AUTO 12"||choose_mode=="MANUAL 12")
            {

                SendGroup(12,1);
            }
            //sendisend();

        }




    }
}



/************************************************************************************//*!**
* @fn    void Recorder::sendData()
* @berif ...
*
* @par
* ...
*
* @author        Mohamamd shokri
* @version       1.0
* @date          ...
*
* @param[in]     ...         ...
* @param[out]    ...         ...
*
* @return        None
*
******************************************************************************************/
void Recorder::sendData()
{
    _OutData.TypeReq = TYPE_REQ_RECORDER_TO_UI;
    _OutData.IsChange=true;
    emit sendData(_OutData);
    _OutData.IsChange=false;
    _OutData.IsEndGroupRec=false;
    emit sendData(_OutData);
}

/************************************************************************************//*!**
* @fn    void Recorder::initData()
* @berif ...
*
* @par
* ...
*
* @author        Mohamamd shokri
* @version       1.0
* @date          ...
*
* @param[in]     ...         ...
* @param[out]    ...         ...
*
* @return        None
*
******************************************************************************************/

void Recorder::initData()
{
    mesurment_flag=0;
    rec_version.clear();
    rec_msg.clear();
    REC_CALIB=false;
    REC_State=REC_ISEND;
    first=1;
    rec_speed_int=25;
    start_recording=0;
    state_lead=0;
    log_start=false;
    Automode=true;
    _OutData.PaperOut=false;
    _OutData.HighTemp=false;
    _OutData.HighVoltage=false;
    _OutData.LowVoltage=false;
    _OutData.OpenDoor=false;
    _OutData.HardwareError=false;
    //#if (RECORDER_DEVICE==BOARD)

    //    QProcess1.execute("/bin/sh -c \"echo 48 > /sys/class/gpio/export\"");
    //    QProcess1.execute("/bin/sh -c \"echo out > /sys/class/gpio/pioB16/direction\"");
    //    QProcess1.execute("/bin/sh -c \"echo 58 > /sys/class/gpio/export\"");
    //    QProcess1.execute("/bin/sh -c \"echo out > /sys/class/gpio/pioB16/direction\"");
    //    QProcess1.execute("/bin/sh -c \"echo 1 > /sys/class/gpio/pioB16/value\"");
    //    QProcess1.execute("/bin/sh -c \"echo 0 > /sys/class/gpio/pioB16/value\"");

    //#endif


    _delay.setInterval(1000);
    Timer_Data_Log_real.setInterval(60);
    _delay_without_header.setInterval(2000);
    // send_group_Timer.setInterval(1000);
    send_group_state=0;

namefile=1;
}


Recorder::~Recorder()
{

    //#if (RECORDER_DEVICE==BOARD)

    //file.close();
    //#endif
    _PortRecorder.close();
}

/************************************************************************************//*!**
* @fn    void Recorder::initData()
* @berif ...
*
* @par
* ...
*
* @author        koroush eskandary
* @version       1.0
* @date          ...
*
* @param[in]     ...         ...
* @param[out]    ...         ...
*
* @return        None
*
******************************************************************************************/
extern void scaleBuff();
void Recorder::print_info1()
{
    QByteArray temp=0;
    quint8 No_filter=0;
    struct header_prints header;
    GUI_Rect Rect = {00,GUI_LCD_LENGTH-30,90,GUI_LCD_HEIGHT };
    class Font Font;
    Font.SetProperty(GUI_BITMAP_TRANSPARENT);
    Font.ClearProperty(GUI_BITMAP_TRANSPARENT);
    Font.SetProperty(GUI_FONT_NONE_WRAP);
    Font.SetTextColor(BLACK24);
    Font.SetTextBgColor(WHITE24);

    Font.SetDirection(GUI_FONT_DIR_RTL);

    QStringList headerValue;
    QStringList englishHeader = {"Date", "Time", "Rec Mode", "Rec Time", "Long Lead", "Speed", "Gain", "Filter", "Pace", "Measurment", "Power",
                                 "PACS", "Smart", "Save", "Heart Rate","Name","ID","Gender","Weight","Height","Age","Blood Type","Phys.name","Hosp/Ward","Co.","Ver"};
    QStringList persianHeader = {"تاریخ", "ساعت", "حالت رکورد","مدت رکورد", "لید پیوسته", "سرعت", "گین", "فیلتر", "پیس", "اندازه گیری", "منبع تغذیه", "پکس", "رکورد هوشمند", "ذخیره سازی"
                                 ,"ضربان قلب","نام","شماره شناسایی","جنسیت","وزن","قد","سن","گروه خونی","نام پزشک","نام بیمارستان","مدل","ورژن"};


    if(Data.RecSetting.SystemSettingInfo.CalendarType==CALENDAR_CHRISTIAN)
    {
        header.date=Data.RecSetting.SystemSettingInfo.SysDateTime.date().toString("yyyy/MM/dd");
    }
    else
    {

        QStringList SOLAR=  ConvertDate.MiladytoShamsi(Data.RecSetting.SystemSettingInfo.SysDateTime.date().toString("yyyy"),Data.RecSetting.SystemSettingInfo.SysDateTime.date().toString("MM"),Data.RecSetting.SystemSettingInfo.SysDateTime.date().toString("dd"));
        header.date=SOLAR[0]+"/"+SOLAR[1]+"/"+SOLAR[2];
    }
    header.time=Data.RecSetting.SystemSettingInfo.SysDateTime.time().toString("hh:mm:ss");
    switch(Data.RecSetting.PrintModinfo.Mode)
    {
    case RECORDMODE_MANUAL_1_1:   header.rec_type="Manual 1+1";break;
    case RECORDMODE_MANUAL_3:     header.rec_type="Manual 3";break;
    case RECORDMODE_MANUAL_3_1:   header.rec_type="Manual 3+1";break;
    case RECORDMODE_MANUAL_3_2:   header.rec_type="Manual 3+2";break;
    case RECORDMODE_MANUAL_3_3:   header.rec_type="Manual 3+3";break;
    case RECORDMODE_MANUAL_6:     header.rec_type="Manual 6";break;
    case RECORDMODE_MANUAL_6_1:   header.rec_type="Manual 6+1";break;
    case RECORDMODE_MANUAL_6_2:   header.rec_type="Manual 6+2";break;
    case RECORDMODE_MANUAL_6_3:   header.rec_type="Manual 6+3";break;
    case RECORDMODE_MANUAL_12:    header.rec_type="Manual 12";break;
    case RECORDMODE_AUTO_1_1:     header.rec_type="Auto 1+1";break;
    case RECORDMODE_AUTO_3:       header.rec_type="Auto 3";break;
    case RECORDMODE_AUTO_3_1:     header.rec_type="Auto 3+1";break;
    case RECORDMODE_AUTO_3_2:     header.rec_type="Auto 3+2";break;
    case RECORDMODE_AUTO_3_3:     header.rec_type="Auto 3+3";break;
    case RECORDMODE_AUTO_6:       header.rec_type="Auto 6";break;
    case RECORDMODE_AUTO_6_3:     header.rec_type="Auto 6+3";break;
    case RECORDMODE_AUTO_6_2:     header.rec_type="Auto 6+2";break;
    case RECORDMODE_AUTO_6_1:     header.rec_type="Auto 6+1";break;
    case RECORDMODE_AUTO_12:      header.rec_type="Auto 12";break;
    case RECORDMODE_RHYTHM_1:       header.rec_type="Rhythm_1";break;
    case RECORDMODE_RHYTHM_2:       header.rec_type="Rhythm_2";break;
    case RECORDMODE_RHYTHM_3:       header.rec_type="Rhythm_3";break;
    default:                      header.rec_type="Error";break ;
    };
    //Data.HeartRate=60;
    if(Data.HeartRate>=20 && Data.HeartRate<=300)
    {

        header.heart_rate=QString::number(Data.HeartRate) ;
    }
    else if(Data.HeartRate<20)
    {
        header.heart_rate="---";
    }
    else if(Data.HeartRate>300)
    {
        header.heart_rate="+++";
    }
    //   header.name=Data.RecSetting.PatientInfo.Name;
    if(Data.RecSetting.UserSettingInfo.Demo==STATUS_OFF)
    {
        header.name=Data.RecSetting.PatientInfo.Name;
        header.patient_id=Data.RecSetting.PatientInfo.ID;
        header.hospital_ward=Data.RecSetting.SystemSettingInfo.HospitalWard;
        header.physician_name=Data.RecSetting.PatientInfo.PhysicianName;
    }
    else
    {
        header.name= "DEMO";
        header.patient_id="DEMO";
        header.hospital_ward="DEMO";
        header.physician_name="DEMO";
    }

    switch(Data.RecSetting.PatientInfo.Gender)
    {
    case GENDER_MALE:   header.gender="Male";break;
    case GENDER_FEMALE: header.gender="Female";break;
    case GENDER_NONE:   header.gender="None";break;
    default:            header.gender="None";
    };
    header.weight=Data.RecSetting.PatientInfo.Weight;

    switch(Data.RecSetting.PatientInfo.Units.Weight)
    {
    case WEIGHT_UNIT_KG: header.weightUNIT="Kg";break;
    case WEIGHT_UNIT_LB: header.weightUNIT="LB";break;
    default:             header.weightUNIT="None";break;
    };

    header.height=Data.RecSetting.PatientInfo.Height;
    // header.height="180";
    // Data.RecSetting.PatientInfo.Units.Height=HIGHT_UNIT_CM;
    switch(Data.RecSetting.PatientInfo.Units.Height)
    {
    case HIGHT_UNIT_CM:   header.heightUNIT="Cm";break;
    case HIGHT_UNIT_FOOT: header.heightUNIT="foot";break;
    default:              header.heightUNIT="None";break;
    };
    //Data.RecSetting.PatientInfo.BloodType=O_BLOOD_POSITIVE;
    switch(Data.RecSetting.PatientInfo.BloodType)
    {
    case A_BLOOD_POSITIVE: header.blood_type="A+";break;
    case A_BLOOD_NEGATIVE: header.blood_type="A-";break;
    case B_BLOOD_POSITIVE: header.blood_type="B+";break;
    case B_BLOOD_NEGATIVE: header.blood_type="B-";break;
    case AB_BLOOD_POSITIVE:header.blood_type="AB+";break;
    case AB_BLOOD_NEGATIVE:header.blood_type="AB-";break;
    case O_BLOOD_POSITIVE: header.blood_type="O+";break;
    case O_BLOOD_NEGATIVE: header.blood_type="O-";break;
    case BLOOD_UNKNOWN:    header.blood_type="Unknown";break;
    default:               header.blood_type="Unknown";
    };
    header.age=Data.RecSetting.PatientInfo.Age;
    // header.age="35";
    // Data.RecSetting.PatientInfo.Units.Age=AGE_UNIT_YEARS;
    switch(Data.RecSetting.PatientInfo.Units.Age)
    {
    case AGE_UNIT_YEARS:   header.ageUNIT="Years";break;
    case AGE_UNIT_MONTH:   header.ageUNIT="Month";break;
    default:               header.ageUNIT="None";break;
    };

    switch(Data.RecSetting.RecInfo.Sensitivity)
    {
    case SENSITIVITY_2_5:   header.gain="2.5";break;
    case SENSITIVITY_5:     header.gain="5";break;
    case SENSITIVITY_10:    header.gain="10";break;
    case SENSITIVITY_20:    header.gain="20";break;
    case SENSITIVITY_AUTO:
    {
        switch(Data.RecSetting.RecInfo.AutoGain)
        {
        case SENSITIVITY_2_5:   header.gain="Auto(2.5)";break;
        case SENSITIVITY_5:     header.gain="Auto(5)";break;
        case SENSITIVITY_10:    header.gain="Auto(10)";break;
        case SENSITIVITY_20:    header.gain="Auto(20)";break;
        default:                header.gain="Error";
        }break;
    }

    default:                header.gain="Error";
    };
    // header.filter="0.5-150-H50-EmG";
    //  Data.RecSetting.Filterinfo.DriftFilter=STATUS_ON;
    switch(Data.RecSetting.Filterinfo.DriftFilter)
    {
    case STATUS_OFF: header.filterdrift=" ";No_filter++;break;
    case STATUS_ON:  header.filterdrift="Drift-";break;
    default:         header.filterdrift="error-";
    };
    // Data.RecSetting.Filterinfo.LowPassFilter=FRQ_150_HZ;
    switch(Data.RecSetting.Filterinfo.LowPassFilter)
    {
    case FRQ_OFF:     header.filterlowpass=" ";No_filter++;break;
    case FRQ_25_HZ:   header.filterlowpass="25-";break;
    case FRQ_35_HZ:   header.filterlowpass="35-";break;
    case FRQ_75_HZ:   header.filterlowpass="75-";break;
    case FRQ_150_HZ:  header.filterlowpass="150-";break;
    default:          header.filterlowpass="error-";
    };
    //Data.RecSetting.Filterinfo.HUMFilter=FRQ_50_HZ;
    switch(Data.RecSetting.Filterinfo.HUMFilter)
    {
    case HUM_FILTER_OFF: header.filterHUM=" ";No_filter++;break;
    case FRQ_50_HZ:      header.filterHUM="HUM-";break;
    case FRQ_60_HZ:      header.filterHUM="HUM-";break;
    case HUM_FILTER_ON:  header.filterHUM="HUM-";break;
    default:             header.filterHUM="error";

    };
    // Data.RecSetting.Filterinfo.EMGFilter=STATUS_OFF;
    switch(Data.RecSetting.Filterinfo.EMGFilter)
    {
    case STATUS_OFF:     header.filterEMG=" ";No_filter++;break;
    case STATUS_ON:      header.filterEMG="EMG";break;
    default:             header.filterEMG="error";
    };
    // header.hospital_ward=Data.RecSetting.SystemSettingInfo.HospitalWard;
    // header.hospital_ward="Milad Hospital";
    header.speed=rec_speed;

    //header.physician_name="Dr mansoori";
    //Data.RecSetting.RecInfo.RecTime=REC_TIME_6;
    header.rec_time=QString::number(Data.RecSetting.RecInfo.RecTime+3) ;
    header.rhythm_time=QString::number((Data.RecSetting.PrintModinfo.LenOfRhythmRec+1)*30) ;
    if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_1_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6)header.rec_time="---";
    switch(Data.RecSetting.PrintModinfo.RhythmLead[0])
    {
    case ECG_LEAD_I:   header.rhythm_lead_1="I";break;
    case ECG_LEAD_II:  header.rhythm_lead_1="II";break;
    case ECG_LEAD_V1:  header.rhythm_lead_1="V1";break;
    case ECG_LEAD_V2:  header.rhythm_lead_1="V2";break;
    case ECG_LEAD_V3:  header.rhythm_lead_1="V3";break;
    case ECG_LEAD_V4:  header.rhythm_lead_1="V4";break;
    case ECG_LEAD_V5:  header.rhythm_lead_1="V5";break;
    case ECG_LEAD_V6:  header.rhythm_lead_1="V6";break;
    case ECG_LEAD_III: header.rhythm_lead_1="III";break;
    case ECG_LEAD_AVR: header.rhythm_lead_1="aVR";break;
    case ECG_LEAD_AVL: header.rhythm_lead_1="aVL";break;
    case ECG_LEAD_AVF: header.rhythm_lead_1="aVF";break;
    default:           header.rhythm_lead_1="error";
    };
    switch(Data.RecSetting.PrintModinfo.RhythmLead[1])
    {
    case ECG_LEAD_I:   header.rhythm_lead_2="I";break;
    case ECG_LEAD_II:  header.rhythm_lead_2="II";break;
    case ECG_LEAD_V1:  header.rhythm_lead_2="V1";break;
    case ECG_LEAD_V2:  header.rhythm_lead_2="V2";break;
    case ECG_LEAD_V3:  header.rhythm_lead_2="V3";break;
    case ECG_LEAD_V4:  header.rhythm_lead_2="V4";break;
    case ECG_LEAD_V5:  header.rhythm_lead_2="V5";break;
    case ECG_LEAD_V6:  header.rhythm_lead_2="V6";break;
    case ECG_LEAD_III: header.rhythm_lead_2="III";break;
    case ECG_LEAD_AVR: header.rhythm_lead_2="aVR";break;
    case ECG_LEAD_AVL: header.rhythm_lead_2="aVL";break;
    case ECG_LEAD_AVF: header.rhythm_lead_2="aVF";break;
    default:           header.rhythm_lead_2="error";
    };
    switch(Data.RecSetting.PrintModinfo.RhythmLead[2])
    {
    case ECG_LEAD_I:   header.rhythm_lead_3="I";break;
    case ECG_LEAD_II:  header.rhythm_lead_3="II";break;
    case ECG_LEAD_V1:  header.rhythm_lead_3="V1";break;
    case ECG_LEAD_V2:  header.rhythm_lead_3="V2";break;
    case ECG_LEAD_V3:  header.rhythm_lead_3="V3";break;
    case ECG_LEAD_V4:  header.rhythm_lead_3="V4";break;
    case ECG_LEAD_V5:  header.rhythm_lead_3="V5";break;
    case ECG_LEAD_V6:  header.rhythm_lead_3="V6";break;
    case ECG_LEAD_III: header.rhythm_lead_3="III";break;
    case ECG_LEAD_AVR: header.rhythm_lead_3="aVR";break;
    case ECG_LEAD_AVL: header.rhythm_lead_3="aVL";break;
    case ECG_LEAD_AVF: header.rhythm_lead_3="aVF";break;
    default:           header.rhythm_lead_3="error";
    };

    switch(Data.RecSetting.PrintModinfo.RecState)
    {
    case REC_STATE_SYNC:           header.rec_mod="Sync";break;
    case REC_STATE_REAL_TIME:       header.rec_mod="Real";break;
    default:                          header.rec_mod="error";
    };
    // Data.RecSetting.RecStatus=REC_STATUS_NORMAL;
    switch(Data.RecSetting.RecStatus)
    {
    case REC_STATUS_NORMAL:           header.rec_status="Normal ";break;
    case REC_STATUS_RHYTHM:           header.rec_status="Normal ";break;
    case REC_STATUS_REVIEW:           header.rec_status="REVIEW ";break;
    case REC_STATUS_PERIODIC:         header.rec_status="PERIODIC ";break;
    case REC_STATUS_COPY:             header.rec_status="COPY ";break;
    case REC_STATUS_PERIODIC_RHYTHM:  header.rec_status="PERIODIC ";break;
    default:                          header.rec_status="error ";
    };
    // Data.RecSetting.UserSettingInfo.Pace=STATUS_OFF;
    switch(Data.RecSetting.UserSettingInfo.Pace)
    {
    case STATUS_OFF:           header.Pace="OFF";break;
    case STATUS_ON:            header.Pace="ON";break;
    default:                   header.Pace="unknow";
    };
    // Data.RecSetting.SystemSettingInfo.Demo=STATUS_OFF;
    switch(Data.RecSetting.UserSettingInfo.Demo)
    {
    case STATUS_OFF:           header.Demo="";break;
    case STATUS_ON:            header.Demo="Demo ON";break;
    default:                   header.Demo="";
    };
    // Data.RecSetting.TypePower=TYPE_POWER_AC;
    switch(Data.RecSetting.SystemSettingInfo.PowerType)
    {
    case TYPE_POWER_AC:           header.Power="AC";break;
    case TYPE_POWER_BATTERY:      header.Power="Batt";break;
    default:                   header.Power="Unknow";
    };
    switch( Data.RecSetting.UserSettingInfo.Measurment)
    {
    case MEAS_DISABLE:           header.Measurment="OFF";break;
    case MEAS_GLOBAL:            header.Measurment="Enable(Global)";break;
    case MEAS_DETAILS:           header.Measurment="Enable(Details)";break;
    default:                     header.Measurment="Unknown";
    };
    header.empty="                              ";
    header.Dash="--------------------";

    //Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()="SAADAT";
    if(Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="SAADAT" || Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="SAADAT[M]")
    {
        header.company=Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()+"(DENA 1210)";
    }
    else if(Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="DAHIAN")
    {
        header.company=Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()+"(YASHAM 1260)";
    }
    else if(Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="TRIONARA")
    {
        header.company=Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()+"(KARDIO 1210)";
    }
    else if(Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="URUK")
    {
        header.company=Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()+"(EM 1210)";
    }
    else if(Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="INKAMED")
    {
        header.company=Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()+"(SADEWA)";
    }
    else if(Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()=="NONE")
    {
        header.company=Data.RecSetting.SystemSettingInfo.CompanyName.toUpper()+"(NONE)";
    }
    else
    {
        header.version=Data.RecSetting.Aboutinfo.MainSoftVersion+"/"+rec_version;
    }

    header.version=Data.RecSetting.Aboutinfo.MainSoftVersion+"/"+rec_version;

    switch( Data.RecSetting.UserSettingInfo.SmartRecord)
    {
    case STATUS_OFF:           header.rec_model="OFF";break;
    case STATUS_ON:            header.rec_model="ON";break;
    default:                     header.rec_model="Unknown";
    };
    switch( Data.RecSetting.SystemSettingInfo.NetworkSetting.Pacs)
    {
    case STATUS_OFF:           header.PACS="OFF";break;
    case STATUS_ON:            header.PACS="ON";break;
    default:                     header.PACS="Unknown";
    };
    switch( Data.RecSetting.UserSettingInfo.Save)
    {
    case DISABLE:           header.save="OFF";break;
    case ENABLE:            header.save="ON";break;
    default:                     header.save="Unknown";
    };

    headerValue << header.date;
    headerValue << header.time;
    headerValue << (header.rec_status+ header.rec_type);
    //  info[41]=("Rec Mode: "+header.rec_mod);
    if(Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM_1 &&Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM_2&&Data.RecSetting.PrintModinfo.Mode!=RECORDMODE_RHYTHM_3)
        headerValue <<(header.rec_time+" Sec");
    else {
        englishHeader[4] = "Rhythm Time";
        headerValue <<(header.rhythm_time+" Sec");
    }

    if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_1|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_2|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_2)
        header.lead_mode="Rhythm Lead";
    else header.lead_mode="Long Lead";
    if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_1|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_1 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_1)
    {
        englishHeader[4] = header.lead_mode;
        headerValue <<(header.rhythm_lead_1);
    }
    else if( Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_2||Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_2 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_2|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_2 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_2)
    {
        englishHeader[4] = header.lead_mode;
        headerValue <<(header.rhythm_lead_1+" - " + header.rhythm_lead_2);
    }
    else if(Data.RecSetting.PrintModinfo.Mode==RECORDMODE_RHYTHM_3|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_3_3 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6_3|| Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_3_3 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6_3)
    {
        englishHeader[4] = header.lead_mode;
        headerValue <<(header.rhythm_lead_1+" - " + header.rhythm_lead_2+" - " + header.rhythm_lead_3);
    }
    else if( Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_6  || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_6 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_MANUAL_12 || Data.RecSetting.PrintModinfo.Mode==RECORDMODE_AUTO_12)
    {
        englishHeader[4] = header.lead_mode;
        headerValue <<("---");
    }
    else
    {
        englishHeader[4] = "Rhythm Lead";
        headerValue << (header.rhythm_lead_1);
    }


    headerValue << (header.speed+" mm/s");
    headerValue << (header.gain+" mm/mv");
    if(No_filter<4){headerValue << (header.filterdrift+header.filterlowpass+header.filterHUM+header.filterEMG);}
    else{headerValue << "OFF";}
    headerValue << (header.Pace);
    headerValue << (header.Measurment);
    headerValue << (header.Power);
    headerValue << (header.PACS);
    headerValue << (header.rec_model);
    headerValue << (header.save);

    headerValue << (header.heart_rate+" bpm");
    headerValue << (header.name);
    headerValue << (header.patient_id);
    headerValue << (header.gender);
    headerValue << (header.weight+" "+header.weightUNIT);
    headerValue << (header.height+" "+header.heightUNIT);
    headerValue << (header.age+" "+header.ageUNIT);
    headerValue << (header.blood_type);
    headerValue << (header.physician_name);
    headerValue << (header.hospital_ward);

    headerValue << (header.company);
    headerValue << (header.version);

    QStringList Titrs;
    QStringList Headers = englishHeader;
    Font.SetDirection(GUI_FONT_DIR_LTR);
    quint8 Align = GUI_ALIGN_LEFT;
    if(LANGUAGE_PERSIAN == Data.RecSetting.SystemSettingInfo.Language)
    {
        Titrs << "تنظیمات سیستم";
        Titrs << "اطلاعات بیمار ";
        Titrs << "اطلاعات دستگاه";

        Headers = persianHeader;
        Font.SetDirection(GUI_FONT_DIR_RTL);
    }
    else{
        Titrs << "System Settings";
        Titrs << "Patient Info";
        Titrs << "Device Info";
    }

    for(int i=0; i<englishHeader.size() && i<headerValue.size(); i++)
    {
        if(englishHeader[i] == "Rec Mode"){
            Rect.y0 += 40;
            Font.SetFont(&GUI_VH_UCFontVazirmatn_Light60);
            Font.PutTextInRect(Titrs[0].toStdString().c_str() , Rect, Align);
            Rect.y0 += 50;
        }
        else if(englishHeader[i] == "Heart Rate"){
            Rect.y0 += 40;
            Font.SetFont(&GUI_VH_UCFontVazirmatn_Light60);
            Font.PutTextInRect(Titrs[1].toStdString().c_str() , Rect, Align);
            Rect.y0 += 50;
        }
        else if(englishHeader[i] == "Co."){
            Rect.y0 += 300;
            Font.SetFont(&GUI_VH_UCFontVazirmatn_Light60);
            Font.PutTextInRect(Titrs[2].toStdString().c_str() , Rect, Align);
            Rect.y0 += 50;
        }

        Font.SetFont(&GUI_VH_UCFontVazirmatn_Medium48);//GUI_VH_UCFontVazirmatn_Light60);
        Font.PutTextInRect((GUI_CONST char *)(Headers[i]+": ").toStdString().c_str(), Rect, Align);

        Font.SetFont(&GUI_VH_UCFontDubai_Light47);
        Font.PutsMaxLen((GUI_CONST char *)headerValue[i].toStdString().c_str());
        Rect.y0 += 40;
    }

    /////////////////////////////////////

    //putMeminFile2();
    scaleBuff();
    //putMeminFileHex();

    RD_bitmap(1);
    QByteArray info;
    QString tem=NULL;
    QByteArray tem1=NULL;
    tem.append(RD_bitmap( 1));
    tem1.append(QByteArray::fromHex(tem.toLatin1()));
    _PortRecorder.write(tem1,tem1.length()) ;

    for (int i=0; i<REC_MAX_NUM_COL;i++)
    {
        for (int j=REC_MAX_NUM_LINE-1;j>=0;j--)
        {
            info.append (sendRecBitMapBuff[j][i]);
        }
        _PortRecorder.write(info,info.length()) ;
        info.clear ();
    }

    tem1.clear ();
    tem.append(RD_bitmap( 0));
    tem1.append(QByteArray::fromHex(tem.toLatin1()));
    _PortRecorder.write(tem1,tem1.length()) ;

    clearFontBuff();
}
