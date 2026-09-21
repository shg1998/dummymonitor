#ifndef RECORDER_H
#define RECORDER_H


#include "ModuleData.h"
#include <QDebug>
#include <QFile>
#include <QObject>
#include <QVector>
#include "gen.h"
//#include "dialog.h"

#include<QProcess>
#include <QTimer>

#include <QString>
#include<QtSerialPort/QSerialPort>
#include<QtSerialPort/QtSerialPort>
#include<QtSerialPort/QSerialPortInfo>
#include <qdateconvertor.h>

//offset 6 CHANNEL
#define   I_OFFSET_6 "686"
#define  II_OFFSET_6 "566"
#define III_OFFSET_6 "446"
#define AVR_OFFSET_6 "326"
#define AVL_OFFSET_6 "206"
#define AVF_OFFSET_6 "86"
#define  V1_OFFSET_6 "686"
#define  V2_OFFSET_6 "566"
#define  V3_OFFSET_6 "446"
#define  V4_OFFSET_6 "326"
#define  V5_OFFSET_6 "206"
#define  V6_OFFSET_6 "86"
#define  SYNC_OFFSET 600

#define  Glasgow_Fail_Value     -32768

#define  PC 0
#define  BOARD 1
#if QT_VERSION == 0x040801
#define RECORDER_DEVICE PC
#else
#define RECORDER_DEVICE BOARD
#endif


//offset 3 CHANNEL
//#define   I_OFFSET_3 "690"
//#define  II_OFFSET_3 "414"
//#define III_OFFSET_3 "138"
//#define AVR_OFFSET_3 "690"
//#define AVL_OFFSET_3 "414"
//#define AVF_OFFSET_3 "138"
//#define  V1_OFFSET_3 "690"
//#define  V2_OFFSET_3 "414"
//#define  V3_OFFSET_3 "138"
//#define  V4_OFFSET_3 "690"
//#define  V5_OFFSET_3 "414"
//#define  V6_OFFSET_3 "138"
////offset 3+1 CHANNEL
//#define   I_OFFSET_3_1 "725"
//#define  II_OFFSET_3_1 "518"
//#define III_OFFSET_3_1 "311"
//#define AVR_OFFSET_3_1 "725"
//#define AVL_OFFSET_3_1 "518"
//#define AVF_OFFSET_3_1 "311"
//#define  V1_OFFSET_3_1 "725"
//#define  V2_OFFSET_3_1 "518"
//#define  V3_OFFSET_3_1 "311"
//#define  V4_OFFSET_3_1 "725"
//#define  V5_OFFSET_3_1 "518"
//#define  V6_OFFSET_3_1 "311"
//#define  Pluse_OFFSET_3 "104"

//offset 1+1 CHANNEL
#define   OFFSET_1_1 "623"
#define  Pluse_OFFSET_1 "207"

#define speed62_space_length  800
#define speed125_space_length 500
#define speed250_space_length 250
#define speed500_space_length 150



#define Paper_Width 1600
#define MIN_SPACE 24
//#define MAX_SPACE 300
#define Center_Annotation 10
#define Head_Paper_Offset 32    //(216-210)*8/2



enum STATE_REC
{
    RECORDING=0,
    REC_STANDBY,
    REC_ISEND,
    REC_ISSTART,

};
enum STATE_measurement
{
    error=0,
    detail,
   global,

};
struct header_prints {

    QString date;
    QString time;
    QString rec_type;
    QString heart_rate;
    QString name;
    QString patient_id;
    QString gender;
    QString weight;
    QString weightUNIT;
    QString height;
    QString heightUNIT;
    QString blood_type;
    QString age;
    QString ageUNIT;
    QString gain;
    QString filterdrift;
    QString filterEMG;
    QString filterHUM;
    QString filterlowpass;
    QString hospital_ward;
    QString speed;
    QString physician_name;
    QString rec_time;
    QString rhythm_time;
    QString rhythm_lead_1;
    QString rhythm_lead_2;
    QString rhythm_lead_3;
    QString lead_mode;
    QString rec_mod;
    QString empty;
    QString company;
    QString version;
    QString rec_status;
    QString Pace;
    QString Demo;
    QString Power;
     QString Dash;
     QString Measurment;
     QString rec_model;
QString PACS;
QString save;
};
struct measurment_ST {
    QString header_1;
    QString degrees_P;
    QString degrees_QRS;
    QString degrees_T;
    QString header_2;
    QString unit;

    QString P[ECG_LEAD_NUM_SIZE] ;
    QString QRS[ECG_LEAD_NUM_SIZE] ;
    QString PR[ECG_LEAD_NUM_SIZE] ;
    QString QT[ECG_LEAD_NUM_SIZE] ;
    QString QTc[ECG_LEAD_NUM_SIZE] ;
    QString ST[ECG_LEAD_NUM_SIZE] ;
    QString ST_mid[ECG_LEAD_NUM_SIZE] ;
    QString ST_slope[ECG_LEAD_NUM_SIZE] ;

    QString P_Amp[ECG_LEAD_NUM_SIZE] ;
    QString P_Pos_Amp[ECG_LEAD_NUM_SIZE] ;
    QString P_Neg_Amp[ECG_LEAD_NUM_SIZE] ;
    QString Q_Amp[ECG_LEAD_NUM_SIZE] ;
    QString R_Amp[ECG_LEAD_NUM_SIZE] ;
    QString S_Amp[ECG_LEAD_NUM_SIZE] ;
    QString P2P_Amp[ECG_LEAD_NUM_SIZE] ;
    QString T_Amp[ECG_LEAD_NUM_SIZE] ;
    QString T_Pos_Amp[ECG_LEAD_NUM_SIZE] ;
    QString T_Neg_Amp[ECG_LEAD_NUM_SIZE] ;
    QString R1_Amp[ECG_LEAD_NUM_SIZE] ;
    QString S1_Amp[ECG_LEAD_NUM_SIZE] ;

    QString P_Area[ECG_LEAD_NUM_SIZE] ;
    QString QRS_Area[ECG_LEAD_NUM_SIZE] ;
    QString T_Area[ECG_LEAD_NUM_SIZE] ;

    QString Q_Dur[ECG_LEAD_NUM_SIZE] ;
    QString R_Dur[ECG_LEAD_NUM_SIZE] ;
    QString S_Dur[ECG_LEAD_NUM_SIZE] ;
    QString R1_Dur[ECG_LEAD_NUM_SIZE] ;
    QString S1_Dur[ECG_LEAD_NUM_SIZE] ;
    QString ST_Dur[ECG_LEAD_NUM_SIZE] ;
    QString T_Dur[ECG_LEAD_NUM_SIZE] ;

    QString P_Global ;
    QString QRS_Global ;
    QString PR_Global ;
    QString QT_Global ;
    QString QTc_Global ;
    QString RR_Global ;
    QString ST_Global ;
    QString T_Global ;

    QString HeartRate ;

    QString PAxis ;
    QString QRSAxis ;
    QString TAxis ;
    QString STAxis ;

    QString header_interpretation;
    QString line1_interpretation;
    QString line2_interpretation;
    QString line3_interpretation;
    QString line4_interpretation;
    QString line5_interpretation;
    QString line6_interpretation;
    QString line7_interpretation;
    QString line8_interpretation;
    QString line9_interpretation;
    QString line10_interpretation;
    QString line11_interpretation;
    QString line12_interpretation;

    QString Daash;

    QString HUM_5060 ;
};
class Recorder : public QObject
{
    Q_OBJECT
public:
    Recorder();
   ~Recorder();


signals:
    void sendData(RecOutData);
public slots:
    void getData(RecInData In);
    void Timer_Data_Log_real_timeout();
    void Timer_Draw_real_timeout();
    void RhythmDelay_timeout();
    void send_group_Timer_timeout();
    void send_group_change_timeout();
    void measurment_delay_timeout();
    void send_msg_end_measur_timeout();
    void _delay_without_header_timeout();
    void delay_timeout();
    void ReadyReadStatus();
    void _delay_for_reset_timeout();
    void Timer_checklead_timeout();
    void  _delay_realse_recorder_timeout();
    void _delay_record_measurment_timeout();
    void _delay_manual_timeout();
    void send_msg_end_timeout();
    void _delay_line_feed_timeout();
    void writetoFile(const QByteArray &data);
private:
   // RecOutData  _DataOut;
    //RecInData   _DataIn;
    RecInData   _InData;
    RecOutData  _OutData;
    QString choose_mode;
    quint8 ReferenceLead[3];
    quint8 TimeRhythm;
    QString I_OFFSET;
    QString II_OFFSET;
    QString III_OFFSET;
    QString AVR_OFFSET;
    QString AVL_OFFSET;
    QString AVF_OFFSET;
    QString V1_OFFSET;
    QString V2_OFFSET;
    QString V3_OFFSET;
    QString V4_OFFSET;
    QString V5_OFFSET;
    QString V6_OFFSET;
    QString Pluse_OFFSET;
    QString Pluse1_OFFSET;
    QString Pluse2_OFFSET;
    QString rec_version;
    QString rec_msg;

    QString I_OFFSET_Annotation;
    QString II_OFFSET_Annotation;
    QString III_OFFSET_Annotation;
    QString AVR_OFFSET_Annotation;
    QString AVL_OFFSET_Annotation;
    QString AVF_OFFSET_Annotation;
    QString V1_OFFSET_Annotation;
    QString V2_OFFSET_Annotation;
    QString V3_OFFSET_Annotation;
    QString V4_OFFSET_Annotation;
    QString V5_OFFSET_Annotation;
    QString V6_OFFSET_Annotation;
    QString Pluse_OFFSET_Annotation;
     QString Pluse1_OFFSET_Annotation;
      QString Pluse2_OFFSET_Annotation;


    ECG_SIG_TYPE MAXSubtractionMIN[ECG_LEAD_NUM_SIZE];
    ECG_SIG_TYPE ScaledMAXSubtractionMIN[12];
    ECG_SIG_TYPE Plus_Lead_ScaledMAXSubtractionMIN[3];
       //QString Average[ECG_LEAD_NUM_SIZE];
      // QVector<QString> Average;
    bool NegativePace[ECG_LEAD_NUM_SIZE];
    bool log_start;
    bool Automode;
    bool Review_mode;
    bool measurment_status;
    bool REC_CALIB;
    bool mesurment_flag;
    bool Door_Error_status;
    QByteArray data_rec;
    quint8 delay_fo_end;
    quint32 con;
    quint32 con_start;
    quint32 size;
    quint32 size_with_header;
    quint8 RecTime;
   quint8 line;
   quint8 stop_key_rec;
    QByteArray data_unic_sync;
    qint8 send_group_state;
    quint8 change_group;
    qint8 start_recording;
    qint8 state_lead;
    QByteArray RythmLead[3];
    RecInData Data;
    QVector<qint16> buffer_rhythm[3];
    QVector<ECG_DATA_TYPE> /*RealLeadsBuff*/buffer_sync[ECG_LEAD_NUM_SIZE];
    QByteArray buffer_rhythm_by_lead[12];
    quint8 measurment_status_delay;
    quint32 RythmLead_index;
    QSerialPort _PortRecorder;
    qint8 first;
    qint8 rec_speed_int;
    qint8 Group_LEAD_draw;
    quint32 index_sync[ECG_LEAD_NUM_SIZE];
    quint8 rec_time_draw;
    quint8 start_recc;
    QString rec_speed;
    QTimer _delay;
    QTimer _delay_without_header;
    QTimer send_group_Timer;
    QTimer send_group_change;
    QTimer Timer_Draw_real;
    QTimer Timer_checklead;
    QTimer Timer_Data_Log_real;
    QTimer _RhythmDelay;
    QTimer measurment_delay;
    QTimer _delay_for_reset;
    QTimer   _delay_realse_recorder;
    QTimer _delay_manual;
    QTimer _delay_record_measurment;
    QTimer _delay_PortRecorder;
    QTimer send_msg_end;
    QTimer send_msg_end_measur;
    QTimer _delay_line_feed;
    QFile file;
    QFile file1;
    QProcess QProcess1;
    qint16 valid_data[13];
    qint16 valid_data_refrence;
    quint32 space;
    quint32 space_length;
    quint8 namefile;

    void sendisend();
    void sendisrecording();
    void sendisRecTrace();
    void sendCountRec();
    void Start_calib();
    void REC_Test();
    void space_speed12();
    void Start_Rec();
    void OFFSET_SET();
    void line_feed();
    void Annotation(char Number_LEAD,char Group_LEAD, char Pluse_Lead );
    void  Type_CheckLead();
    void SendGroup(char Number_LEAD ,char Group_LEAD);
    void data_log_Real();
    //void data_log_Sync();
    void RHYTHM_Review();
    void Review();
    void manual();
    void initData();
    void sendData();
    void rhythm();
    void Header_maker();
    QDateConvertor ConvertDate;
    QByteArray space_Qbyte(char mm);
    QString space_Qstring(char mm, bool Return);
    QByteArray print_info();
    void print_info1();
    QByteArray print_measurement();
    QByteArray mV_print(float gain);
    qint16 REC_State;
    //quint32 counter_recorder;
    void printHeader();
    QFile  _FileDataIn;

};

#endif // RECORDER_H
