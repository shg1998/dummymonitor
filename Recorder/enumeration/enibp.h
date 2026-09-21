#ifndef ENIBP_H
#define ENIBP_H
#include <QObject>
namespace EnumNIBP
{
Q_NAMESPACE

struct NIBPConfig{
        int INTERVL;
        int INTERVLAUTOTIME;
        int INITIALPRESSURE;
        int PATIENTMODE;
};
struct NIBPResult{
        int MODULSTATUS;
        int MSGERROR;
        int SYS;
        int DIA;
        int MAP;
        int PR;
        QString NEXTTIME;
};

enum NIBP_INTERVL{
    NIBP_INTERVL_MANUAL=0,
    NIBP_INTERVL_AUTO,
    NIBP_INTERVL_NUM_SIZE
};

enum NIBP_MODULE_STATUS{
    NIBP_MODULE_STATUS_IN_SELF_TEST=0,
    NIBP_MODULE_STATUS_NO_ERROR_NOT_AUTOSTART,
    NIBP_MODULE_STATUS_ERROR,
    NIBP_MODULE_STATUS_WAKEUP_FROM_SLEEP=5,
    NIBP_MODULE_STATUS_NO_ERROR_AUTOSTART,
    NIBP_MODULE_STATUS_NUM_SIZE
};
enum NIBP_ERROR_MESSAGE{
    NIBP_ERROR_MESSAGE_N0_ERROR=0,
    NIBP_ERROR_MESSAGE_MODE_ERROR,
    NIBP_ERROR_MESSAGE_SELFTEST_FAILED,
    NIBP_ERROR_MESSAGE_LOOSE_CUFF=6,
    NIBP_ERROR_MESSAGE_AIR_LEAK,
    NIBP_ERROR_MESSAGE_AIR_PRESSURE_ERROR,
    NIBP_ERROR_MESSAGE_WEAK_SIGNAL,
    NIBP_ERROR_MESSAGE_RANGE_EXCEEDED,
    NIBP_ERROR_MESSAGE_EXCESSIVE_MOTION,
    NIBP_ERROR_MESSAGE_OVERPRESSURE,
    NIBP_ERROR_MESSAGE_SIGNAL_SATURATED,
    NIBP_ERROR_MESSAGE_PNEUMATIC_LEAK,
    NIBP_ERROR_MESSAGE_SYSTEM_FAILURE,
    NIBP_ERROR_MESSAGE_TIMEOUT=19,
    NIBP_ERROR_MESSAGE_USER_STOP,
    NIBP_ERROR_MESSAGE_NUM_SIZE
};
enum NIBP_UNIT{
    NIBP_UNIT_mmHg = 0,
    NIBP_UNIT_KPa,
    NIBP_UNIT_NUM_SIZE
};
enum NIBP_INITIALPRESSURE_NEO{
    NIBP_INITIALPRESSURE_NEO_60 = 0,
    NIBP_INITIALPRESSURE_NEO_80,
    NIBP_INITIALPRESSURE_NEO_100,
    NIBP_INITIALPRESSURE_NEO_120,
    NIBP_INITIALPRESSURE_NEO_NUM_SIZE
};
enum NIBP_INITIALPRESSURE_ADULT{
    NIBP_INITIALPRESSURE_ADULT_80 = 0,
    NIBP_INITIALPRESSURE_ADULT_100,
    NIBP_INITIALPRESSURE_ADULT_120,
    NIBP_INITIALPRESSURE_ADULT_140,
    NIBP_INITIALPRESSURE_ADULT_160,
    NIBP_INITIALPRESSURE_ADULT_180,
    NIBP_INITIALPRESSURE_ADULT_200,
    NIBP_INITIALPRESSURE_ADULT_220,
    NIBP_INITIALPRESSURE_ADULT_240,
    NIBP_INITIALPRESSURE_ADULT_NUM_SIZE
};
enum NIBP_DISPLAYFORMAT{
    NIBP_DISPLAYFORMAT_SYS_DIA_MEAN = 0,
    NIBP_DISPLAYFORMAT_MEAN_SYS_DIA,
    NIBP_DISPLAYFORMAT_MEAN,
    NIBP_DISPLAYFORMAT_NUM_SIZE
};
enum NIBP_TYPE{
    NIBP_TYPE_NO_ACTION = 0,
    NIBP_TYPE_RTCP,
    NIBP_TYPE_STATUSREPORT,
    NIBP_TYPE_NUM_SIZE
};
enum NIBP_COMMAND{
    NIBP_COMMAND_STOP = 0,
    NIBP_COMMAND_START,
    NIBP_COMMAND_VERSION,
    NIBP_COMMAND_CYCLE_MANUAL,
    NIBP_COMMAND_CYCLE_AUTO_1,
    NIBP_COMMAND_CYCLE_AUTO_2,
    NIBP_COMMAND_CYCLE_AUTO_3,
    NIBP_COMMAND_CYCLE_AUTO_4,
    NIBP_COMMAND_CYCLE_AUTO_5,
    NIBP_COMMAND_CYCLE_AUTO_10,
    NIBP_COMMAND_CYCLE_AUTO_15,
    NIBP_COMMAND_CYCLE_AUTO_30,
    NIBP_COMMAND_CYCLE_AUTO_60,
    NIBP_COMMAND_CYCLE_AUTO_90,
    NIBP_COMMAND_MANOMETER,
    NIBP_COMMAND_WATCHDOG,
    NIBP_COMMAND_RESET,
    NIBP_COMMAND_LEAKTEST,
    NIBP_COMMAND_REQUESTDATA,
    NIBP_COMMAND_NEO_INFLATION_100,
    NIBP_COMMAND_NEO_INFLATION_120,
    NIBP_COMMAND_ENTER_ADULT_140,
    NIBP_COMMAND_ADULT_INFLATION_160,
    NIBP_COMMAND_ADULT_INFLATION_180,
    NIBP_COMMAND_ENTER_ADULT_150,
    NIBP_COMMAND_ENTER_NEO_80,
    NIBP_COMMAND_RESERVE2,
    NIBP_COMMAND_STAT,
    NIBP_COMMAND_ADULT_INFLATION_80,
    NIBP_COMMAND_ADULT_INFLATION_100,
    NIBP_COMMAND_ADULT_INFLATION_120,
    NIBP_COMMAND_ADULT_INFLATION_140,
    NIBP_COMMAND_ADULT_INFLATION_160_,
    NIBP_COMMAND_ADULT_INFLATION_180_,
    NIBP_COMMAND_ADULT_INFLATION_200,
    NIBP_COMMAND_ADULT_INFLATION_220,
    NIBP_COMMAND_ADULT_INFLATION_240,
    NIBP_COMMAND_NEO_INFLATION_60,
    NIBP_COMMAND_NEO_INFLATION_80,
    NIBP_COMMAND_NEO_INFLATION_100_,
    NIBP_COMMAND_NEO_INFLATION_120_,
    NIBP_COMMAND_ENTER_MANUAL,
    NIBP_COMMAND_EXIT_MANUAL,
    NIBP_COMMAND_SLEEPMODE = 45,
    NIBP_COMMAND_VENIPUNCTURE_100,
    NIBP_COMMAND_VENIPUNCTURE_200,
    NIBP_COMMAND_VENIPUNCTURE_250,
    NIBP_COMMAND_SOFTWAREDOWNLOADREQUEST = 53,
    NIBP_COMMAND__NUM_SIZE
};
enum NIBP_STATE{
    NIBP_STATE_NO_ACTION = 0,
    NIBP_STATE_START,
    NIBP_STATE_STOP,
    NIBP_STATE_RESET,
    NIBP_STATE_STOPALL,
    NIBP_STATE_STAT,
    NIBP_STATE_VENIPUNCTURE,
    NIBP_STATE_VENIPUNCTURE_STOP,
    NIBP_STATE_NUM_SIZE
};
enum NIBP_STARTMODE{
    NIBP_STARTMODE_INTERVAL = 0,
    NIBP_STARTMODE_CLOCK,
    NIBP_STARTMODE_NUM_SIZE
};
enum NIBP_VENIPUNCTURE{
    NIBP_VENIPUNCTURE_100 = 0,
    NIBP_VENIPUNCTURE_200,
    NIBP_VENIPUNCTURE_250,
    NIBP_VENIPUNCTURE_NUM_SIZE
};
enum NIBP_INTERVAL_AUTO_TIME{
    NIBP_INTERVAL_AUTO_TIME_1_MIN = 0,
    NIBP_INTERVAL_AUTO_TIME_2_MIN,
    NIBP_INTERVAL_AUTO_TIME_3_MIN,
    NIBP_INTERVAL_AUTO_TIME_5_MIN,
    NIBP_INTERVAL_AUTO_TIME_10_MIN,
    NIBP_INTERVAL_AUTO_TIME_15_MIN,
    NIBP_INTERVAL_AUTO_TIME_20_MIN,
    NIBP_INTERVAL_AUTO_TIME_30_MIN,
    NIBP_INTERVAL_AUTO_TIME_45_MIN,
    NIBP_INTERVAL_AUTO_TIME_60_MIN,
    NIBP_INTERVAL_AUTO_TIME_90_MIN,
    NIBP_INTERVAL_AUTO_TIME_2_HR,
    NIBP_INTERVAL_AUTO_TIME_4_HR,
    NIBP_INTERVAL_AUTO_TIME_8_HR,
    NIBP_INTERVAL_AUTO_TIME_12_HR,
    NIBP_INTERVAL_AUTO_TIME_16_HR,
    NIBP_INTERVAL_AUTO_TIME_20_HR,
    NIBP_INTERVAL_AUTO_TIME_24_HR,
    NIBP_INTERVAL_AUTO_TIME_NUM_SIZE
};


enum NIBP_PARAM_NAME{
    NIBP_PARAM_SYS = 0,
    NIBP_PARAM_DIA,
    NIBP_PARAM_MAP,
    NIBP_PARAM_SYS_NUM_SIZE
};




Q_ENUM_NS(NIBP_INTERVL);
Q_ENUM_NS(NIBP_MODULE_STATUS);
Q_ENUM_NS(NIBP_ERROR_MESSAGE);
Q_ENUM_NS(NIBP_UNIT);
Q_ENUM_NS(NIBP_INITIALPRESSURE_NEO);
Q_ENUM_NS(NIBP_INITIALPRESSURE_ADULT);
Q_ENUM_NS(NIBP_DISPLAYFORMAT);
Q_ENUM_NS(NIBP_TYPE);
Q_ENUM_NS(NIBP_COMMAND);
Q_ENUM_NS(NIBP_STATE);
Q_ENUM_NS(NIBP_STARTMODE);
Q_ENUM_NS(NIBP_VENIPUNCTURE);
Q_ENUM_NS(NIBP_INTERVAL_AUTO_TIME);
Q_ENUM_NS(NIBP_PARAM_NAME);
}


//Reserved
//                               X
const unsigned char Command_0 []={0x58};

//Start measurement immediately 5, 6
//                               <STX>01;;D7<ETX>
const unsigned char Command_1 []={0x02,0x30,0x31,0x3B,0x3B,0x44,0x37,0x03};

//Version
//                               <STX>60;;DC<ETX>
const unsigned char Command_2 []={0x02,0x36,0x30,0x3B,0x3B,0x44,0x43,0x03};

//Terminate automatic cycle-mode (Enter manual mode)
//                               <STX>03;;D9<ETX>
const unsigned char Command_3 []={0x02,0x30,0x33,0x3B,0x3B,0x44,0x39,0x03};

//Set cycle-mode to 1 minute between measurements
//                               <STX>04;;DA<ETX>
const unsigned char Command_4 []={0x02,0x30,0x34,0x3B,0x3B,0x44,0x41,0x03};

//Set cycle-mode to 2 minutes between measurements
//                               <STX>05;;DB<ETX>
const unsigned char Command_5 []={0x02,0x30,0x35,0x3B,0x3B,0x44,0x42,0x03};

//Set cycle-mode to 3 minutes between measurements
//                               <STX>06;;DC<ETX>
const unsigned char Command_6 []={0x02,0x30,0x36,0x3B,0x3B,0x44,0x43,0x03};

//Set cycle-mode to 4 minutes between measurements
//                               <STX>07;;DD<ETX>
const unsigned char Command_7 []={0x02,0x30,0x37,0x3B,0x3B,0x44,0x44,0x03};

//Set cycle-mode to 5 minutes between measurements
//                               <STX>08;;DE<ETX>
const unsigned char Command_8 []={0x02,0x30,0x38,0x3B,0x3B,0x44,0x45,0x03};

//Set cycle-mode to 10 minutes between measurements
//                               <STX>09;;DF<ETX>
const unsigned char Command_9 []={0x02,0x30,0x39,0x3B,0x3B,0x44,0x46,0x03};

//Set cycle-mode to 15 minutes between measurements
//                               <STX>10;;D7<ETX>
const unsigned char Command_10[]={0x02,0x31,0x30,0x3B,0x3B,0x44,0x37,0x03};

//Set cycle-mode to 30 minutes between measurements
//                               <STX>11;;D8<ETX>
const unsigned char Command_11[]={0x02,0x31,0x31,0x3B,0x3B,0x44,0x38,0x03};

//Set cycle-mode to 60 minutes between measurements
//                               <STX>12;;D9<ETX>
const unsigned char Command_12[]={0x02,0x31,0x32,0x3B,0x3B,0x44,0x39,0x03};

//Set cycle-mode to 90 minutes between measurements
//                               <STX>13;;DA<ETX>
const unsigned char Command_13[]={0x02,0x31,0x33,0x3B,0x3B,0x44,0x41,0x03};

//Begin manometer mode (close valves and send RTCP) 1,5
//                               <STX>14;;DB<ETX>
const unsigned char Command_14[]={0x02,0x31,0x34,0x3B,0x3B,0x44,0x42,0x03};

//Begin watchdog check (causes reset if functioning)
//                               <STX>15;;DC<ETX>
const unsigned char Command_15[]={0x02,0x31,0x35,0x3B,0x3B,0x44,0x43,0x03};

//Reset module / Self test 3
//                               <STX>16;;DD<ETX>
const unsigned char Command_16[]={0x02,0x31,0x36,0x3B,0x3B,0x44,0x44,0x03};

//Pneumatic leak test (pressurize system to detect leaks) 5, 6
//                               <STX>17;;DE<ETX>
const unsigned char Command_17[]={0x02,0x31,0x37,0x3B,0x3B,0x44,0x45,0x03};

//Request data (respond with status report frame)
//                               <STX>18;;DF<ETX>
const unsigned char Command_18[]={0x02,0x31,0x38,0x3B,0x3B,0x44,0x46,0x03};

//Set initial inflation to 100 mmHg (neo only)2
//                               <STX>19;;E0<ETX>
const unsigned char Command_19[]={0x02,0x31,0x39,0x3B,0x3B,0x45,0x30,0x03};

//Set initial inflation to 120 mmHg (neo only)2
//                               <STX>20;;D8<ETX>
const unsigned char Command_20[]={0x02,0x32,0x30,0x3B,0x3B,0x44,0x38,0x03};

//Enter Adult mode with 140 mmHg initial inflation
//                               <STX>21;;D9<ETX>
const unsigned char Command_21[]={0x02,0x32,0x31,0x3B,0x3B,0x44,0x39,0x03};

//Set initial inflation to 160 mmHg (adult only)2
//                               <STX>22;;DA<ETX>
const unsigned char Command_22[]={0x02,0x32,0x32,0x3B,0x3B,0x44,0x41,0x03};

//Set initial inflation to 180 mmHg (adult only)2
//                               <STX>23;;DB<ETX>
const unsigned char Command_23[]={0x02,0x32,0x33,0x3B,0x3B,0x44,0x42,0x03};

//Enter Adult mode with 150 mmHg initial inflation
//                               <STX>24;;DC<ETX>
const unsigned char Command_24[]={0x02,0x33,0x34,0x3B,0x3B,0x44,0x43,0x03};
//Enter Neonate mode with 85 mmHg initial inflation
//                               <STX>25;;DD<ETX>
const unsigned char Command_25[]={0x02,0x32,0x35,0x3B,0x3B,0x44,0x44,0x03};

//Reserved
//                               <STX>26;;DE<ETX>
const unsigned char Command_26[]={0x02,0x32,0x36,0x3B,0x3B,0x44,0x45,0x03};

//Begin 5 minute duration STAT mode with 5 sec. pause
//                               <STX>27;;DF<ETX>
const unsigned char Command_27[]={0x02,0x32,0x37,0x3B,0x3B,0x44,0x46,0x03};

//Set initial inflation to 80 mmHg (adult only)2
//                               <STX>28;;E0<ETX>
const unsigned char Command_28[]={0x02,0x32,0x38,0x3B,0x3B,0x45,0x30,0x03};

//Set initial inflation to 100 mmHg (adult only)2
//                               <STX>29;;E1<ETX>
const unsigned char Command_29[]={0x02,0x32,0x39,0x3B,0x3B,0x45,0x31,0x03};

//Set initial inflation to 120 mmHg (adult only)2
//                               <STX>30;;D9<ETX>
const unsigned char Command_30[]={0x02,0x33,0x30,0x3B,0x3B,0x44,0x39,0x03};

//Set initial inflation to 140 mmHg (adult only)2
//                               <STX>31;;DA<ETX>
const unsigned char Command_31[]={0x02,0x33,0x31,0x3B,0x3B,0x44,0x41,0x03};

//Set initial inflation to 160 mmHg (adult only)2
//                               <STX>32;;DB<ETX>
const unsigned char Command_32[]={0x02,0x33,0x32,0x3B,0x3B,0x44,0x42,0x03};

//Set initial inflation to 180 mmHg (adult only)2
//                               <STX>33;;DC<ETX>
const unsigned char Command_33[]={0x02,0x33,0x33,0x3B,0x3B,0x44,0x43,0x03};

//Set initial inflation to 200 mmHg (adult only)2
//                               <STX>34;;DD<ETX>
const unsigned char Command_34[]={0x02,0x33,0x34,0x3B,0x3B,0x44,0x44,0x03};

//Set initial inflation to 220 mmHg (adult only)2
//                               <STX>35;;DE<ETX>
const unsigned char Command_35[]={0x02,0x33,0x35,0x3B,0x3B,0x44,0x45,0x03};

//Set initial inflation to 240 mmHg (adult only)2
//                               <STX>36;;DF<ETX>
const unsigned char Command_36[]={0x02,0x33,0x36,0x3B,0x3B,0x44,0x46,0x03};

//Set initial inflation to 60 mmHg (neo only)2
//                               <STX>37;;E0<ETX>
const unsigned char Command_37[]={0x02,0x33,0x37,0x3B,0x3B,0x45,0x30,0x03};

//Set initial inflation to 80 mmHg (neo only)2
//                               <STX>38;;E1<ETX>
const unsigned char Command_38[]={0x02,0x33,0x38,0x3B,0x3B,0x45,0x31,0x03};

//Set initial inflation to 100 mmHg (neo only)2
//                               <STX>39;;E2<ETX>
const unsigned char Command_39[]={0x02,0x33,0x39,0x3B,0x3B,0x45,0x32,0x03};

//Set initial inflation to 120 mmHg (neo only)2
//                               <STX>40;;DA<ETX>
const unsigned char Command_40[]={0x02,0x34,0x30,0x3B,0x3B,0x44,0x41,0x03};

//Manual                        <STX>66;;E2<ETX>
const unsigned char Command_41[]={0x02,0x36,0x36,0x3B,0x3B,0x45,0x32,0x03};
//Exit Manual                   <STX>67;;E3<ETX>
const unsigned char Command_42[]={0x02,0x36,0x37,0x3B,0x3B,0x45,0x33,0x03};

//Enter sleep mode1,4
//                               <STX>45;;DF<ETX>
const unsigned char Command_45[]={0x02,0x34,0x35,0x3B,0x3B,0x44,0x46,0x03};



//VENIPUNCTURE_100              <STX>72;;DF<ETX>
const unsigned char Command_46[]={0x02,0x37,0x32,0x3B,0x3B,0x44,0x46,0x03};
//VENIPUNCTURE_200              <STX>73;;E0<ETX>
const unsigned char Command_47[]={0x02,0x37,0x33,0x3B,0x3B,0x45,0x30,0x03};
//VENIPUNCTURE_250              <STX>74;;E1<ETX>
const unsigned char Command_48[]={0x02,0x37,0x34,0x3B,0x3B,0x45,0x31,0x03};

//Software download request 7
//                               <STX>53;;DF<ETX>
const unsigned char Command_53[]={0x02,0x35,0x33,0x3B,0x3B,0x44,0x46,0x03};




#endif // ENIBP_H
