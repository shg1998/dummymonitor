#ifndef RD_MSG_H
#define RD_MSG_H



#include <QDebug>
#include <QFile>
#include <QObject>
#include <QVector>

//#include "dialog.h"

#include<QProcess>
#include <QTimer>

#include <QString>

//Ascii hex string
#define AHS_XCLAM  "21"
#define AHS_STAR  "2A"
#define AHS_ESC "1B"


#define AHS_A   "41"
#define AHS_D   "44"
#define AHS_E   "45"
#define AHS_F   "46"
#define AHS_G   "47"
#define AHS_H   "48"
#define AHS_I   "49"
#define AHS_J   "4A"
#define AHS_M   "4D"
#define AHS_N   "4E"
#define AHS_O   "4F"
#define AHS_P   "50"
#define AHS_S   "53"
#define AHS_T   "54"
#define AHS_U   "55"
#define AHS_V   "56"
#define AHS_X   "58"
#define AHS_Y   "59"

#define AHS_b   "62"
#define AHS_c   "63"
#define AHS_d   "64"
#define AHS_e   "65"
#define AHS_f   "66"
#define AHS_g   "67"
#define AHS_h   "68"
#define AHS_m   "6D"
#define AHS_o   "6F"
#define AHS_p   "70"
#define AHS_r   "72"
#define AHS_s   "73"
#define AHS_t   "74"
#define AHS_u   "75"
#define AHS_v   "76"
#define AHS_w   "77"
#define AHS_y   "79"
#define AHS_z   "7A"


#define AHS_0   "30"
#define AHS_1   "31"
#define AHS_2   "32"
#define AHS_3   "33"
#define AHS_4   "34"
#define AHS_5   "35"
#define AHS_6   "36"
#define AHS_7   "37"
#define AHS_8   "38"
#define AHS_9   "39"
#define AHS_DOT   "5E"
#define LINE_FEED   "0A"

//TRIGGER BIT for 6 trace simultaneously
#define TRGBIT_TRC1  0x01
#define TRGBIT_TRC2  0x02
#define TRGBIT_TRC3  0x04
#define TRGBIT_TRC4  0x08
#define TRGBIT_TRC5  0x10
#define TRGBIT_TRC6  0x20
#define TRGBIT_TRC7  0x40
//BLANK BIT for 6 trace simultaneously
#define BLKBIT_TRC1  0x0001
#define BLKBIT_TRC2  0x0002
#define BLKBIT_TRC3  0x0004
#define BLKBIT_TRC4  0x0008
#define BLKBIT_TRC5  0x0010
#define BLKBIT_TRC6  0x0020
#define BLKBIT_TRC7  0x0040
#define BLKBIT_TRC8  0x0080
#define BLKBIT_TRC9  0x0100
#define BLKBIT_TRC10  0x0200
#define BLKBIT_TRC11  0x0400
#define BLKBIT_TRC12  0x0800
//class RD2_Recorder
//{
//public:
//    RD2_Recorder();
//};
enum RD_RESET
{
    no_post = 0,

    post
};
enum RD_REC_STOPMODE
{
    IMMEDIATE = 0,
    BUFFERED,
    END_OF_PAGE,
    RD_REC_STOPMODE_SIZE
};
enum RD_FONT_ORIENTATION
{
    VERTICAL = 0,
    HORIZONTAL,
    INVERT_VERTICAL,
    INVERT_HORIZONTAL,
    FONT_ORIENTAION_SIZE
};
enum RD_TRACE_WEIGHT
{
    THIN = 0,
    STANDARD,
    THICK,
    RD_TRACE_WEIGHT_SIZE
};
enum RD_TIME_UNITS
{
    SECONDS = 0,
    MINUTES,
    HOURS,
    RD_TIME_UNITS_SIZE
};
enum RD_REC_STARTMODE
{
    REALTIME = 0,
    REPORT,
    RD_REC_STARTMODE_SIZE
};
QByteArray test=0;
QString RD_FontOrientation(RD_FONT_ORIENTATION data)
{
    QString str = NULL;
    str+=AHS_ESC;
    str+=AHS_XCLAM;
    str+=AHS_p;
    switch(data)
    {
    case VERTICAL:
        str+=AHS_0; break;
    case HORIZONTAL:
        str+=AHS_1; break;
    case INVERT_VERTICAL:
        str+=AHS_2; break;
    case INVERT_HORIZONTAL:
        str+=AHS_3; break;
    default :
        qDebug()<<"<RD2 Recorder - Font Orientation> input data is not valid"; break;
    }
    str+=AHS_O;
    //return "HELLO";
    return str; //return ascii hex string code
}
/*----------------------------------------------------------------------------------------*/

/*---Font Control-------------------------------------------------------------------------*/

//Select Character | Escape!f#A | p | pr | [0,9]=mapped character code
QString RD_SelectCharacter(QString charcode)
{
    float temp;
    QString str = NULL;
    str+=AHS_ESC;
    str+=AHS_XCLAM;
    str+=AHS_f;

    temp=charcode.toFloat();
    if(temp<0 || temp>9)
    {
        qDebug()<<"<RD2 Recorder - Select Character> input data is not valid";
    }
    else
    {
        //QString result = QString::number( data, 16 );
        //str+=result;
        str+=(charcode.toLatin1().toHex()).toUpper();
    }
    str+=AHS_A;
    return str; //return ascii hex string code
}
QString RD_LINE_FEED()
{

    QString str = NULL;
    str+=LINE_FEED;
    //str+=AHS_DOT;
   // str+=AHS_J;


    return str; //return ascii hex string code
}
/*----------------------------------------------------------------------------------------*/

/*---Device Configuration-----------------------------------------------------------------*/

//Select Character | Escape!d#D | p | pr | [0.0,15.0]=volts. Warning if voltage < value

QString RD_VoltageWarningThreshold(/*double data*/QString value)
{
    float temp;
    QString str = NULL;
    str+=AHS_ESC;
    str+=AHS_XCLAM;
    str+=AHS_d;
    temp=value.toFloat();
    if(temp<0 || temp>15)
    {
        qDebug()<<"<RD2 Recorder - Voltage Warning Threshold> input data is not valid";
    }
    else
    {
        //QString result = QString::number( data,'G', 6 );
        //str+=result;
        str+=(value.toLatin1().toHex()).toUpper();
    }
    str+=AHS_D;
    return str; //return ascii hex string code
}

//Select Character | Escape!d#E | p | pr | [0.0,15.0]=volts. Error if voltage < value
QString RD_VoltageErrorThreshold(/*float data*/QString value)
{
    float temp;
    QString str = NULL;
    str+=AHS_ESC;
    str+=AHS_XCLAM;
    str+=AHS_d;

    temp=value.toFloat();
    if(temp<0 || temp>15)
    {
        qDebug()<<"<RD2 Recorder - Voltage Error Threshold> input data is not valid";
    }
    else
    {
        //QString result = QString::number( data,'g', 16 );
        //str+=result;
        str+=(value.toLatin1().toHex()).toUpper();
    }
    str+=AHS_E;
    return str; //return ascii hex string code
}
/*----------------------------------------------------------------------------------------*/

/*---Recorder Configuration-----------------------------------------------------------------*/

//Clear Page | Escape!p0E | p | p |

QString RD_ClearPage(void)
{
    QString str = NULL;
    str+=AHS_ESC;
    str+=AHS_XCLAM;
    str+=AHS_p;
    str+="30";
    str+=AHS_E;
    return str; //return ascii hex string code
}

QByteArray RD_FormatTraceData(QByteArray databuf,quint16 blankbit,quint8 trigbit)
{
    QByteArray data;
    data.append(0x1D);
    data.append(0x18);

    int i,j=0;
    for(i=0;i<24;i++)
    {
//        if(i==12)
//        {

//                test.append(databuf[i] );
//                   test.append(databuf[i+1] ) ;
//                   test.append(0x2D);

//        }
        if (blankbit<<(11-j) & 0x0800)
        {
            databuf[i]=databuf[i]|0x40;
        }
        data.append(databuf[i] );
               ++i;
               data.append(databuf[i]);

               ++j;

    }


    return data;
}
//Time Units | Escape!p#u | p | r | 0=seconds, 1=minutes, 2=hours  [ why??? U-->u ]
//Time Axis Scale | Escape!p#y | p | r | [0.5,100.0]= mm per time unit (repot) [ why??? Y-->y ]
//Sample Throughput | Escape!p#N | p | r | [1,12000]= samples per second (report)
QString RD_TimeUnits_TimeAxisScale_SampleThrouput(RD_TIME_UNITS timeunit, /*float data2*/QString timeaxisscale, /*quint16 data3*/QString samplethroughput)
{
    float temp;
    QString str = NULL;
    str+=AHS_ESC;
    str+=AHS_XCLAM;
    str+=AHS_p;
    switch(timeunit)
    {
    case SECONDS:
        str+=AHS_0; break;
    case MINUTES:
        str+=AHS_1; break;
    case HOURS:
        str+=AHS_2; break;
    default :
        qDebug()<<"<RD2 Recorder - Time Units> input data is not valid"; break;
    }
    str+=AHS_u;

    QString result;
    temp=timeaxisscale.toFloat();
    if(temp<0.5 || temp>100)
    {
        qDebug()<<"<RD2 Recorder - Time Axis Scale> input data is not valid";
    }
    else
    {
        //result = QString::number( data2,'g', 16 );
        //str+=result;
        str+=(timeaxisscale.toLatin1().toHex()).toUpper();
    }
    str+=AHS_y;

    temp=samplethroughput.toFloat();
    if(temp<1 || temp>12000)
    {
        qDebug()<<"<RD2 Recorder - Sample Throughput> input data is not valid";
    }
    else
    {
        //result = QString::number( data3, 16 );
        //str+=result;
        str+=(samplethroughput.toLatin1().toHex()).toUpper();
    }
    str+=AHS_N;

    return str; //return ascii hex string code
}
/*----------------------------------------------------------------------------------------*/

/*---Traces-----------------------------------------------------------------*/

//Set trace : Select Trace, Control Trace,Trace Offset,Trace Weight,Trace Scaling,Trace Sample Freuqency
//Select Trace           | Escape!t#z | p | r | [0,5]=trace ID  (why??? Z-->z)
//Control Trace          | Escape!t#c | p | r | BOOLEAN  (why??? C-->c)
//Control Offset         | Escape!t#o | p | r | [-16384,+16384]=waveform units  (why??? O-->o)
//Trace Weight           | Escape!t#w | p | r | 0=thin, 1=standard, 2=thick  (why??? W-->w)
//Trace Scaling          | Escape!t#s | p | r | [0.5,1000.0]= units per pixel  (why??? S-->s)
//Trace Sample Frequency | Escape!t#F | p | r | [1.0,500.0]=samples per time unit
QString RD_SetTrace(/*quint8*/QString seltrace, bool cntrltrace,/*qint16*/QString traceoffset,RD_TRACE_WEIGHT traceweight,/*float*/QString tracescaling,/*quint16*/QString tracesamplefrq )
{
    float temp;
    QString str = NULL;
    QString result=NULL;

    str+=AHS_ESC;
    str+=AHS_XCLAM;
    str+=AHS_t;
    temp=seltrace.toFloat();
    if(temp<0 || temp>100)
    {
        qDebug()<<"<RD2 Recorder - Select Trace> input data is not valid";
    }
    else
    {
        //result = QString::number( data1, 16 );
        //str+=result;
        str+=(seltrace.toLatin1().toHex()).toUpper();
    }
    str+=AHS_z;

    if(cntrltrace) str+=AHS_1; else str+=AHS_0;
    str+=AHS_c;

    temp=traceoffset.toFloat();
    if(temp<-16384 || temp>16384)
    {
        qDebug()<<"<RD2 Recorder - Control Offset> input data is not valid";
    }
    else
    {
        //result = QString::number( data3, 16 );
        //str+=result;
        str+=(traceoffset.toLatin1().toHex()).toUpper();
    }
    str+=AHS_o;

//    switch(traceweight)
//    {
//    case THIN:
//        str+=AHS_0; break;
//    case STANDARD:
//        str+=AHS_1; break;
//    case THICK:
//        str+=AHS_2; break;
//    default :
//        qDebug()<<"<RD2 Recorder - Trace Weight> input data is not valid"; break;
//    }
//    str+=AHS_w;

    temp=tracescaling.toFloat();
    if(temp<0.5 || temp>2000.0)
    {
        qDebug()<<"<RD2 Recorder - Trace Scaling> input data is not valid";
    }
    else
    {
        //result = QString::number( data5,'g', 16 );
        //str+=result;
        str+=(tracescaling.toLatin1().toHex()).toUpper();
    }
    str+=AHS_s;

    temp=tracesamplefrq.toFloat();
    if(temp<1.0 || temp>500.0)
    {
        qDebug()<<"<RD2 Recorder - Trace Sample Frequency> input data is not valid";
    }
    else
    {
        //result = QString::number( data6, 16 );
        //str+=result;
        str+=(tracesamplefrq.toLatin1().toHex()).toUpper();
    }
    str+=AHS_F;

    return str; //return ascii hex string code
}

/*----------------------------------------------------------------------------------------*/

/*---Text Elements  AND Recorder Mode Actions-----------------------------------------------------------------*/
//Cursor Positioning
//Y position | Escape*p#y | p | r | [0,383]=pixels absolute w/sign[-383,+383] pixels relative  (why??? Y-->y)
//X position | Escape*p#X | p | r | [0,2399]=pixels absolute w/sign[-2399,+2399] pixels relative

QString RD_CursorPosition(QString xpos,QString ypos )
{
    float temp;
    QString str = NULL;

    str+=AHS_ESC;
    str+=AHS_STAR;
    str+=AHS_p;

    temp=ypos.toFloat();


        str+=(ypos.toLatin1().toHex()).toUpper();

    str+=AHS_y;

    temp=xpos.toFloat();

        str+=(xpos.toLatin1().toHex()).toUpper();

    str+=AHS_X;
    return str; //return ascii hex string code
}


//Select Text Element | Escape!e#E | p | r | \
// 0=all FTEXT, [1,127]=VTEXT ID, [128,131]=Waveform TTEXT,[132,159]=reserved,[160,255]=TTEXT
QString RD_SelectTextElement(QString texttype)
{
    float temp;
    QString str = NULL;

    str+=AHS_ESC;
    str+=AHS_XCLAM;
    str+=AHS_e;

    temp=texttype.toFloat();
    if(temp<0 || temp>255)
    {
        qDebug()<<"<RD2 Recorder - Select Text Element> input data is not valid";
    }
    else
    {
        str+=(texttype.toLatin1().toHex()).toUpper();
    }
    str+=AHS_e;
    return str; //return ascii hex string code
}
//Define Text Element
//Y position | Escape!e#D | p | r | [1,255] bytes of data to follow
QString RD_DefineTextElement(QString cntstr,QString recstr )
{
    float temp;
    QString str = NULL;

    str+=AHS_ESC;
    str+=AHS_XCLAM;
    str+=AHS_e;

    temp=cntstr.toFloat();
    if(temp<0 || temp>255 || temp!=recstr.length())
    {
        qDebug()<<"<RD2 Recorder - Define Text Element> input data is not valid";
    }
    else
    {
        str+=(cntstr.toLatin1().toHex()).toUpper();
    }

    str+=AHS_D;

    str.append(recstr.toLatin1().toHex());
    return str; //return ascii hex string code
}

//Select AND Define Text Element
QString RD_SelectDefineTextElement(QString texttype,QString cntstr,QString recstr )
{
    float temp;
    QString str = NULL;

    str+=AHS_ESC;
    str+=AHS_XCLAM;
    str+=AHS_e;

    temp=texttype.toFloat();
    if(temp<0 || temp>255)
    {
        qDebug()<<"<RD2 Recorder - Select AND Define Text Element> input data is not valid";
    }
    else
    {
        str+=(texttype.toLatin1().toHex()).toUpper();
    }
    str+=AHS_e;


    temp=cntstr.toFloat();
    if(temp<0 || temp>255 || temp!=recstr.length())
    {
        qDebug()<<"<RD2 Recorder - Select AND Define Text Element> input data is not valid";
    }
    else
    {
        str+=(cntstr.toLatin1().toHex()).toUpper();
    }

    str+=AHS_D;

    str.append(recstr.toLatin1().toHex());
    return str; //return ascii hex string code
}


//TTEXT Vertical Position | Escape!r#v | p | r | ???????????????????? (why??? V-->v)
QString RD_TTEXTVerticalPosition(QString vertpos)
{
    float temp;
    QString str = NULL;

    str+=AHS_ESC;
    str+=AHS_XCLAM;
    str+=AHS_r;

    temp=vertpos.toFloat();
    if(temp<0 || temp>2000)
    {
        qDebug()<<"<RD2 Recorder - TTEXT Vertical Position> input data is not valid";
    }
    else
    {
        str+=(vertpos.toLatin1().toHex()).toUpper();
    }

    str+=AHS_V;

    return str; //return ascii hex string code
}
/*----------------------------------------------------------------------------------------*/

/*---Device Ccontrol-----------------------------------------------------------------*/
QString RD_Grid(QString position ,QString Select_Grid,QString Gride_Height, QString Gride_Hor_Line,QString Gride_Ver_Line,QString Gride_Hor_Dot,QString Gride_Ver_Dot,QString Grid_Darkness,QString Grid_Interior)
{
    QString str = NULL;

    str+=AHS_ESC;
    str+=AHS_STAR;
    str+=AHS_p;
    str+=(position.toLatin1().toHex()).toUpper();
    str+=AHS_Y;

    str+=AHS_ESC;
    str+=AHS_XCLAM;
    str+=AHS_h;
        str+=(Select_Grid.toLatin1().toHex()).toUpper();
    str+=AHS_g;


        str+=(Gride_Height.toLatin1().toHex()).toUpper();
    str+=AHS_h;


        str+=(Gride_Hor_Line.toLatin1().toHex()).toUpper();
    str+=AHS_m;


        str+=(Gride_Ver_Line.toLatin1().toHex()).toUpper();
    str+=AHS_v;


        str+=(Gride_Hor_Dot.toLatin1().toHex()).toUpper();
    str+=AHS_o;


        str+=(Gride_Ver_Dot.toLatin1().toHex()).toUpper();
    str+=AHS_p;


        str+=(Grid_Darkness.toLatin1().toHex()).toUpper();
    str+=AHS_t;


        str+=(Grid_Interior.toLatin1().toHex()).toUpper();
    str+=AHS_I;

  return str; //return ascii hex string code
}

//Start Recording | Escape!c#S | p | r | 0=real-time , 1=report
QString RD_StartRecording(RD_REC_STARTMODE mode )
{
    QString str = NULL;
    str+=AHS_ESC;
    str+=AHS_XCLAM;
    str+=AHS_c;
    switch(mode)
    {
    case REALTIME:
        str+=AHS_0; break;
    case REPORT:
        str+=AHS_1; break;
    default :
        qDebug()<<"<RD2 Recorder - Start Recording> input data is not valid"; break;
    }
    str+=AHS_S;

    return str; //return ascii hex string code
}
//Stop Recording | Escape!c#S | p | r | 0=immediate , 1=buffered , 2=end_of_page
QString RD_StopRecording(RD_REC_STOPMODE mode )
{
    QString str = NULL;
    str+=AHS_ESC;
    str+=AHS_XCLAM;
    str+=AHS_c;
    switch(mode)
    {
    case IMMEDIATE:
        str+=AHS_0; break;
    case BUFFERED:
        str+=AHS_1; break;
    case END_OF_PAGE:
        str+=AHS_2; break;
    default :
        qDebug()<<"<RD2 Recorder - Stop Recording> input data is not valid"; break;
    }
    str+=AHS_H;

    return str; //return ascii hex string code
}
QString RD_END_Recording(RD_REC_STOPMODE mode )
{
    QString str = NULL;
    str+=AHS_ESC;
    str+=AHS_XCLAM;
    str+=AHS_c;
    switch(mode)
    {
    case IMMEDIATE:
        str+=AHS_0; break;
    case BUFFERED:
        str+=AHS_1; break;
    case END_OF_PAGE:
        str+=AHS_2; break;
    default :
        qDebug()<<"<RD2 Recorder - Stop Recording> input data is not valid"; break;
    }
    str+=AHS_E;

    return str; //return ascii hex string code
}
QString RD_Reset( RD_RESET mode)
{
    QString str = NULL;
    str+=AHS_ESC;
    str+=AHS_XCLAM;
    str+=AHS_c;
    switch(mode)
    {
    case no_post:
        str+=AHS_0; break;
    case post:
        str+=AHS_1; break;

    default :
        qDebug()<<"<RD2 Recorder - Stop Recording> input data is not valid"; break;
    }
    str+=AHS_X;

    return str; //return ascii hex string code
}
QString RD_bitmap( quint8 mode)
{
    QString str = NULL;
    str+=AHS_ESC;
    str+=AHS_XCLAM;
    str+=AHS_c;

    switch(mode)
    {
    case 0:
        str+=AHS_0; break;
    case 1:
        str+=AHS_1; break;

    default :
        qDebug()<<"<RD2 Recorder - Stop Recording> input data is not valid"; break;
    }
    str+=AHS_b;

    return str; //return ascii hex string code
}


#endif // RD_MSG_H
