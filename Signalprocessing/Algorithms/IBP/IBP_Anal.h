#ifndef _IBP_ANAL_H_
#define _IBP_ANAL_H_

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <memory.h>
#include <string.h>

#include "rep_ipcGlobal_merged.h"

typedef char Char;
typedef unsigned char Uchar;
typedef short int Int;
typedef short unsigned int Uint;
typedef int Word;
typedef unsigned int Uword;
typedef float Float;
typedef double Double;
typedef unsigned long int Lword;
typedef long int Lint;


////////////////   Pre detect    ////////////////
#define WholeWinPPV                  30  /// 10 sec new  + 20 sec overlap ==30    start of CALC PPV proccess  after 40 sec
#define NewWinPPV                    10  /// 10 sec new  + 20 sec overlap ==30
#define StartCalcPPV                 40  /// start of calc PPV proccess  after 40 sec
#define LBPPV                   250 /// maximum L:length of B:buffer that save the values of ppv parameters FOR calculation


#define IBP_SAMPLE_RATE	200	/* Sample rate in Hz. */
#define IBP_MS_PER_SAMPLE	( (Double) 1000/ (Double) IBP_SAMPLE_RATE)
#define IBP_MS10	((Int) (10/ IBP_MS_PER_SAMPLE + 0.5))
#define IBP_MS15	((Int) (15/IBP_MS_PER_SAMPLE + 0.5))
#define IBP_MS25	((Int) (25/IBP_MS_PER_SAMPLE + 0.5))
#define IBP_MS75	((Int) (75/IBP_MS_PER_SAMPLE + 0.5))
//#define IBP_MS95	((Int) (95/IBP_MS_PER_SAMPLE + 0.5))
//#define IBP_MS100	((Int) (100/IBP_MS_PER_SAMPLE + 0.5))
//#define IBP_MS125	((Int) (125/IBP_MS_PER_SAMPLE + 0.5))
//#define IBP_MS150	((Int) (150/IBP_MS_PER_SAMPLE + 0.5))
//#define IBP_MS160	((Int) (160/IBP_MS_PER_SAMPLE + 0.5))
//#define IBP_MS175	((Int) (175/IBP_MS_PER_SAMPLE + 0.5))
//#define IBP_MS195	((Int) (195/IBP_MS_PER_SAMPLE + 0.5))
//#define IBP_MS200	((Int) (200/IBP_MS_PER_SAMPLE + 0.5))
//#define IBP_MS220	((Int) (220/IBP_MS_PER_SAMPLE + 0.5))
#define IBP_MS240	((Int) (240/IBP_MS_PER_SAMPLE + 0.5))
#define IBP_MS250	((Int) (250/IBP_MS_PER_SAMPLE + 0.5))
#define IBP_MS300	((Int) (300/IBP_MS_PER_SAMPLE + 0.5))
#define IBP_MS360	((Int) (360/IBP_MS_PER_SAMPLE + 0.5))
//#define IBP_MS450	((Int) (450/IBP_MS_PER_SAMPLE + 0.5))
#define IBP_MS1000	IBP_SAMPLE_RATE
//#define IBP_MS1200	((Int) (1200/IBP_MS_PER_SAMPLE))
//#define IBP_MS1300	((Int) (1300/IBP_MS_PER_SAMPLE))
#define IBP_MS1400	((Int) (1400/IBP_MS_PER_SAMPLE))
//#define IBP_MS1500	((Int) (1500/IBP_MS_PER_SAMPLE))
//#define IBP_MS2000	((Int) (2000/IBP_MS_PER_SAMPLE))
#define IBP_MS2500	((Int) (2500/IBP_MS_PER_SAMPLE))
#define IBP_MS6000	((Int) (6000/IBP_MS_PER_SAMPLE))

//#define LPBUFFER_LGTH  IBP_MS20
//#define HPBUFFER_LGTH  IBP_MS10
//#define CNT_INI	       IBP_MS10
//#define	FILTER_DELAY   LPBUFFER_LGTH + HPBUFFER_LGTH + PRE_BLANK  // filter delays plus 250 ms blanking delay

#define LPBUFFER_LGTH_ART  IBP_MS25
#define HPBUFFER_LGTH_ART  IBP_MS15

#define LPBUFFER_LGTH_PAP  IBP_MS75
#define HPBUFFER_LGTH_PAP  IBP_MS15

#define CNT_INI	        IBP_MS10

#define PRE_BLANK	   IBP_MS240


#define	FILTER_DELAY_ART   LPBUFFER_LGTH_ART + HPBUFFER_LGTH_ART + PRE_BLANK  // filter delays plus 250 ms blanking delay
#define	FILTER_DELAY_PAP   LPBUFFER_LGTH_PAP + HPBUFFER_LGTH_PAP + PRE_BLANK  // filter delays plus 250 ms blanking delay

#define  Off   0
#define  On    1
#define  Data_Array_Length     4
#define  Signal_Buffer_Width   1000
#define  Cnt_Win10SecPPV       2000

#define  StepStatic           50
#define  StepCvp              50
#define  AverageCvp           600
//#define  StaticPressure       (Uword)(3*32.767)  // 3mmHg
#define  TimeStatic           600
#define  Data_HI	          20000
#define  Data_LO	          -20000
#define  ThersholdART         1 // 0.5 mmHg
#define  ThersholdPAP         1 // 0.5 mmHg
#define  THART                0.55;
#define  THPAP                0.60;

#define  AS_SCALE_HIGH		 810
#define  AS_SCALE_LOW		-810//-220
#define  AS_SCALE			 1620//AS_SCALE_HIGH - AS_SCALE_LOW

#define	LP_22Hz                      0
#define	LP_16Hz                      1
#define	LP_8Hz                       2
#define Zero_Offset_Init             32767

///***********************
struct PARMETR_OUTPUT
{
    Uint	ZCS_FD_Before_Notch;
    Uint    ZCS_FD_After_Notch;
    Uint    ZCS_FD_Med_After_Notch;
    Uint	Fdatum_After_Hp_Lp;
    Uint    ZCS_FD_Only_Notch;
    Int     Semi_Raw_Sig;
    Uint    SC2;
    Char    IsInit_Flag;

};
//IIR Filter
typedef struct {
    Int		a1;	/* coeff for output delayed one sample*/
    Int		a2;	/* coeff for output delayed two samples*/
    Int		b0;	/* coeff for current sample input */
    Int		b1;	/* coeff for input delayed one sample */
    Int		b2;	/* coeff for input delayed two samples */
    Uint	x_n1;	/* input delayed one sample */
    Uint	x_n2;	/* input delayed two samples */
    Word	y_n1;	/* output delayed one sample */
    Word	y_n2;	/* output delated two samples */

} FILT_IIR2_STRUCT;

typedef struct {
    Int		a1;	/* coeff for output delayed one sample*/
    Int		b0;	/* coeff for current sample input */
    Int		b1;	/* coeff for input delayed one sample */
    Int	    x_n1;	/* input delayed one sample */
    Word	y_n1;	/* output delayed one sample */
} FILT_IIR_STRUCT;


typedef struct {
    Uint Buff[4];
    Char Cnt;
} FILT_NOTCH_STRUCT;


#define IIR_SCALE_FACTOR	11
#define IIR_MASK			2047
//

#define Sig_MEDIAN_FILTER_ORDER	    8
#define Param_MEDIAN_FILTER_ORDER	8
#define	BURST_THRESHOLD             2000

struct Ibp_Analysis_Struct
{
    Uchar Data_16 : 1;
    Uchar BeatSet : 1; // Once is set in IBP_Anal but never is reset or initialized!

    Uchar Flag_CalcPPV : 1; //nm defined  nm:neda mahmudi
    Uchar Flag_DisCathAlarm : 1;//nm defined  nm
    Uchar Flag_PPVON : 1;//   =1 : calc ppv nm defined IF this flag becomes 1 by highlevel

    // Analysis Stucture
    Uint	Raw_Signal;//input
    Uint	Raw_Signal_Med;//input after median filter
    Uint	Zero_Offset;

    Lint	Calib_Adjust_Pressure;
    Lint	Scale_High, Scale_Low, Scale_Value;
    Lint	Real_Pressure;

    Int		Systolic;
    Int		Diastolic;
    Int		SystolicP;// beat to beat sys for calc ppv
    Int		DiastolicP;//beat to beat dias for calc ppv
    Int		Mean;
    Int		RToR;//for static or cvp type pressure it is set to -1
    //Int     PPV_Method3;   // ((PPmax-PPmin)/(PPmax+PPmin))/2*100
    //Int     PPV_Method5;   // (sigma|PP(i)-mean(pp)|)/mean(pp)*100
    Int     PPV_Methodpicco;//picco method
    Uchar	Scaled_Signal;//,Pulse;
    //Flag  0x01: No sensor|0x04:Out of scale|0x08 search|0x10: Static Pressure| 0x12: ART Cath Disconnected
    Uchar	Cmnd, Zero_Message, Calib_Message, Flag, IsAlwaysAutoScale;
    Uchar	Label, Filter;

    Float	Calib_Coeff;
};

// External Structure
struct Ibp_Flag_Struct
{
    Uword	No_Sensor : 1;
    Uword	Pulse_Rate_Off : 1;
    Uword	Pulse_Zero_Rate : 1;
    Uword	Defect : 1;
};

struct Ibp_Data_Array_Parameters
{
    Uint	Systole;
    Uint	Diastole;
    Uint	Mean;
};

struct PPV_Data_Array_Parameters  //nm defined
{
    Int 	ArrSysPP;
    Int 	ArrDiasPP;
    Int 	ArrPP;
    Uint	Sys_Sample;

};




struct Zero_Calib_Scale_Struct
{
    Uint	Zero_Min;
    Uint	Zero_Max;
    Uint	Zero_Counter;
    Uint	Zero_Counter_Time_Out;
    Uint	Calib_Min;
    Uint	Calib_Max;
    Uint	Calib_Counter;
    Uint	Calib_Time_Out_Counter;
    Uint	Counter_Sensor_Off;
    Uint	Counter_Out_Of_Scale;
    Uint	FD;//Z_C_S.FD gained by Raw_Signal for display only
    Uint	FD_Med;//Z_C_S.FD_Med gained by Raw_Signal_Med

    Lint	Zero_Sum;
    Lint	Calib_Sum;

    Uchar	Counter_Sensor_On;
};

struct ParametersStructure
{
    Uword    FirstFlag : 1;
    Uword    UpdateParam : 1;
    Uword    StaticPreRet : 1;

    //////////////////////////////////////
    Uword    StaticFlag : 1;
    Uword    NoiseFlag : 1;

    ////////////////////////////////////
    Uint    Buffer[Signal_Buffer_Width];
    Uint    BufferIndex; //address of last written data in Buffer
    Lword   CountDisconn;//5 second counter  for showing disconnection alarm
    Uchar   StartPulse;//for active disconnection alarm after being ststic

    Uint    S0Index;
    Uint	S1Index;
    Uint    S0IndexPPV;
    Uint	S1IndexPPV;
    Uint	SegmentPPV;
    Uint    CntPP10Sec;
    Uint    WinSec10;
    Lword   CntWinSec10;
    Uint    Index1P;
    Uint    Index2P;
    Uint    Index3P;
    Uint    Index4P;
    Int     BuffSys[LBPPV];//  [150]
    Int     BuffDias[LBPPV];
    Int     BuffPP[LBPPV];
    Lword   BuffSampPP[LBPPV];


    //Lint    DelaySamp;






    Uint	Segment;
    //Uint    DownSampledMax; //mashayekhi removed
    Uint	MeanStatic;
    Uint	PeakSysDelay;

    Uchar   ArrIndexPP;   //nm defined
    Lword   CountPPVwin;  //nm defined
    Lword   First_Win;    //nm defined
    Lword   PPV_Calc_Tim;// nm defined
    Lint    LenOfWinPP;// nm defined



    Uchar   ArrayIndex;
    Uchar   Med_ArrayIndex;
    Uchar	ArrayIndexTemp;
    Uchar   DownSampledBuffIndex;
    Uchar   StaticPreCnt;
    Uchar   ResetCount;
    Uchar	Counter;
    Uchar	SerachMsgCnt;
    Uchar	NuchFilterCnt[2];

    Int		Det_Thresh;
    Int		SpkCnt;
    Int		Det_Thresh_Ret;
    Int		SysBuf[8];
    Int		RrBuf[8];
    Int		ResetBuff[8];
    Int		RrMedian;
    Int		SbPeak;
    Int		InitMax;
    Int		Dias;
    Int		TempPeak;
    Int		Max; // is used to determine peaks in peak function
    Int		LastDatum;
    Int		Count;
    Int		SbLoc;
    Int		SbCount;
    Int		InitBlank;
    Int		PreBlankCnt;
    Int		DelayTemp;
    Int		DelayBack;
    Int		CounterT;
    Int		ThPeak;
    Int		rrcount;
    Int		CntOmit;
    Int		FlagHR;
    Int		Ibp_Hr_Array[8];
    Int		ThPeak1;
    Word	BuffHp[3];
    Word    BuffHpAs[3];

    Float	TH;
    Uint    MedianFilterBuff[Sig_MEDIAN_FILTER_ORDER];//buffer for median of raw_signal
    //------ Pulse Rate
    ///////////////////////////////


        //Lword   PPV_Calc_Tim;// nm defined
        //Lint    LenOfWinPP;// nm defined
        //Lword   cnt;// nm changed type of cnt
        //Lint	  time;

    ////////////////////////////////
};

class  Ibp_Analysis
{
public:
    Ibp_Analysis(void);
    struct Ibp_Analysis_Struct  Data_Store;
    struct PARMETR_OUTPUT O_Param;///////////////////////////////////////// simulator outputs
    Float pressureSignalMmHg = 1.0e6f;
    //struct Ibp_Flag_Struct      Flag_Ext;
    void   Main(void);
    void Init_Para(void);
    Uchar PrivFilt;

    // create object because Alvand monitor uses REPLICA protocol
    RepPatientSetting   IBPPatientSetting;
    RepDeviceSetting    IBPDeviceSetting ;
    RepIbp              IBPData ;
    RepIbpSetting       IBPSetting;
    RepIbpSignalResult  IBPSignalResult;
    RepIbpParamResult   IBPParamResult;

    Int                 ibpChannel; //for debug

protected:
    struct ParametersStructure  IBP_Alg_Obj;
    char IsInit;

    FILT_IIR2_STRUCT IIR_LP_40Hz, IIR_LP_40Hz_2;
    FILT_IIR2_STRUCT IIR_LP_20Hz, IIR_LP_20Hz_2;
    FILT_IIR2_STRUCT IIR_LP_8Hz, IIR_LP_8Hz_2;
    FILT_IIR2_STRUCT IIR_LP_10Hz;
    FILT_IIR2_STRUCT IIR_LP_5Hz;
    FILT_IIR_STRUCT  IIR_HP_05Hz;
    FILT_NOTCH_STRUCT NOTCH, NOTCH_2;

    void init_iir2_filter(FILT_IIR2_STRUCT*, Int, Int, Int, Int, Int, Uint);
    void init_iir_filter(FILT_IIR_STRUCT*, Int, Int, Int, Int);
    Uint iir2_filter(FILT_IIR2_STRUCT*, Uint, Uchar);
    Int  iir_filter(FILT_IIR_STRUCT*, Int, Uchar);
    Uint Notchfilt50(FILT_NOTCH_STRUCT*, Uint);

    Uint   NO_SENSOR;
    Uint   ThrRsh;
    Float  Data_16_Cof;
    Int    WeightSum;
    Int    Weight[Data_Array_Length];
    Int    Ascnt;
    Int    AsMax;
    Int    AsMin;
    Int    AsScale_Low;
    Int    AsScale_High;
    Float  AsStep;

    //** The Following was added by shalbaf
    struct Ibp_Data_Array_Parameters	Ibp_Data_Array[Data_Array_Length];
    struct Ibp_Data_Array_Parameters	IbpTempDataArray[Data_Array_Length];
    struct Zero_Calib_Scale_Struct		Z_C_S;
    struct Ibp_Data_Array_Parameters	Ibp_Data_Array_PPV[Data_Array_Length];  // nm defined
    struct Ibp_Data_Array_Parameters	Ibp_Med_Data_Array[8];                  //,Med_Mean_Data    // nm defined
    struct PPV_Data_Array_Parameters    PPV_Calc_Data_Array[60];                // nm defined


    void   Zero_End(void);
    void   Calib_End(void);
    void   Ibp_Calib(void);
    void   Ibp_Zero(void);
    void   Signal_Process(void);
    void   Auto_Scale(void);
    void   Detect_Beat_Calculate_Pressure(void);
    //void   WeightAlgorithm(void);
    void   Calc_Output_Param(void); //new

    Uchar  StaticPre(void);

    Int    Beat_Detect(Int datum, Uchar init);
    Int    Median(Int* array, Int datnum);
    Int    Mean(Int* array, Int datnum);
    Int    Peak(Int datum, Uchar init);
    Int    SYSFilter(Int datum, Uchar init);
    Int    HpFilter(Int datum, Uchar init);
    Int    HpFilterAs(Int datum, Uchar init);
    Uint   Sig_MedianFilter(Uint data, Uchar order, Uint* Buff);
    Word   Param_MedianFilter(Uint* Param_array, Uchar Med_Order);
    void   SysDias_BeatToBeat(void);
    //Int  Calc_PPV_Method3(Int *PulsePressure ,Uchar LenArrPP);
    //Int  Calc_PPV_Method5(Int *PulsePressure ,Uchar LenArrPP);
    Int  Calc_PPV_Methodpicco(Int* PulsePressure, Uchar LenArrPP);
};

#endif
