//Label // 0 = IBP , 1 = ART , 2 = PAP , 3 = CVP , 4 = LAP , 5 = RAP , 6 = LVP , 7 = RVP

#include "IBP_Anal.h"

#define  MEMMOVELEN    (size_t)7*sizeof(Int)

//***************************************
//Main(Body of the IBP Calculating Software)
//***************************************
Ibp_Analysis::Ibp_Analysis(void)
{
    IsInit = 1;
}

//----------------------------------------------------------------------------------------//
//									 Ibp_Analysis::Main
//----------------------------------------------------------------------------------------//
void  Ibp_Analysis::Main(void)  // refer to class
{
    if (IsInit)
    {
        Init_Para();
        IsInit = 0;
    }
    if (Data_Store.Data_16)
    {   // 16 Bit Data Input
        Data_16_Cof = (Float)32.767;
        NO_SENSOR = 65400;
    }
    else
    {   // 12 Bit Data Input
        Data_16_Cof = 4.0;
        NO_SENSOR = 4080;
    }
    O_Param.IsInit_Flag = IsInit;
    ///// 2 output direction:  one for display with Raw_Signal(Z_C_S.FD) & one for all other goals such as finding output parameters with Raw_Signal_Med(after median8)(Z_C_S.FD_Med)
    Data_Store.Raw_Signal_Med = Sig_MedianFilter(Data_Store.Raw_Signal, Sig_MEDIAN_FILTER_ORDER, IBP_Alg_Obj.MedianFilterBuff);
    if (Data_Store.Raw_Signal_Med >= NO_SENSOR)
    {
        Data_Store.Systolic = Data_Store.Diastolic = Data_Store.Mean = 9999;
        //	   Data_Store.Pulse=255;
        Data_Store.RToR = 9999;
        IBP_Alg_Obj.FirstFlag = On;
    }
    Signal_Process();

    if (Data_Store.Cmnd & 0x01)
    {
        Data_Store.Zero_Message |= 0x20; // Zero Wait
        Ibp_Zero();
        Data_Store.Systolic = Data_Store.Diastolic = 9999;
        // Pulse Rate
        Data_Store.RToR = -1;
        //IBP_Alg_Obj.StartPulse=0;//stop pulse// clear flag of disconnection until pulse rate start

        //Data_Store.Pulse=255;
    }
    else if (Data_Store.Cmnd & 0x02)
    {
        Data_Store.Calib_Message |= 0x10;
        Ibp_Calib();
        Data_Store.Systolic = Data_Store.Diastolic = 9999;
        //Data_Store.Pulse=255;
        // Pulse Rate
        Data_Store.RToR = -1;
    }
    //	IBP_Alg_Obj.DownSampledBuffIndex%=2;
    //if((Data_Store.Raw_Signal<NO_SENSOR))//&&(IBP_Alg_Obj.DownSampledBuffIndex==1))
    if ((Data_Store.Raw_Signal_Med < NO_SENSOR)) //nm add
    {
        //	 IBP_Alg_Obj.DownSampledMax=(Uint)(((Lint)IBP_Alg_Obj.DownSampledMax+Z_C_S.FD)/2);

        //IBP_Alg_Obj.DownSampledMax=(Uint)Z_C_S.FD;

        //if(Z_C_S.FD<NO_SENSOR)
        if (Z_C_S.FD_Med < NO_SENSOR)//nm add
        {
            Detect_Beat_Calculate_Pressure();
        }
    }
    //	IBP_Alg_Obj.DownSampledMax=Z_C_S.FD;

    if (Data_Store.Cmnd & 0x04)
    {
        Auto_Scale();
    }
    //	IBP_Alg_Obj.DownSampledBuffIndex++;
}
//----------------------------------------------------------------------------------------//
//							Ibp_Analysis::Init_Para(void)
//----------------------------------------------------------------------------------------//
void Ibp_Analysis::Init_Para(void)
{
    /////////////// Gholami
    Uchar i;
    Uchar t;

    //| 0 | 0 | 0 | Static Pre | Search | Out Scale | 0 | Sensor Off
    Data_Store.Flag = 0;
    Data_Store.Calib_Message = 0;
    Data_Store.Zero_Message = 0;
    Data_Store.Systolic = 9999;
    Data_Store.Diastolic = 9999;
    Data_Store.Mean = 9999;
    Data_Store.RToR = 9999;


    ///////////////  Veysi
    Z_C_S.Zero_Counter_Time_Out = 0;
    Z_C_S.Zero_Sum = 0;
    Z_C_S.Zero_Counter = 0;
    Z_C_S.Calib_Counter = 0;
    Z_C_S.Calib_Sum = 0;
    Z_C_S.Calib_Time_Out_Counter = 0;
    ///////////////  shalbaf
    IBP_Alg_Obj.FirstFlag = On;
    //for(i=0;i<Data_Array_Length;i++)
    //{
    //	Weight[i]=(Int)(100*exp(-3*(Float)i/Data_Array_Length));
    //}
    //WeightSum=0;
    //for(i=0;i<Data_Array_Length;i++)
    //{
    //	WeightSum+=Weight[i];
    //}
    IBP_Alg_Obj.BufferIndex = 0;
    IBP_Alg_Obj.CountDisconn = 0; // for disconnect alarm//n mahmudi add
    IBP_Alg_Obj.StartPulse = 0;   // for disconnect alarm//n mahmudi add
    IBP_Alg_Obj.StaticPreRet = 0;
    IBP_Alg_Obj.StaticPreCnt = 0;
    IBP_Alg_Obj.ResetCount = 0;
    IBP_Alg_Obj.Counter = 0;
    IBP_Alg_Obj.ArrayIndex = 0;
    IBP_Alg_Obj.Med_ArrayIndex = 0;
    IBP_Alg_Obj.ArrayIndexTemp = 0;


    IBP_Alg_Obj.CntPP10Sec = 0;//nm defined  p=> ppv
    IBP_Alg_Obj.WinSec10 = 0;//nm defined
    IBP_Alg_Obj.ArrIndexPP = 0;     //nm defined
    IBP_Alg_Obj.CountPPVwin = 0;    //nm defined
    IBP_Alg_Obj.First_Win = 0;      //nm defined
    IBP_Alg_Obj.CntWinSec10 = 0;//nm defined
    //Data_Store.PPV_Method3=0;//nm defined
    //Data_Store.PPV_Method5=0;//nm defined
    Data_Store.PPV_Methodpicco = 0;//nm defined

    IBP_Alg_Obj.Index1P = LBPPV - 150;//nm defined
    IBP_Alg_Obj.Index2P = LBPPV - 100;//nm defined
    IBP_Alg_Obj.Index3P = LBPPV - 50; //nm defined
    IBP_Alg_Obj.Index4P = LBPPV;//nm defined
    //Data_Store.Flag_PPVON=1;
    if (Data_Store.Label == 1 && Data_Store.Flag_PPVON == 1)
    {
        memset(IBP_Alg_Obj.BuffSys, 0, LBPPV);
        memset(IBP_Alg_Obj.BuffDias, 0, LBPPV);
        memset(IBP_Alg_Obj.BuffPP, 0, LBPPV);
        memset(IBP_Alg_Obj.BuffSampPP, 0, LBPPV);
    }
    ////////////////////////
    for (t = 0; t < Data_Array_Length; t++)
    {
        IbpTempDataArray[t].Systole = 0;
    }
    ThrRsh = 0;
    ////////////////////////
    Beat_Detect(0, 1);
    IBP_Alg_Obj.TH = (Float)THART;
    IBP_Alg_Obj.SerachMsgCnt = 0;
    memset(IBP_Alg_Obj.Buffer, 0, 1000);
    Data_Store.Filter = LP_22Hz;

    init_iir2_filter(&IIR_LP_40Hz, -757, 401, 423, 846, 423, 0);//Data_Store.Zero_Offset
    init_iir2_filter(&IIR_LP_40Hz_2, -757, 401, 423, 846, 423, 0);// for input after applying medianfilter
    init_iir2_filter(&IIR_LP_20Hz, -2341, 845, 138, 276, 138, 0);
    init_iir2_filter(&IIR_LP_20Hz_2, -2341, 845, 138, 276, 138, 0);// for input after applying medianfilter
    init_iir2_filter(&IIR_LP_8Hz, -3374, 1435, 27, 55, 27, 0);
    init_iir2_filter(&IIR_LP_8Hz_2, -3374, 1435, 27, 55, 27, 0);// for input after applying medianfilter
    init_iir_filter(&IIR_HP_05Hz, -2045, 2046, -2046, 0);
    HpFilterAs(0, 1);
    AsMin = 9818; //300*32.727
    AsMax = -1636; //-50*32.727
    Ascnt = 0;
    AsScale_Low = AS_SCALE_LOW;
    AsScale_High = AS_SCALE_HIGH;
    //AsFlag=0;
    AsStep = 0;


    memset(NOTCH.Buff, 0, 4);
    NOTCH.Cnt = 0;
    memset(NOTCH_2.Buff, 0, 4);// for input after applying medianfilter
    NOTCH_2.Cnt = 0;// for input after applying medianfilter
    PrivFilt = 0;
    for (i = 0; i < Sig_MEDIAN_FILTER_ORDER; i++) //initial amount of input signal
    {
        IBP_Alg_Obj.MedianFilterBuff[i] = Zero_Offset_Init;

    }
}
//----------------------------------------------------------------------------------------//
//							Ibp_Analysis::Zero_End(void)
//----------------------------------------------------------------------------------------//
void Ibp_Analysis::Zero_End(void)
{
    Data_Store.Zero_Message &= 0xdf; // Zero Wait Flag = 0
    Data_Store.Cmnd &= 0xfe; // Cmnd.Zero Flag = 0
    Z_C_S.Zero_Counter_Time_Out = 0;
    Z_C_S.Zero_Sum = 0;
    Z_C_S.Zero_Counter = 0;
    Z_C_S.Zero_Max = 0;
    if (Data_Store.Data_16)
    {
        Z_C_S.Zero_Min = 65535;
    }
    else
    {
        Z_C_S.Zero_Min = 4095;
    }
    IBP_Alg_Obj.rrcount = IBP_Alg_Obj.CntOmit = 0;
    IBP_Alg_Obj.FlagHR = On;
}
//----------------------------------------------------------------------------------------//
//							Ibp_Analysis::Calib_End(void)
//----------------------------------------------------------------------------------------//
void Ibp_Analysis::Calib_End(void)
{
    Data_Store.Calib_Message &= 0xef; // Calib Wait Flag = 0
    Data_Store.Cmnd &= 0xfd; // Cmnd.Calib Flag = 0
    Z_C_S.Calib_Time_Out_Counter = 0;
    Z_C_S.Calib_Sum = 0;
    Z_C_S.Calib_Counter = 0;
    Z_C_S.Calib_Max = 0;
    if (Data_Store.Data_16)
    {
        Z_C_S.Calib_Min = 65535;
    }
    else
    {
        Z_C_S.Calib_Min = 4095;
    }
}
//----------------------------------------------------------------------------------------//
//							Ibp_Analysis::Auto_Scale(void)
//----------------------------------------------------------------------------------------//
void	Ibp_Analysis::Auto_Scale(void)
{
    Uchar	Auto_Scale_Counter = 1;
    Lint	Auto_Scale_Min;
    Lint	Auto_Scale_Max;
    Lint	D;

    Auto_Scale_Min = Ibp_Data_Array[0].Diastole;
    Auto_Scale_Max = Ibp_Data_Array[0].Systole;

    while (Auto_Scale_Counter < Data_Array_Length)
    {
        if (Ibp_Data_Array[Auto_Scale_Counter].Systole > Auto_Scale_Max)
        {
            Auto_Scale_Max = Ibp_Data_Array[Auto_Scale_Counter].Systole;
        }
        if (Ibp_Data_Array[Auto_Scale_Counter].Diastole < Auto_Scale_Min)
        {
            Auto_Scale_Min = Ibp_Data_Array[Auto_Scale_Counter].Diastole;
        }
        Auto_Scale_Counter++;
    }

    Auto_Scale_Max = (Lint)((Float)(Auto_Scale_Max - Data_Store.Zero_Offset) * Data_Store.Calib_Coeff);
    Auto_Scale_Min = (Lint)((Float)(Auto_Scale_Min - Data_Store.Zero_Offset) * Data_Store.Calib_Coeff);

    D = (Lint)((Auto_Scale_Max - Auto_Scale_Min) / Data_16_Cof);
    Data_Store.Scale_High = (Lint)(Auto_Scale_Max / Data_16_Cof) + (D / 10) + 13;
    Data_Store.Scale_Low = (Lint)(Auto_Scale_Min / Data_16_Cof) - (D / 10) - 3;

    Data_Store.Scale_High += 10;
    Data_Store.Scale_Low  -= 10;

    if (Data_Store.Scale_High <= 0)
    {
        Data_Store.Scale_High -= 10;
    }
    if (Data_Store.Scale_Low <= 0)
    {
        Data_Store.Scale_Low -= 10;
    }

    Data_Store.Scale_High /= 10;
    Data_Store.Scale_Low /= 10;

    Data_Store.Scale_High *= 10;
    Data_Store.Scale_Low *= 10;

    if (Data_Store.Scale_High > 300)
    {
        Data_Store.Scale_High = 300;
    }
    if (Data_Store.Scale_High < -40)
    {
        Data_Store.Scale_High = -40;
    }

    if (Data_Store.Scale_Low > 290)
    {
        Data_Store.Scale_Low = 290;
    }
    if (Data_Store.Scale_Low < -50)
    {
        Data_Store.Scale_Low = -50;
    }
    // gholami : must be uncomment
    Data_Store.Cmnd &= 0xfb;	// make off auto scale command flag
}
//----------------------------------------------------------------------------------------//
//							Ibp_Analysis::Signal_Process(void)
//----------------------------------------------------------------------------------------//
void	Ibp_Analysis::Signal_Process(void)
{
    pressureSignalMmHg = 1.0e6f;
    Uint   W;
    Float  U;
    Float  Semi_Raw_Signal;
    Int    SC;

    if (Data_Store.Raw_Signal_Med < NO_SENSOR)
    {
        switch (Data_Store.Filter)
        {
        case LP_22Hz: //40Hz+Notch :22Hz
            if (PrivFilt != 0)
            {
                iir2_filter(&IIR_LP_40Hz, Z_C_S.FD, 1);// for initialize
                iir2_filter(&IIR_LP_40Hz_2, Z_C_S.FD_Med, 1);
            }
            Z_C_S.FD = iir2_filter(&IIR_LP_40Hz, Data_Store.Raw_Signal, 0);
            Z_C_S.FD_Med = iir2_filter(&IIR_LP_40Hz_2, Data_Store.Raw_Signal_Med, 0);
            break;
        case LP_16Hz: //20Hz+Notch : 16Hz
            if (PrivFilt != 1)
            {
                iir2_filter(&IIR_LP_20Hz, Z_C_S.FD, 1);// for initialize
                iir2_filter(&IIR_LP_20Hz_2, Z_C_S.FD_Med, 1);
            }
            Z_C_S.FD = iir2_filter(&IIR_LP_20Hz, Data_Store.Raw_Signal, 0);
            Z_C_S.FD_Med = iir2_filter(&IIR_LP_20Hz_2, Data_Store.Raw_Signal_Med, 0);
            break;
        case LP_8Hz://8Hz+Notch   : 8Hz
            if (PrivFilt != 2)
            {
                iir2_filter(&IIR_LP_8Hz, Z_C_S.FD, 1);// for initialize
                iir2_filter(&IIR_LP_8Hz_2, Z_C_S.FD_Med, 1);
            }
            Z_C_S.FD = iir2_filter(&IIR_LP_8Hz, Data_Store.Raw_Signal, 0);
            Z_C_S.FD_Med = iir2_filter(&IIR_LP_8Hz_2, Data_Store.Raw_Signal_Med, 0);
            break;
        default:
            if ((PrivFilt == 1) || (PrivFilt == 2))
            {
                iir2_filter(&IIR_LP_40Hz, Z_C_S.FD, 1);
                iir2_filter(&IIR_LP_40Hz_2, Z_C_S.FD_Med, 1);
            }
            Z_C_S.FD = iir2_filter(&IIR_LP_40Hz, Data_Store.Raw_Signal, 0);
            Z_C_S.FD_Med = iir2_filter(&IIR_LP_40Hz_2, Data_Store.Raw_Signal_Med, 0);
            break;
        }
        O_Param.ZCS_FD_Before_Notch = Z_C_S.FD;
        PrivFilt = Data_Store.Filter;

        Z_C_S.FD = Notchfilt50(&NOTCH, Z_C_S.FD);
        Z_C_S.FD_Med = Notchfilt50(&NOTCH_2, Z_C_S.FD_Med);
        //O_Param.ZCS_FD_After_Notch=Z_C_S.FD;
        //O_Param.ZCS_FD_Med_After_Notch=Z_C_S.FD_Med;
        //O_Param.ZCS_FD_After_Notch=Z_C_S.FD;

    }
    else
    {
        Z_C_S.FD = Notchfilt50(&NOTCH, Data_Store.Raw_Signal);
        Z_C_S.FD_Med = Notchfilt50(&NOTCH_2, Data_Store.Raw_Signal_Med);
        O_Param.ZCS_FD_Only_Notch = Z_C_S.FD;
    }
    O_Param.ZCS_FD_Med_After_Notch = Z_C_S.FD_Med;//output with median filter
    O_Param.ZCS_FD_After_Notch = Z_C_S.FD;// output without median filter
///////////////////////////////////////////////////////////////////// Z_C_S.FD build
    //if (Z_C_S.FD>NO_SENSOR)
    if (Z_C_S.FD_Med > NO_SENSOR)
    {
        Data_Store.Scaled_Signal = 0x80;
        if (Z_C_S.Counter_Sensor_Off > 800)
        {
            Z_C_S.Counter_Sensor_On = 0;
            //		 Z_C_S.Counter_Warm_Up=0;
            Data_Store.Zero_Message &= 0xef;
            Data_Store.Flag |= 0x01;//Sensor off flag = 1
        }
        else
        {
            Z_C_S.Counter_Sensor_Off++;
        }
    }
    else
    {
        if (Z_C_S.Counter_Sensor_On < 200)
        {
            Z_C_S.Counter_Sensor_On++;
            //SC=HpFilterAs2(Z_C_S.FD>>2,0); // better to start filtering from the beginning
            SC = iir_filter(&IIR_HP_05Hz, (Int)(Z_C_S.FD - Data_Store.Zero_Offset), 0);
        }
        else
        {
            //O_Param.ZCS_FD_med_After_Notch=Z_C_S.FD_Med;
            //O_Param.ZCS_FD_After_Notch=Z_C_S.FD;
            Data_Store.Flag &= 0xFE;// clear sensor off flag
            Z_C_S.Counter_Sensor_Off = 0;
            Semi_Raw_Signal = (((Float)Z_C_S.FD - Data_Store.Zero_Offset) * Data_Store.Calib_Coeff);
            //Semi_Raw_Signal=(((Float)Z_C_S.FD_Med-Data_Store.Zero_Offset)*Data_Store.Calib_Coeff);
            Semi_Raw_Signal /= Data_16_Cof;
            pressureSignalMmHg = Semi_Raw_Signal;
            O_Param.Semi_Raw_Sig = (Int)Semi_Raw_Signal;// output signal in normal range(mmhg)

            if (Data_Store.IsAlwaysAutoScale == 0)
            {
                if ((Semi_Raw_Signal < (Float)Data_Store.Scale_High) && (Semi_Raw_Signal > (Float)Data_Store.Scale_Low))
                {
                    Z_C_S.Counter_Out_Of_Scale = 0;
                    Data_Store.Flag &= 0xFB;//clear out of scale flag
                }
                else
                {
                    if (Z_C_S.Counter_Out_Of_Scale++ > 2000)
                    {
                        Z_C_S.Counter_Out_Of_Scale = 2001;
                        Data_Store.Flag |= 0x04;  // Set out of scale Flag
                    }
                }
                W = (Uint)(Data_Store.Scale_High - Data_Store.Scale_Low);
                U = (Float)W / 255;
                SC = (Int)(((Float)Semi_Raw_Signal - Data_Store.Scale_Low) / U);//scaled signal for display in monitor

            }
            else if (Data_Store.IsAlwaysAutoScale == 1)
            {
                Data_Store.Flag &= 0xFB;//clear out of scale flag

                SC = iir_filter(&IIR_HP_05Hz, (Int)(Z_C_S.FD - Data_Store.Zero_Offset), 0);
                //fprintf(IBP_Alg_Obj.result1,"%d\n",SC);

                Ascnt++;
                if (SC > AsMax)
                {
                    AsMax = SC;
                }
                if (SC < AsMin)
                {
                    AsMin = SC;
                }
                if (Ascnt > 400) //In the least HR:30 we would have at least a pulse in 2 sec, Resp 15BPM we would have the wave in 4 sec
                {
                    if ((2 * AsMin + AsMax) / 3 < 300 && (2 * AsMin + AsMax) / 3 > -300)
                    {
                        if (AsMax > (AsScale_High - 60) || AsMin < (AsScale_Low + 60))
                        {
                            if ((AsScale_Low + 60 - AsMin) > (AsMax + 60 - AsScale_High))
                            {
                                AsStep = (Float)abs((AsScale_Low - AsMin)) / 3;
                                if (AsStep < 1)
                                {
                                    AsStep = 1;
                                }
                            }
                            else
                            {
                                AsStep = (Float)abs((AsMax - AsScale_High)) / 3;
                            }
                            if (AsStep < 1)
                            {
                                AsStep = 1;
                            }
                            AsScale_Low -= (Int)AsStep;
                            AsScale_High += (Int)AsStep;

                        }
                        else if (AsMax<(AsScale_High - 230) && AsMin>(AsScale_Low + 230))//6mmHg for Resp
                        {
                            if ((AsMin - AsScale_Low) > (AsScale_High - AsMax))
                            {
                                AsStep = (Float)(AsScale_High - AsMax) / 20;
                                if (AsStep < 1)
                                {
                                    AsStep = 1;
                                }
                            }
                            else
                            {
                                AsStep = (Float)(AsMin - AsScale_Low) / 20;
                            }

                            if (AsStep < 1)
                            {
                                AsStep = 1;
                            }
                            AsScale_Low += (Int)AsStep;
                            AsScale_High -= (Int)AsStep;

                        }
                    }

                    Ascnt = 0;
                    AsMax = -1636; //-50*32.727
                    AsMin = 9818; //300*32.727

                    if (AsScale_High <= AS_SCALE_HIGH)
                    {
                        AsScale_High = AS_SCALE_HIGH;
                    }
                    if (AsScale_Low >= AS_SCALE_LOW)
                    {
                        AsScale_Low = AS_SCALE_LOW;
                    }
                }

                SC = (Int)(((((Float)SC * AS_SCALE) / (AsScale_High - AsScale_Low) - AS_SCALE_LOW) * 255) / AS_SCALE);
                //SC=(Int)(((Float)SC-AsScale_Low)*255/(AsScale_High-AsScale_Low));
            //	fprintf(IBP_Alg_Obj.result2,"%d\n",SC);
                /*fprintf(IBP_Alg_Obj.result2,"%d\n",AsScale_High);
                fprintf(IBP_Alg_Obj.result2,"%d\n",AsScale_Low);*/
            }




            if (SC > 255)
            {
                SC = 255;
            }
            if (SC < 0)
            {
                SC = 0;
            }
            Data_Store.Scaled_Signal = (Uchar)SC;
            //O_Param.SC2=(Uchar)SC;//SC exist
        }

        O_Param.SC2 = (Uchar)SC;//SC exist
    }
    //O_Param.SC2=(Uchar)SC; for this version(3.8.1.2) in this place SC not exist
}
//----------------------------------------------------------------------------------------//
//							Ibp_Analysis::Ibp_Calib(void)
//----------------------------------------------------------------------------------------//
void   Ibp_Analysis::Ibp_Calib(void)
{
    Float CF;

    if (Z_C_S.FD_Med > NO_SENSOR)
    {
        Data_Store.Calib_Message |= 0x01;        // No Sensor
        Calib_End();
    }
    else
    {
        Z_C_S.Calib_Time_Out_Counter++;
        if (Z_C_S.FD_Med < Z_C_S.Calib_Min)
        {
            Z_C_S.Calib_Min = Z_C_S.FD_Med;
        }
        if (Z_C_S.FD_Med > Z_C_S.Calib_Max)
        {
            Z_C_S.Calib_Max = Z_C_S.FD_Med;
        }

        if (Z_C_S.Calib_Max - Z_C_S.Calib_Min < (Uint)(Data_16_Cof * 2 + 1))
        {
            Z_C_S.Calib_Counter++;
            Z_C_S.Calib_Sum += Z_C_S.FD_Med;
            if (Z_C_S.Calib_Time_Out_Counter > 1200)
            {
                Data_Store.Calib_Message |= 0x02;//Unstable Pressure
                Calib_End();
            }
            else
            {
                if (Z_C_S.Calib_Counter > 399)
                {
                    Z_C_S.Calib_Sum /= 400;
                    if (Z_C_S.Calib_Sum != Data_Store.Zero_Offset)
                    {
                        CF = ((Float)Data_Store.Calib_Adjust_Pressure * Data_16_Cof) / (Z_C_S.Calib_Sum - Data_Store.Zero_Offset);
                    }
                    else
                    {
                        CF = (Float)0.8;
                    }

                    if ((CF < 0.9) || (CF > 1.1))
                    {
                        Data_Store.Calib_Message |= 0x04;//Over Range
                        Calib_End();
                    }
                    else
                    {
                        Data_Store.Calib_Coeff = CF;
                        Data_Store.Calib_Message |= 0x08;  //Calib Ok
                        Data_Store.Real_Pressure = (Int)((((Float)(Z_C_S.Calib_Sum - Data_Store.Zero_Offset) / Data_16_Cof) * CF) + 0.5);
                        Calib_End();
                    }
                }
            }
        }
        else
        {
            Z_C_S.Calib_Counter = 0;
            Z_C_S.Calib_Min = Z_C_S.FD_Med;
            Z_C_S.Calib_Max = Z_C_S.FD_Med;
            Z_C_S.Calib_Sum = 0;
        }
    }
}
//----------------------------------------------------------------------------------------//
//							Ibp_Analysis::Ibp_Zero(void)
//----------------------------------------------------------------------------------------//
void   Ibp_Analysis::Ibp_Zero(void)
{
    Uint	OutOfRangeLow = 200;
    Uint	OutOfRangeHigh = 2880;

    //////////  for disconnection flag reset //n mahmudi add

    Data_Store.Flag &= 0xFD; //clear disconnection flag
    IBP_Alg_Obj.StartPulse = 0;
    IBP_Alg_Obj.CountDisconn = 0;
    //////////////////////////////////

    if (Z_C_S.FD_Med > NO_SENSOR)
    {
        Data_Store.Zero_Message |= 0x01;
        Zero_End();
    }
    else
    {
        Z_C_S.Zero_Counter_Time_Out++;
        if (Z_C_S.FD_Med < Z_C_S.Zero_Min)
        {
            Z_C_S.Zero_Min = Z_C_S.FD_Med;
        }
        if (Z_C_S.FD_Med > Z_C_S.Zero_Max)
        {
            Z_C_S.Zero_Max = Z_C_S.FD_Med;
        }

        if (Z_C_S.Zero_Max - Z_C_S.Zero_Min < (Uint)(Data_16_Cof * 2 + 1))
        {
            Z_C_S.Zero_Counter++;
            Z_C_S.Zero_Sum += Z_C_S.FD_Med;
            if (Z_C_S.Zero_Counter_Time_Out > 1200)
            {
                Data_Store.Zero_Message |= 0x02;//Unstable Pressure
                Zero_End();
            }
            else
            {
                if (Z_C_S.Zero_Counter > 399)
                {
                    Z_C_S.Zero_Sum /= 400;
                    if (Data_Store.Data_16)
                    {
                        OutOfRangeLow = 3500;
                        OutOfRangeHigh = 45000;
                    }
                    if ((Z_C_S.Zero_Sum < (Lint)OutOfRangeLow) || (Z_C_S.Zero_Sum > (Lint)OutOfRangeHigh))
                    {
                        Data_Store.Zero_Message |= 0x04;//Over Range
                        Zero_End();
                    }
                    else
                    {
                        Data_Store.Zero_Offset = (Uint)Z_C_S.Zero_Sum;
                        Data_Store.Zero_Message |= 0x08;  //Zero Ok
                        Zero_End();
                    }
                }
            }
        }
        else
        {
            Z_C_S.Zero_Counter = 0;
            Z_C_S.Zero_Min = Z_C_S.FD_Med;
            Z_C_S.Zero_Max = Z_C_S.FD_Med;
            Z_C_S.Zero_Sum = 0;
        }
    }
}

//----------------------------------------------------------------------------------------//
//					 Ibp_Analysis::Detect_Beat_Calculate_Pressure(void)
//----------------------------------------------------------------------------------------//
void   Ibp_Analysis::Detect_Beat_Calculate_Pressure(void)
{
    Uint	Delay = 0;
    //Uint	Delay_Dias=0;// nm defined
    Uint    Seg_dias = 0;// nm defined
    Uint	max1 = 0;
    Uint	max2 = 0;
    //	Lint	max1=0;
    //	Lint	max2=0;
    Uchar   t;
    Uchar	mark1 = 0;
    Uchar	mark2 = 0;
    Int		mark = 0;
    Int		i;
    Int		TempIndex;
    Int  	TempIndexPPV;// nm defined
    Float	Meantemp = 0;
    // gholami : why double ??????????????
    Double	vaseteh;
    Double	rr;

    if (IBP_Alg_Obj.FirstFlag) //FirstFlag set after startup or after sensor reconnection
    {
        Data_Store.Systolic = Data_Store.Diastolic = Data_Store.Mean = 9999; //999 means blank for Displaying Software
        Data_Store.RToR = 9999;
        IBP_Alg_Obj.BufferIndex = 0;
        IBP_Alg_Obj.CountDisconn = 0;// for disconnect alarm//n mahmudi add
        IBP_Alg_Obj.StartPulse = 0;  // for disconnect alarm//n mahmudi add
        IBP_Alg_Obj.StaticPreRet = 0;
        IBP_Alg_Obj.StaticPreCnt = 0;
        IBP_Alg_Obj.ResetCount = 0;
        IBP_Alg_Obj.Counter = 0;
        IBP_Alg_Obj.ArrayIndex = 0;

        IBP_Alg_Obj.CntPP10Sec = 0;
        IBP_Alg_Obj.CntWinSec10 = 0;
        IBP_Alg_Obj.WinSec10 = 0;
        IBP_Alg_Obj.ArrIndexPP = 0;
        IBP_Alg_Obj.CountPPVwin = 0;
        IBP_Alg_Obj.First_Win = 0;

        // Data_Store.PPV_Method3=0;
         //Data_Store.PPV_Method5=0;
        Data_Store.PPV_Methodpicco = 0;

        //IBP_Alg_Obj.Index1P=25;
        //IBP_Alg_Obj.Index2P=50;
        //IBP_Alg_Obj.Index3P=80;
        //IBP_Alg_Obj.Index4P=150;

        IBP_Alg_Obj.Index1P = LBPPV - 150;//nm defined
        IBP_Alg_Obj.Index2P = LBPPV - 100;//nm defined
        IBP_Alg_Obj.Index3P = LBPPV - 50; //nm defined
        IBP_Alg_Obj.Index4P = LBPPV;//nm defined

        IBP_Alg_Obj.Med_ArrayIndex = 0;
        IBP_Alg_Obj.ArrayIndexTemp = 0;
        ////////////////////////
        for (t = 0; t < Data_Array_Length; t++)
        {
            IbpTempDataArray[t].Systole = 0;
        }
        ThrRsh = 0;
        ////////////////////////
        memset(IBP_Alg_Obj.Buffer, 0, 1000);
        //***********///////////////////////
        if (Data_Store.Label == 1 && Data_Store.Flag_PPVON == 1)
        {
            memset(IBP_Alg_Obj.BuffSys, 0, LBPPV);
            memset(IBP_Alg_Obj.BuffDias, 0, LBPPV);
            memset(IBP_Alg_Obj.BuffPP, 0, LBPPV);
            memset(IBP_Alg_Obj.BuffSampPP, 0, LBPPV);
        }
        //*********////////////////////////////
        Beat_Detect(0, 1);
        IBP_Alg_Obj.FirstFlag = Off;
        IBP_Alg_Obj.SerachMsgCnt = 0;
    }

    //IBP_Alg_Obj.Buffer[IBP_Alg_Obj.BufferIndex%=Signal_Buffer_Width]=IBP_Alg_Obj.DownSampledMax;
    if (IBP_Alg_Obj.BufferIndex >= Signal_Buffer_Width)
    {
        IBP_Alg_Obj.BufferIndex = 0;
    }
    if (IBP_Alg_Obj.CntPP10Sec >= Cnt_Win10SecPPV)
    {
        IBP_Alg_Obj.CntPP10Sec = 0;
        IBP_Alg_Obj.WinSec10 = 1;
        IBP_Alg_Obj.CntWinSec10++;
    }
    IBP_Alg_Obj.Buffer[IBP_Alg_Obj.BufferIndex] = Z_C_S.FD_Med;

    if (++IBP_Alg_Obj.rrcount >= IBP_MS6000)
    {
        IBP_Alg_Obj.rrcount = 0;
    }
    ////////////////////////////////////////////////////////////////////
    // 0 = IBP , 1 = ART , 2 = PAP , 3 = CVP , 4 = LAP , 5 = RAP , 6 = LVP , 7 = RVP , 8=ICP
    if ((Data_Store.Label < 3) || (Data_Store.Label == 6) || (Data_Store.Label == 7))
    {  /* if signal is not static*/
        if (!StaticPre())
        {

            if (Data_Store.Data_16)
            {
                //	#ifndef IBPSIM
                //		Delay=Beat_Detect(Z_C_S.FD>>2,0);
                //	#else

                Delay = Beat_Detect(Z_C_S.FD_Med >> 2, 0);

                //	#endif

            }
            else
            {
                Delay = Beat_Detect(Z_C_S.FD_Med, 0);
            }
            //Data_Store.Flag&=0xEF; //clear Static Pressure Flag //n mahmudi clear
            Data_Store.Flag &= 0xED; //clear Static Pressure Flag & disconnection flag //n mahmudi add
            //IBP_Alg_Obj.CountDisconn=0;///end of disconnection flag //n mahmudi add

            if (Delay != 0)
            {
                Data_Store.BeatSet = On;
                IBP_Alg_Obj.StartPulse = 1;

                //	IBP_Alg_Obj.PeakSysDelay=(IBP_Alg_Obj.BufferIndex+Signal_Buffer_Width-Delay)%Signal_Buffer_Width;
                    // gholami : error
                TempIndex = (Int)IBP_Alg_Obj.BufferIndex - (Int)Delay;
                if (TempIndex < 0)
                {
                    TempIndex += Signal_Buffer_Width;
                }
                IBP_Alg_Obj.PeakSysDelay = TempIndex;

                mark1 = mark2 = 0;
                max1 = max2 = 0;
                /*for(i=0;i<15;i++)
                {
                    if(IBP_Alg_Obj.Buffer[(IBP_Alg_Obj.PeakSysDelay+Signal_Buffer_Width-i)%Signal_Buffer_Width]>max1)
                    {
                        max1=IBP_Alg_Obj.Buffer[(IBP_Alg_Obj.PeakSysDelay+Signal_Buffer_Width-i)%Signal_Buffer_Width];
                        mark1=(Uchar)i;
                    }
                }
                for(i=0;i<15;i++)
                {
                    if(IBP_Alg_Obj.Buffer[(IBP_Alg_Obj.PeakSysDelay+Signal_Buffer_Width+i)%Signal_Buffer_Width]>max2)
                    {
                        max2=IBP_Alg_Obj.Buffer[(IBP_Alg_Obj.PeakSysDelay+Signal_Buffer_Width+i)%Signal_Buffer_Width];
                        mark2=(Uchar)i;
                    }
                }*/

                for (i = 0; i < 15; i++)
                {
                    // gholami : error
                    TempIndex = (Int)IBP_Alg_Obj.PeakSysDelay - i;
                    if (TempIndex < 0)
                    {
                        TempIndex += Signal_Buffer_Width;
                    }
                    // gholami : it is better >=
                    if (IBP_Alg_Obj.Buffer[TempIndex] > max1)
                    {
                        max1 = IBP_Alg_Obj.Buffer[TempIndex];
                        mark1 = (Uchar)i;
                    }
                }
                for (i = 0; i < 15; i++)
                {
                    // gholami : error
                    TempIndex = IBP_Alg_Obj.PeakSysDelay + i;
                    if (TempIndex >= Signal_Buffer_Width)
                    {
                        TempIndex -= Signal_Buffer_Width;
                    }
                    // gholami : it is better >=
                    if (IBP_Alg_Obj.Buffer[TempIndex] > max2)
                    {
                        max2 = IBP_Alg_Obj.Buffer[TempIndex];
                        mark2 = (Uchar)i;
                    }
                }

                if (max1 > max2)
                {
                    mark = -mark1;
                }
                else
                {
                    mark = mark2;
                }

//------ Pulse Rate
                rr = IBP_Alg_Obj.rrcount - Delay;
                //	vaseteh=200/rr;
                if (rr != 0)
                {
                    vaseteh = 200 / rr;
                }
                else
                {
                    vaseteh = 0;
                    Data_Store.RToR = 9999;
                }
                rr = vaseteh * 60;
                //        printf("\r  %d   %d    %f   ",IBP_Alg_Obj.rrcount,Delay,rr);
                IBP_Alg_Obj.rrcount = Delay;
                if (IBP_Alg_Obj.FlagHR)
                {
                    if (++IBP_Alg_Obj.CntOmit >= 3)
                    {
                        IBP_Alg_Obj.CntOmit = 0;
                        for (i = 0; i < 8; i++)
                        {
                            IBP_Alg_Obj.Ibp_Hr_Array[i] = (Int)rr;
                        }
                        IBP_Alg_Obj.FlagHR = Off;
                    }
                    //else
                    Data_Store.RToR = 9999;
                }
                else
                    //	if(!IBP_Alg_Obj.FlagHR)
                {
                    memmove(&IBP_Alg_Obj.Ibp_Hr_Array[1], IBP_Alg_Obj.Ibp_Hr_Array, MEMMOVELEN);
                    IBP_Alg_Obj.Ibp_Hr_Array[0] = (Int)rr;
                    Data_Store.RToR = Mean(IBP_Alg_Obj.Ibp_Hr_Array, 8);
                    // printf("\r %d ",Data_Store.RToR);

                }
                //------ Pulse Rate

                //IBP_Alg_Obj.S1Index=(IBP_Alg_Obj.PeakSysDelay+Signal_Buffer_Width+mark)%Signal_Buffer_Width;
                // gholami : error
                TempIndex = (Int)IBP_Alg_Obj.PeakSysDelay + mark;
                if (TempIndex < 0)
                {
                    TempIndex += Signal_Buffer_Width;
                }
                if (TempIndex >= Signal_Buffer_Width)
                {
                    TempIndex -= Signal_Buffer_Width;
                }

                IBP_Alg_Obj.S1Index = TempIndex;
                IBP_Alg_Obj.S1IndexPPV = TempIndex;/////////nm added for calc PPV

                IbpTempDataArray[IBP_Alg_Obj.ArrayIndexTemp].Systole = IBP_Alg_Obj.Buffer[IBP_Alg_Obj.S1Index];
                ////////////////////////////////////////////////////////////////////////////
                ///////////////////////////////////////////////    for calc PPV not used from threshold
                ////////////////////////////////////////////////////////////////////////////
                Ibp_Data_Array_PPV[IBP_Alg_Obj.ArrayIndex].Systole = IBP_Alg_Obj.Buffer[IBP_Alg_Obj.S1IndexPPV];


                if (IBP_Alg_Obj.S1IndexPPV != IBP_Alg_Obj.S0IndexPPV)
                {

                    TempIndexPPV = IBP_Alg_Obj.S1IndexPPV - IBP_Alg_Obj.S0IndexPPV;
                    if (TempIndexPPV < 0)
                    {
                        TempIndexPPV += Signal_Buffer_Width;
                    }
                    IBP_Alg_Obj.SegmentPPV = TempIndexPPV;

                }
                else
                {
                    IBP_Alg_Obj.SegmentPPV = 1;

                }

                Ibp_Data_Array_PPV[IBP_Alg_Obj.ArrayIndex].Diastole = IBP_Alg_Obj.Buffer[IBP_Alg_Obj.S0IndexPPV];

                Seg_dias = IBP_Alg_Obj.SegmentPPV;////mahmudi
                //Dias_t=IBP_Alg_Obj.time-IBP_Alg_Obj.SegmentPPV;///mahmudi


                for (i = 0; i < IBP_Alg_Obj.SegmentPPV; i++)
                {


                    TempIndexPPV = IBP_Alg_Obj.S0IndexPPV + i;
                    if (TempIndexPPV >= Signal_Buffer_Width)
                    {
                        TempIndexPPV -= Signal_Buffer_Width;

                    }
                    if (IBP_Alg_Obj.Buffer[TempIndexPPV] < Ibp_Data_Array_PPV[IBP_Alg_Obj.ArrayIndex].Diastole)
                    {
                        Ibp_Data_Array_PPV[IBP_Alg_Obj.ArrayIndex].Diastole = IBP_Alg_Obj.Buffer[TempIndexPPV];
                        // Delay_Dias=i;

                    }


                }


                IBP_Alg_Obj.S0IndexPPV = IBP_Alg_Obj.S1IndexPPV;
                IBP_Alg_Obj.UpdateParam = On;
                /////////////////////////////////////dias_number

//////////////////////////////////////////////////////////
///////////////////////////////////////////  continue work with threshold
///////////////////////////////////////////////////////////////////////////////
                if (IbpTempDataArray[IBP_Alg_Obj.ArrayIndexTemp].Systole >= ThrRsh)
                {
                    Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Systole = IBP_Alg_Obj.Buffer[IBP_Alg_Obj.S1Index];

                    if (IBP_Alg_Obj.S1Index != IBP_Alg_Obj.S0Index)
                    {
                        //IBP_Alg_Obj.Segment=(IBP_Alg_Obj.S1Index+Signal_Buffer_Width-IBP_Alg_Obj.S0Index)%Signal_Buffer_Width;
                        TempIndex = IBP_Alg_Obj.S1Index - IBP_Alg_Obj.S0Index;
                        if (TempIndex < 0)
                        {
                            TempIndex += Signal_Buffer_Width;
                        }
                        IBP_Alg_Obj.Segment = TempIndex;
                    }
                    else
                    {
                        IBP_Alg_Obj.Segment = 1;
                    }

                    Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Diastole = IBP_Alg_Obj.Buffer[IBP_Alg_Obj.S0Index];
                    //Delay_Dias=0;
                    Meantemp = 0;
                    for (i = 0; i < IBP_Alg_Obj.Segment; i++)
                    {
                        /*if(IBP_Alg_Obj.Buffer[(IBP_Alg_Obj.S0Index+Signal_Buffer_Width+i)%Signal_Buffer_Width]<Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Diastole)
                        {
                            Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Diastole= IBP_Alg_Obj.Buffer[(IBP_Alg_Obj.S0Index+Signal_Buffer_Width+i)%Signal_Buffer_Width];
                        }
                        Meantemp+=IBP_Alg_Obj.Buffer[(IBP_Alg_Obj.S0Index+Signal_Buffer_Width+i)%Signal_Buffer_Width];*/

                        TempIndex = IBP_Alg_Obj.S0Index + i;
                        if (TempIndex >= Signal_Buffer_Width)
                        {
                            TempIndex -= Signal_Buffer_Width;

                        }
                        if (IBP_Alg_Obj.Buffer[TempIndex] < Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Diastole)
                        {
                            Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Diastole = IBP_Alg_Obj.Buffer[TempIndex];
                            //Delay_Dias=(Uchar)i;
                        }
                        Meantemp += IBP_Alg_Obj.Buffer[TempIndex];
                    }
                    /////////////////////////////////////dias_number

                   ///////////////////////////////////////////////////
                    Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Mean = (Uint)(Meantemp / IBP_Alg_Obj.Segment);
                    IBP_Alg_Obj.S0Index = IBP_Alg_Obj.S1Index;
                    IBP_Alg_Obj.UpdateParam = On;
                }
                Meantemp = 0;
                for (t = 0; t < Data_Array_Length; t++)
                {
                    if (Meantemp <= IbpTempDataArray[t].Systole)
                    {
                        Meantemp = IbpTempDataArray[t].Systole;
                    }
                }

                //ThrRsh=(Uint)(0.9*(Meantemp-Data_Store.Zero_Offset)+Data_Store.Zero_Offset);
                if (Meantemp > Data_Store.Zero_Offset)
                {
                    ThrRsh = (Uint)(0.9 * (Meantemp - Data_Store.Zero_Offset) + Data_Store.Zero_Offset);
                }
                else
                {
                    ThrRsh = (Uint)(1.1 * (Meantemp - Data_Store.Zero_Offset) + Data_Store.Zero_Offset);
                }

                ///////////////////////
                //	  IBP_Alg_Obj.UpdateParam=On;
                IBP_Alg_Obj.ArrayIndexTemp++;
                //IBP_Alg_Obj.ArrayIndexTemp%=Data_Array_Length;
                if (IBP_Alg_Obj.ArrayIndexTemp >= Data_Array_Length)
                {
                    IBP_Alg_Obj.ArrayIndexTemp = 0;
                }
                ///////////////////////

            }  /* if(delay!=0) */
        }   /* (u!=0) */


        else         /* if signal is static*/
        {
            Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Mean = IBP_Alg_Obj.MeanStatic;
            Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Systole = IBP_Alg_Obj.MeanStatic;
            Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Diastole = IBP_Alg_Obj.MeanStatic;

            Data_Store.Flag |= 0x10;  // Set Static pressure Flag
            Data_Store.Flag &= 0xF7;  // clear Search Flag

            IBP_Alg_Obj.UpdateParam = On;
        }
    } //if( ( Data_Store.Label < 3 ) || ( Data_Store.Label > 5 ))
    /* art or pap */
    else                 /* if signal is CVP */
    {
        //Data_Store.Flag&=0xE7;// clear Search & Static Pressure Flag//n mahmudi delete
        Data_Store.Flag &= 0xE5;// clear Search & Static Pressure Flag & Dissconnect flag // n mahmudi add
        IBP_Alg_Obj.CountDisconn = 0;///end of disconnection flag //n mahmudi add

        Meantemp = 0;
        Data_Store.RToR = -1;
        if (++IBP_Alg_Obj.Counter >= StepCvp)
        {
            Uint	MinTemp = 0xffff;
            Uint	MaxTemp = 0;
            for (i = 0; i < AverageCvp; i++)
            {
                /*Meantemp+=IBP_Alg_Obj.Buffer[(IBP_Alg_Obj.BufferIndex+Signal_Buffer_Width-i)%Signal_Buffer_Width];
                if(MaxTemp<=IBP_Alg_Obj.Buffer[(IBP_Alg_Obj.BufferIndex+Signal_Buffer_Width-i)%Signal_Buffer_Width])
                {
                    MaxTemp=IBP_Alg_Obj.Buffer[(IBP_Alg_Obj.BufferIndex+Signal_Buffer_Width-i)%Signal_Buffer_Width];
                }
                if(MinTemp>=IBP_Alg_Obj.Buffer[(IBP_Alg_Obj.BufferIndex+Signal_Buffer_Width-i)%Signal_Buffer_Width])
                {
                    MinTemp=IBP_Alg_Obj.Buffer[(IBP_Alg_Obj.BufferIndex+Signal_Buffer_Width-i)%Signal_Buffer_Width];
                }*/

                TempIndex = IBP_Alg_Obj.BufferIndex - i;
                if (TempIndex < 0)
                {
                    TempIndex += Signal_Buffer_Width;
                }
                Meantemp += IBP_Alg_Obj.Buffer[TempIndex];
                if (MaxTemp <= IBP_Alg_Obj.Buffer[TempIndex])
                {
                    MaxTemp = IBP_Alg_Obj.Buffer[TempIndex];
                }
                if (MinTemp >= IBP_Alg_Obj.Buffer[TempIndex])
                {
                    MinTemp = IBP_Alg_Obj.Buffer[TempIndex];
                }
            }
            Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Mean = (Uint)(Meantemp / AverageCvp);
            IBP_Alg_Obj.Counter = 0;
            Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Systole = MaxTemp;
            Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Diastole = MinTemp;
            //Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Systole=9999;
            //Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Diastole=9999;
            IBP_Alg_Obj.UpdateParam = On;
        }
    } /* cvp */

    if (IBP_Alg_Obj.UpdateParam)
    {
        Ibp_Med_Data_Array[IBP_Alg_Obj.Med_ArrayIndex].Systole = Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Systole;
        Ibp_Med_Data_Array[IBP_Alg_Obj.Med_ArrayIndex].Diastole = Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Diastole;
        Ibp_Med_Data_Array[IBP_Alg_Obj.Med_ArrayIndex].Mean = Ibp_Data_Array[IBP_Alg_Obj.ArrayIndex].Mean;
        if (Data_Store.Label == 1 && Data_Store.Flag_PPVON == 1)//if label is art and flag of ppv becomes on by highlevel/// && Data_Store.Flag!=0x10 ) /////&& 0x01 && 0x04  && 0x08
        {
            SysDias_BeatToBeat();
        }
        IBP_Alg_Obj.Med_ArrayIndex++;
        if (IBP_Alg_Obj.Med_ArrayIndex >= 8)
        {
            IBP_Alg_Obj.Med_ArrayIndex = 0;
        }
        //if (IBP_Alg_Obj.cnt==457965)
        //{
        //  int hkh=0;
        //}
        Calc_Output_Param();

        IBP_Alg_Obj.ArrayIndex++;
        //IBP_Alg_Obj.ArrayIndex%=Data_Array_Length;
        if (IBP_Alg_Obj.ArrayIndex >= Data_Array_Length)
        {
            IBP_Alg_Obj.ArrayIndex = 0;
        }
        IBP_Alg_Obj.UpdateParam = Off;
    }
    IBP_Alg_Obj.BufferIndex++;

    IBP_Alg_Obj.CntPP10Sec++;

    /////////////////////////////////
    if (Data_Store.Flag & 0x08)  // if Search Flag is set
    {
        Data_Store.Systolic = 9999;
        Data_Store.Diastolic = 9999;
        Data_Store.Mean = 9999;
        // Pulse Rate
        Data_Store.RToR = -1;

    }
}
//----------------------------------------------------------------------------------------//
//					       Ibp_Analysis::WeightAlgorithm(void)
//----------------------------------------------------------------------------------------//
//void   Ibp_Analysis::WeightAlgorithm(void)
//{
//	Uchar i;
//	Float Temp_Num;
//	Int TempIndex;
//
//	// 0 = IBP , 1 = ART , 2 = PAP , 3 = CVP , 4 = LAP , 5 = RAP , 6 = LVP , 7 = RVP , 8=ICP
//	if((Data_Store.Label < 3) || (Data_Store.Label == 6) || (Data_Store.Label == 7))
//	{
//		Temp_Num=0;
//		Data_Store.Systolic=0;
//
//		for(i=0;i<Data_Array_Length;i++)
//		{
//			/*if(Ibp_Data_Array[(IBP_Alg_Obj.ArrayIndex-i+Data_Array_Length)%Data_Array_Length].Systole!=9999)
//			{
//				Temp_Num+=(Lint)Ibp_Data_Array[(IBP_Alg_Obj.ArrayIndex-i+Data_Array_Length)%Data_Array_Length].Systole*(Lint)Weight[i];
//			}
//			else
//			{
//				Data_Store.Systolic=9999;
//				break;
//			}*/
//
//			TempIndex=IBP_Alg_Obj.ArrayIndex-i;
//			if(TempIndex<0)
//			{
//				TempIndex+=Data_Array_Length;
//			}
//			if(Ibp_Data_Array[TempIndex].Systole!=9999)
//			{
//				Temp_Num+=(Lint)Ibp_Data_Array[TempIndex].Systole*(Lint)Weight[i];
//			}
//			else
//			{
//				Data_Store.Systolic=9999;
//				break;
//			}
//		}
//
//		if(Data_Store.Systolic!=9999)
//		{
//			Temp_Num/=((Float)WeightSum);
//			Temp_Num-=Data_Store.Zero_Offset;
//			Temp_Num*=Data_Store.Calib_Coeff;
//			Temp_Num/=Data_16_Cof;
//			Temp_Num+=0.5;
//			if((Int)Temp_Num>300)
//			{
//				Data_Store.Systolic=352;
//			}
//			else if((Int)Temp_Num<-50)
//			{
//				Data_Store.Systolic=-100;
//			}
//			else
//			{
//				Data_Store.Systolic=(Word)Temp_Num;
//
//			}
//		}
//		Temp_Num=0;
//		Data_Store.Diastolic=0;
//
//		for(i=0;i<Data_Array_Length;i++)
//		{
//			/*if(Ibp_Data_Array[(IBP_Alg_Obj.ArrayIndex-i+Data_Array_Length)%Data_Array_Length].Diastole!=9999)
//			{
//				Temp_Num+=(Lint)Ibp_Data_Array[(IBP_Alg_Obj.ArrayIndex-i+Data_Array_Length)%Data_Array_Length].Diastole*(Lint)Weight[i];
//			}
//			else
//			{
//				Data_Store.Diastolic=9999;
//				break;
//			}*/
//
//			TempIndex=IBP_Alg_Obj.ArrayIndex-i;
//			if (TempIndex<0)
//			{
//				TempIndex+=Data_Array_Length;
//			}
//			if(Ibp_Data_Array[TempIndex].Diastole!=9999)
//			{
//				Temp_Num+=(Lint)Ibp_Data_Array[TempIndex].Diastole*(Lint)Weight[i];
//			}
//			else
//			{
//				Data_Store.Diastolic=9999;
//				break;
//			}
//		}
//
//		if(Data_Store.Diastolic!=9999)
//		{
//			Temp_Num/=((Float)WeightSum);
//			Temp_Num-=Data_Store.Zero_Offset;
//			Temp_Num*=Data_Store.Calib_Coeff;
//			Temp_Num/=Data_16_Cof;
//			Temp_Num+=0.5;
//			if((Int)Temp_Num>300)
//			{
//				Data_Store.Diastolic=352;
//			}
//			else if((Int)Temp_Num<-50)
//			{
//				Data_Store.Diastolic=-100;
//			}
//			else
//			{
//				Data_Store.Diastolic=(Int)Temp_Num;
//			}
//		}
//	}
//	else
//	{
//		Data_Store.Systolic=9999;
//		Data_Store.Diastolic=9999;
//		Data_Store.RToR=-1;
//	}
//	Temp_Num=0;
//	for(i=0;i<Data_Array_Length;i++)
//	{
//		//Temp_Num+=(Lint)Ibp_Data_Array[(IBP_Alg_Obj.ArrayIndex-i+Data_Array_Length)%Data_Array_Length].Mean*(Lint)Weight[i];
//		TempIndex=IBP_Alg_Obj.ArrayIndex-i;
//		if (TempIndex<0)
//		{
//			TempIndex+=Data_Array_Length;
//		}
//		Temp_Num+=(Lint)Ibp_Data_Array[TempIndex].Mean*(Lint)Weight[i];
//	}
//	Temp_Num/=((Float)WeightSum);
//	Temp_Num-=Data_Store.Zero_Offset;
//	Temp_Num*=Data_Store.Calib_Coeff;
//	Temp_Num/=Data_16_Cof;
//	Temp_Num+=0.5;
//
//	if((Int)Temp_Num>300)
//	{
//		Data_Store.Mean=352;
//	}
//	else if((Int)Temp_Num<-50)
//	{
//		Data_Store.Mean=-100;
//	}
//	else
//	{
//		Data_Store.Mean=(Int)Temp_Num;
//	}
//
//	if(Data_Store.Flag&0x10) // if Static Pressure Flag is set
//	{
//		Data_Store.Systolic=9999;
//		Data_Store.Diastolic=9999;
//	}
//	// Static Message
//	if((Data_Store.Flag&0x10) || (Data_Store.Systolic==352 || Data_Store.Systolic==-100) || 	(Data_Store.Diastolic==352 || Data_Store.Diastolic==-100))
//	{
//		// Pulse Rate
//		Data_Store.RToR=-1;
//	}
//}


//----------------------------------------------------------------------------------------//
//					       Ibp_Analysis::SysDias_BeatToBeat(void)
//this func use when  (Data_Store.Label ==1) for calc ppv

//----------------------------------------------------------------------------------------//
void   Ibp_Analysis::SysDias_BeatToBeat(void)
{
    Uint      i;
    //Lword     j;
    Uint      ipp1;
    Uchar     ipp2;
    Float     Temp_Num;
    Int       TempIndexP;
    Word      Sys_P;
    Word      Dias_P;
    //Lint      Sys_Tim=0;
    Int       SysPP[LBPPV];
    Int       DiasPP[LBPPV];
    Int       PP[LBPPV];
    Lword     Sys_Sam[LBPPV];
    //Uint      DecInd1=0;
    Uchar     LenInd4P = 0;
    Uchar     h = 0;
    memset(PP, 0, sizeof(PP));
    memset(SysPP, 0, sizeof(SysPP));
    memset(DiasPP, 0, sizeof(DiasPP));
    memset(Sys_Sam, 0, sizeof(Sys_Sam));
    //Int       PPV3Init;
    //Int       PPV5Init;
    Int       PPVpInit;


    //IBP_Alg_Obj.StaticFlag=0;

    // 0 = IBP , 1 = ART , 2 = PAP , 3 = CVP , 4 = LAP , 5 = RAP , 6 = LVP , 7 = RVP , 8=ICP
//if(Data_Store.Flag!=0x10)
//{
    if (Data_Store.Label == 1 && Data_Store.Flag != 0x10 && IBP_Alg_Obj.StaticPreRet == 0)
    {


        Temp_Num = 0;
        Data_Store.SystolicP = 0;


        TempIndexP = IBP_Alg_Obj.ArrayIndex;
        if (TempIndexP < 0)
        {
            TempIndexP += Data_Array_Length;
        }
        if (Ibp_Data_Array_PPV[TempIndexP].Systole != 9999)
        {
            Sys_P = (Lint)Ibp_Data_Array_PPV[TempIndexP].Systole;

        }
        else
        {
            Data_Store.SystolicP = 9999;
        }




        if (Data_Store.SystolicP != 9999)
        {
            Temp_Num = ((Float)Sys_P);
            Temp_Num -= Data_Store.Zero_Offset;
            Temp_Num *= Data_Store.Calib_Coeff;
            Temp_Num /= Data_16_Cof;
            Temp_Num += 0.5;
            if ((Int)Temp_Num > 300)
            {
                Data_Store.SystolicP = 352;
            }
            else if ((Int)Temp_Num < -50)
            {
                Data_Store.SystolicP = -100;
            }
            else
            {
                Data_Store.SystolicP = (Word)Temp_Num;

            }
        }
        Temp_Num = 0;
        Data_Store.DiastolicP = 0;

        TempIndexP = IBP_Alg_Obj.ArrayIndex;
        if (TempIndexP < 0)
        {
            TempIndexP += Data_Array_Length;
        }
        if (Ibp_Data_Array_PPV[TempIndexP].Systole != 9999)
        {

            Dias_P = (Lint)Ibp_Data_Array_PPV[TempIndexP].Diastole;
        }
        else
        {
            Data_Store.DiastolicP = 9999;

        }



        if (Data_Store.DiastolicP != 9999)
        {
            Temp_Num = ((Float)Dias_P);
            Temp_Num -= Data_Store.Zero_Offset;
            Temp_Num *= Data_Store.Calib_Coeff;
            Temp_Num /= Data_16_Cof;
            Temp_Num += 0.5;
            if ((Int)Temp_Num > 300)
            {
                Data_Store.DiastolicP = 352;
            }
            else if ((Int)Temp_Num < -50)
            {
                Data_Store.DiastolicP = -100;
            }
            else
            {
                Data_Store.DiastolicP = (Word)Temp_Num;
            }
        }
    }
    //else
 //	{
 //		Data_Store.SystolicP=9999;
 //		Data_Store.DiastolicP=9999;
 //		//Data_Store.RToR=-1;
 //	}


    else if (Data_Store.Flag & 0x10 || IBP_Alg_Obj.StaticPreRet == 1) // if Static Pressure Flag is set
    {
        Data_Store.SystolicP = 9999;
        Data_Store.DiastolicP = 9999;
        IBP_Alg_Obj.StaticFlag = 1;

        //IBP_Alg_Obj.CntPP10Sec=0;
        //IBP_Alg_Obj.CntWinSec10=0;
        //IBP_Alg_Obj.WinSec10=0;
        IBP_Alg_Obj.ArrIndexPP = 0;
        //IBP_Alg_Obj.CountPPVwin=0;
        IBP_Alg_Obj.First_Win = 0;

        //Data_Store.Flag_CalcPPV=1;
        //Data_Store.PPV_Method3=0;
        //Data_Store.PPV_Method5=0;
        Data_Store.PPV_Methodpicco = 0;

        //IBP_Alg_Obj.Index1P=25;
        //IBP_Alg_Obj.Index2P=50;
        //IBP_Alg_Obj.Index3P=80;
        //IBP_Alg_Obj.Index4P=150;
        IBP_Alg_Obj.Index1P = LBPPV - 150;//nm defined
        IBP_Alg_Obj.Index2P = LBPPV - 100;//nm defined
        IBP_Alg_Obj.Index3P = LBPPV - 50; //nm defined
        IBP_Alg_Obj.Index4P = LBPPV;//nm defined

        memset(IBP_Alg_Obj.BuffSys, 0, LBPPV);
        memset(IBP_Alg_Obj.BuffDias, 0, LBPPV);
        memset(IBP_Alg_Obj.BuffPP, 0, LBPPV);
        memset(IBP_Alg_Obj.BuffSampPP, 0, LBPPV);
        //PPV_Calc_Data_Array=[];


    }
    ///////////////////////////////////.

    if ((IBP_Alg_Obj.WinSec10 != 0 && IBP_Alg_Obj.ArrIndexPP < 7) || IBP_Alg_Obj.NoiseFlag == 1)//&& IBP_Alg_Obj.StaticFlag==1 )
    {
        Data_Store.Flag_CalcPPV = 1;
        IBP_Alg_Obj.PPV_Calc_Tim = IBP_Alg_Obj.CntPP10Sec;
        IBP_Alg_Obj.LenOfWinPP = 0;
        // Data_Store.PPV_Method3=0;
        // Data_Store.PPV_Method5=0;
        Data_Store.PPV_Methodpicco = 0;
        PPVpInit = 0;
        IBP_Alg_Obj.CountPPVwin++;
        IBP_Alg_Obj.WinSec10 = 0;
        IBP_Alg_Obj.ArrIndexPP = 0;
        IBP_Alg_Obj.CntWinSec10 = 1;

        //IBP_Alg_Obj.Index1P=25;
        //IBP_Alg_Obj.Index2P=50;
        //IBP_Alg_Obj.Index3P=80;
        //IBP_Alg_Obj.Index4P=150;
        IBP_Alg_Obj.Index1P = LBPPV - 150;//nm defined
        IBP_Alg_Obj.Index2P = LBPPV - 100;//nm defined
        IBP_Alg_Obj.Index3P = LBPPV - 50; //nm defined
        IBP_Alg_Obj.Index4P = LBPPV;//nm defined

        memset(IBP_Alg_Obj.BuffSys, 0, LBPPV);
        memset(IBP_Alg_Obj.BuffDias, 0, LBPPV);
        memset(IBP_Alg_Obj.BuffPP, 0, LBPPV);
        memset(IBP_Alg_Obj.BuffSampPP, 0, LBPPV);
        IBP_Alg_Obj.NoiseFlag = 0;



    }
    //if(IBP_Alg_Obj.cnt==12024)
    //int y=0;

    if (IBP_Alg_Obj.WinSec10 != 0 && IBP_Alg_Obj.ArrIndexPP >= 7)// 4+4=8 for mean of 4 min & 4max value for picco
    {
        LenInd4P = IBP_Alg_Obj.ArrIndexPP;
        h = 0;

        //for(i=IBP_Alg_Obj.Index1P;i<IBP_Alg_Obj.Index4P;i++)/// nm   new  delete
        for (i = LenInd4P; i < IBP_Alg_Obj.Index4P; i++) /////////nm new add
        {
            IBP_Alg_Obj.BuffSys[h] = IBP_Alg_Obj.BuffSys[i];
            IBP_Alg_Obj.BuffDias[h] = IBP_Alg_Obj.BuffDias[i];
            IBP_Alg_Obj.BuffPP[h] = IBP_Alg_Obj.BuffPP[i];
            IBP_Alg_Obj.BuffSampPP[h] = IBP_Alg_Obj.BuffSampPP[i];
            h++;
        }

        //DecInd1=IBP_Alg_Obj.Index1P;///// nm   new  delete
        //DecInd1=LenInd4P;///=IBP_Alg_Obj.ArrIndexPP;//nm new add
        //IBP_Alg_Obj.Index4P=IBP_Alg_Obj.Index4P-DecInd1;/// nm   new  delete
        IBP_Alg_Obj.Index4P = IBP_Alg_Obj.Index4P - LenInd4P;//nm new add


        h = 0;
        //for(i=IBP_Alg_Obj.Index4P-LenInd4P;i<IBP_Alg_Obj.Index4P;i++)
        for (i = IBP_Alg_Obj.Index4P; i < IBP_Alg_Obj.Index4P + LenInd4P; i++)
        {

            IBP_Alg_Obj.BuffSys[i] = PPV_Calc_Data_Array[h].ArrSysPP;
            IBP_Alg_Obj.BuffDias[i] = PPV_Calc_Data_Array[h].ArrDiasPP;
            IBP_Alg_Obj.BuffPP[i] = PPV_Calc_Data_Array[h].ArrPP;
            IBP_Alg_Obj.BuffSampPP[i] = PPV_Calc_Data_Array[h].Sys_Sample;
            h++;

        }


        IBP_Alg_Obj.Index1P = IBP_Alg_Obj.Index2P - LenInd4P;//DecInd1;
        IBP_Alg_Obj.Index2P = IBP_Alg_Obj.Index3P - LenInd4P;//DecInd1;
        IBP_Alg_Obj.Index3P = IBP_Alg_Obj.Index4P;   ///-DecInd1;
        IBP_Alg_Obj.Index4P = IBP_Alg_Obj.Index4P + LenInd4P;



        if (IBP_Alg_Obj.CntWinSec10 > 3)
        {

            ipp2 = 0;
            for (ipp1 = IBP_Alg_Obj.Index1P; ipp1 < IBP_Alg_Obj.Index4P; ipp1++)
            {
                SysPP[ipp2] = IBP_Alg_Obj.BuffSys[ipp1];
                DiasPP[ipp2] = IBP_Alg_Obj.BuffDias[ipp1];
                PP[ipp2] = IBP_Alg_Obj.BuffPP[ipp1];
                Sys_Sam[ipp2] = IBP_Alg_Obj.BuffSampPP[ipp1];
                ipp2++;
            }

            //IBP_Alg_Obj.PPV_Calc_Tim=IBP_Alg_Obj.CountPPVwin*2000+Sys_Sam[ipp2-1];//// nm new add
            IBP_Alg_Obj.PPV_Calc_Tim = Sys_Sam[ipp2 - 1]; /// nm new del
            IBP_Alg_Obj.LenOfWinPP = ipp2;
            Data_Store.Flag_CalcPPV = 1;


            //PPV3Init=Calc_PPV_Method3(PP,ipp2);
            //PPV5Init=Calc_PPV_Method5(PP,ipp2);
            PPVpInit = Calc_PPV_Methodpicco(PP, ipp2);
            if (PPVpInit > 100 || PPVpInit < 0)
            {
                //Data_Store.PPV_Method3=-1;
                //Data_Store.PPV_Method5=-1;
                Data_Store.PPV_Methodpicco = -1;
                IBP_Alg_Obj.NoiseFlag = 1;
            }
            else
            {
                //Data_Store.PPV_Method3=PPV3Init;
                //Data_Store.PPV_Method5=PPV5Init;
                Data_Store.PPV_Methodpicco = PPVpInit;
            }

            IBP_Alg_Obj.CountPPVwin++;
        }
        IBP_Alg_Obj.WinSec10 = 0;
        IBP_Alg_Obj.ArrIndexPP = 0;
    }


    /////////////////////////////

    if (Data_Store.SystolicP<352 && Data_Store.SystolicP>-100 && Data_Store.DiastolicP<352 && Data_Store.DiastolicP>-100)//&& (IBP_Alg_Obj.WinSec10==0))
    {

        PPV_Calc_Data_Array[IBP_Alg_Obj.ArrIndexPP].ArrSysPP = Data_Store.SystolicP;
        PPV_Calc_Data_Array[IBP_Alg_Obj.ArrIndexPP].ArrDiasPP = Data_Store.DiastolicP;
        PPV_Calc_Data_Array[IBP_Alg_Obj.ArrIndexPP].ArrPP = Data_Store.SystolicP - Data_Store.DiastolicP;
        PPV_Calc_Data_Array[IBP_Alg_Obj.ArrIndexPP].Sys_Sample = IBP_Alg_Obj.CntPP10Sec;///+IBP_Alg_Obj.DelaySamp+1;

        IBP_Alg_Obj.ArrIndexPP++;
        //IBP_Alg_Obj.WinSec10=0;
    }
    /*	IBP_Alg_Obj.CntPP10sec=0;
    IBP_Alg_Obj.Win1sec40++;*/

    //if(IBP_Alg_Obj.CntPP10Sec==Cnt_Win10SecPPV-1)
    //if(IBP_Alg_Obj.WinSec10 !=0)
        //{
            //IBP_Alg_Obj.WinSec10=0;
    //int y=0;

    //}

}

//}

////----------------------------------------------------------------
////Ibp_Analysis::Calc_PPV_Method3(PP,ipp2);
////--------------------------------------------------------------------
/*Int  Ibp_Analysis::Calc_PPV_Method3(Int *PulsePressure,Uchar LenArrPP)
{
Uchar i;
Uchar LenPP;
Int   MaxPP;
Int   MinPP;
Int   DenominatorPPV3;
Float PPV3;
Int   PPfunc[60];
memset(PPfunc,0,sizeof(Int)*60);

LenPP=LenArrPP;
for (i=0; i<LenPP ; i++)
{
PPfunc[i]=PulsePressure[i];
}
 MaxPP=PPfunc[0];
 MinPP=PPfunc[0];
 for (i=0; i<(LenPP-1) ; i++)
 {
 if(PPfunc[i+1]>MaxPP)
 MaxPP=PPfunc[i+1];

 if(PPfunc[i+1]<MinPP)
 MinPP=PPfunc[i+1];
 }

 DenominatorPPV3=MaxPP+MinPP;
 if(DenominatorPPV3==0)
 {
 DenominatorPPV3=1;
 }


 PPV3=((Float(MaxPP-MinPP))/(DenominatorPPV3)*2*100);
 //////PPV3=(PPV3);//// ceil  OR    floor
 //////PPV3=int(PPV3);
Int j=-20;
Char k=j;
 return (Int)PPV3;

}
*/
////-------------------------------------------------------
////Ibp_Analysis::Calc_PPV_Method5(PP,ipp2);
////---------------------------------------------------
/*
Int Ibp_Analysis::Calc_PPV_Method5(Int*PulsePressure ,Uchar LenArrPP)
{

Uchar  i;
Uchar  LenPP;
Float  PPV5;
Int    PPfunc[60];
Lint   SumPP=0;
Float  AbsPP=0;
Float  SigmaAbsPP=0;
Float  MeanSigma;
Float  MeanPP;
Float  DenominatorPPV5=0;
memset(PPfunc,0,sizeof(Int)*60);

LenPP=LenArrPP;
for (i=0; i<LenPP ; i++)
{
PPfunc[i]=PulsePressure[i];
}

 for (i=0; i<LenPP ; i++)
 {
SumPP=SumPP+PPfunc[i];
 }

MeanPP=Float(SumPP)/LenPP;
for (i=0; i<LenPP ; i++)
 {
AbsPP=(PPfunc[i])-MeanPP;
if(AbsPP<0)
{
    AbsPP=(-1)*AbsPP;
}

SigmaAbsPP=SigmaAbsPP+AbsPP;
 }
MeanSigma=Float(SigmaAbsPP)/LenPP;

 DenominatorPPV5=(MeanPP);
 if(DenominatorPPV5==0)
 {
 DenominatorPPV5=1;
 }

PPV5=((MeanSigma))/DenominatorPPV5*100;
//PPV5=(PPV5);//// ceil  OR    floor

return (Int)PPV5;
}
*/
//--------------------------------------------------------
// ----------------  PPV calc with PiCCO Method
//---------------------------------------------------------
Int Ibp_Analysis::Calc_PPV_Methodpicco(Int* PulsePressure, Uchar LenArrPP)
{
    Uchar  i;
    Uchar  j;
    Int    temp = 0;
    Uchar  LenPP;
    Float  MaxPPpicco;
    Float  MinPPpicco;
    Int  PPVpicco;
    Int    PPfunc[LBPPV];
    Lint   SumPP = 0;
    Lint   SumPPmax = 0;
    Lint   SumPPmin = 0;
    Float  MeanPP;
    Float  DenominatorPPVpicco = 0;
    memset(PPfunc, 0, sizeof(PPfunc));


    LenPP = LenArrPP;
    for (i = 0; i < LenPP; i++)
    {
        PPfunc[i] = PulsePressure[i];
    }
    for (j = 0; j < (LenPP - 1); j++)
    {
        for (i = j + 1; i < LenPP; i++)
        {
            if (PPfunc[j] > PPfunc[i])
            {
                temp = PPfunc[j];
                PPfunc[j] = PPfunc[i];
                PPfunc[i] = temp;
            }
        }
    }


    for (i = 0; i < LenPP; i++)
    {
        SumPP = SumPP + PPfunc[i];
    }

    MeanPP = Float(SumPP) / LenPP;

    for (i = 0; i < 4; i++)
    {
        SumPPmin = SumPPmin + PPfunc[i];

    }
    MinPPpicco = Float(SumPPmin) / 4;

    for (i = LenPP - 4; i < LenPP; i++)
    {
        SumPPmax = SumPPmax + PPfunc[i];
    }
    MaxPPpicco = Float(SumPPmax) / 4;


    DenominatorPPVpicco = MeanPP;
    if (DenominatorPPVpicco == 0)
    {
        DenominatorPPVpicco = 1;
    }


    PPVpicco = (Int)(((MaxPPpicco - MinPPpicco)) / DenominatorPPVpicco * 100);

    return PPVpicco;
}

//----------------------------------------------------------------------------------------//
//Ibp_Analysis::Calc_Output_Param(void) instead of(WeightAlgorithm8(void)) for all conditions
//application like WeightAlgorithm
//save signal in array[8] insted of array[4], apply medianfilter 8 and average of 4 middle data of array[8] in medianfilter function
//----------------------------------------------------------------------------------------//
void   Ibp_Analysis::Calc_Output_Param(void)
{
    Uchar   k;
    Float Temp_Num;
    Uint Sys_Arr[8];
    Uint Dias_Arr[8];
    Uint Mean_Arr[8];
    Word Med_Mean4_Sys;
    Word Med_Mean4_Dias;
    Word Med_Mean4_Mean;

    for (k = 0; k < 8; k++)
    {
        Sys_Arr[k] = Ibp_Med_Data_Array[k].Systole;
        Dias_Arr[k] = Ibp_Med_Data_Array[k].Diastole;
        Mean_Arr[k] = Ibp_Med_Data_Array[k].Mean;
    }
    /////////////////////////////////////////////////

    if ((Data_Store.Label < 3) || (Data_Store.Label == 6) || (Data_Store.Label == 7))
    {

        Med_Mean4_Sys = Param_MedianFilter(Sys_Arr, Param_MEDIAN_FILTER_ORDER);
        Med_Mean4_Dias = Param_MedianFilter(Dias_Arr, Param_MEDIAN_FILTER_ORDER);

        Temp_Num = 0;
        Data_Store.Systolic = 0;

        Temp_Num = (Float)Med_Mean4_Sys;
        Temp_Num -= Data_Store.Zero_Offset;
        Temp_Num *= Data_Store.Calib_Coeff;
        Temp_Num /= Data_16_Cof;
        Temp_Num += 0.5;///make round number
        if ((Int)Temp_Num > 300)
        {
            Data_Store.Systolic = 352;
        }
        else if ((Int)Temp_Num < -50)
        {
            Data_Store.Systolic = -100;
        }
        else
        {
            Data_Store.Systolic = (Word)Temp_Num;//////////systolic
        }
        Temp_Num = 0;
        Data_Store.Diastolic = 0;
        Temp_Num = (Float)Med_Mean4_Dias;
        Temp_Num -= Data_Store.Zero_Offset;
        Temp_Num *= Data_Store.Calib_Coeff;
        Temp_Num /= Data_16_Cof;
        Temp_Num += 0.5;////////////////make round number
        if ((Int)Temp_Num > 300)
        {
            Data_Store.Diastolic = 352;
        }
        else if ((Int)Temp_Num < -50)
        {
            Data_Store.Diastolic = -100;
        }
        else
        {
            Data_Store.Diastolic = (Word)Temp_Num;////////diastolic
        }
    }

    else
    {
        Data_Store.Systolic = 9999;
        Data_Store.Diastolic = 9999;
        Data_Store.RToR = -1;
    }

    Med_Mean4_Mean = Param_MedianFilter(Mean_Arr, Param_MEDIAN_FILTER_ORDER);
    Temp_Num = 0;
    Temp_Num = (Float)Med_Mean4_Mean;
    Temp_Num -= Data_Store.Zero_Offset;
    Temp_Num *= Data_Store.Calib_Coeff;
    Temp_Num /= Data_16_Cof;
    Temp_Num += 0.5;/////////////make round number

    if ((Int)Temp_Num > 300)
    {
        Data_Store.Mean = 352;
    }
    else if ((Int)Temp_Num < -50)
    {
        Data_Store.Mean = -100;
    }
    else
    {
        Data_Store.Mean = (Word)Temp_Num;////mean
    }

    ///////////////////////////////////DISCONNECTION ALARM

    if (Data_Store.Flag_DisCathAlarm == 1 && IBP_Alg_Obj.StartPulse == 1 && IBP_Alg_Obj.CountDisconn > 20 && (Data_Store.Label == 1 || Data_Store.Label == 0) && Data_Store.Mean < 10 && Data_Store.Flag & 0x10) //20*250msec=5 sec
    {
        Data_Store.Flag |= 0x12;  // Set ART Cath Disconnected Flag
        Data_Store.Flag &= 0xF7;  // clear Search Flag
    }

    if (Data_Store.Flag & 0x10 || Data_Store.Flag & 0x12) // if Static Pressure Flag or Disconnection Flag is set
    {
        Data_Store.Systolic = 9999;
        Data_Store.Diastolic = 9999;
    }
    // Static Message or Disconnected art catheter
    if ((Data_Store.Flag & 0x10) || Data_Store.Flag & 0x12 || (Data_Store.Systolic == 352 || Data_Store.Systolic == -100) || (Data_Store.Diastolic == 352 || Data_Store.Diastolic == -100))
    {
        // Pulse Rate
        Data_Store.RToR = -1;
    }


}
//----------------------------------------------------------------------------------------//
//					           Ibp_Analysis::StaticPre(void)
//----------------------------------------------------------------------------------------//
Uchar Ibp_Analysis::StaticPre(void)
{

    Uint	min = 0xffff;
    Uint	max = 0;
    Uint	i;
    Int     TempIndex;
    Uint	StaticPressure = (Uint)(3 * Data_16_Cof);


    if (++IBP_Alg_Obj.StaticPreCnt >= StepStatic)
    {
        for (i = 0; i < TimeStatic; i++)
        {
            /*if(IBP_Alg_Obj.Buffer[(IBP_Alg_Obj.BufferIndex+Signal_Buffer_Width-i)%Signal_Buffer_Width]>=max)
            {
                max = IBP_Alg_Obj.Buffer[(IBP_Alg_Obj.BufferIndex+Signal_Buffer_Width-i)%Signal_Buffer_Width];
            }
            if(IBP_Alg_Obj.Buffer[(IBP_Alg_Obj.BufferIndex+Signal_Buffer_Width-i)%Signal_Buffer_Width]<=min)
            {
                min = IBP_Alg_Obj.Buffer[(IBP_Alg_Obj.BufferIndex+Signal_Buffer_Width-i)%Signal_Buffer_Width];
            }*/

            TempIndex = IBP_Alg_Obj.BufferIndex - i;
            if (TempIndex < 0)
            {
                TempIndex += Signal_Buffer_Width;
            }
            if (IBP_Alg_Obj.Buffer[TempIndex] >= max)
            {
                max = IBP_Alg_Obj.Buffer[TempIndex];
            }
            if (IBP_Alg_Obj.Buffer[TempIndex] <= min)
            {
                min = IBP_Alg_Obj.Buffer[TempIndex];
            }

        }
        if ((max - min) < StaticPressure)
        {
            IBP_Alg_Obj.StaticPreRet = 1;
            IBP_Alg_Obj.CountDisconn += 1;//for disconnection alarm
        }
        else
        {
            IBP_Alg_Obj.StaticPreRet = 0;
            IBP_Alg_Obj.CountDisconn = 0;///end of disconnection flag //n mahmudi add
        }
        IBP_Alg_Obj.MeanStatic = (Uint)(((Lint)max + min) / 2);
        IBP_Alg_Obj.StaticPreCnt = 0;
        //IBP_Alg_Obj.MeanStaticmmHg=(Uint)((((Float (IBP_Alg_Obj.MeanStatic))-Data_Store.Zero_Offset)*Data_Store.Calib_Coeff)/Data_16_Cof) +0.5;

    }
    return(IBP_Alg_Obj.StaticPreRet);
}
//////////////////////////////////////////////////
Int Ibp_Analysis::Beat_Detect(Int datum, Uchar init)
{
    Int fdatum = 0;
    Int	SYSDelay = 0;
    Int	NewPeak = 0;
    Int	aPeak = 0;
    Int	i;
    Int	Delay = 0;
    Int	FILTER_DELAY = FILTER_DELAY_ART;
    Uchar t;

    /*	Initialize all buffers to 0 on the first call.	*/
    if (init)
    {
        for (i = 0; i < 8; ++i)
        {
            IBP_Alg_Obj.RrBuf[i] = 400;//IBP_MS1000 ;/* and S-to-S interval buffer. */
            IBP_Alg_Obj.SysBuf[i] = 0;
            IBP_Alg_Obj.Ibp_Hr_Array[i] = 9999;
        }
        IBP_Alg_Obj.rrcount = 0;
        IBP_Alg_Obj.CntOmit = 0;
        IBP_Alg_Obj.FlagHR = On;
        IBP_Alg_Obj.SpkCnt = 0;
        IBP_Alg_Obj.Count = 0;
        IBP_Alg_Obj.SbPeak = Data_LO;
        IBP_Alg_Obj.Dias = Data_HI;
        IBP_Alg_Obj.InitBlank = 0;
        IBP_Alg_Obj.InitMax = 0;
        IBP_Alg_Obj.PreBlankCnt = 0;
        IBP_Alg_Obj.SbCount = IBP_MS1400 + IBP_MS10;
        SYSFilter(0, 1);	/* initialize filters. */
        Peak(0, 1);
    }
    else
    {
        switch (Data_Store.Label)
        {
        case 2:  // PAP
            FILTER_DELAY = FILTER_DELAY_PAP;
            IBP_Alg_Obj.TH = (Float)THPAP;
            break;
        default: // IBP , ART , LVP , RVP
            IBP_Alg_Obj.TH = (Float)THART;
        }
        //datum=datum-(Data_Store.Zero_Offset/4);

        fdatum = SYSFilter(datum, 0);	/* Filter data. */

        if (fdatum <= IBP_Alg_Obj.Dias)
        {
            IBP_Alg_Obj.Dias = fdatum;
        }

        /* Wait until normal detector is ready before calling early detections. */
        aPeak = Peak(fdatum, 0);

        // Hold any peak that is detected for 250 ms
        // in case a bigger one comes along.  There
        // can only be one SYS complex in any 250 ms window.

        NewPeak = 0;
        if (aPeak && !IBP_Alg_Obj.PreBlankCnt)			// If there has been no peak for 250 ms
        {										// save this one and start counting.
            IBP_Alg_Obj.TempPeak = aPeak;
            IBP_Alg_Obj.PreBlankCnt = PRE_BLANK;			// MS250
            IBP_Alg_Obj.DelayTemp = IBP_Alg_Obj.CounterT;
        }
        else if (!aPeak && IBP_Alg_Obj.PreBlankCnt)	// If we have held onto a peak for
        {										// 200 ms pass it on for evaluation.
            if (--IBP_Alg_Obj.PreBlankCnt == 0)
            {
                NewPeak = IBP_Alg_Obj.TempPeak;
                Delay = IBP_Alg_Obj.DelayTemp;
            }
        }
        else if (aPeak)							// If we were holding a peak, but
        {										// this ones bigger, save it and
            if (aPeak > IBP_Alg_Obj.TempPeak)				// start counting to 250 ms again.
            {
                IBP_Alg_Obj.TempPeak = aPeak;
                IBP_Alg_Obj.PreBlankCnt = PRE_BLANK; // IBP_MS250
                IBP_Alg_Obj.DelayTemp = IBP_Alg_Obj.CounterT;
            }
            else if (--IBP_Alg_Obj.PreBlankCnt == 0)
            {
                NewPeak = IBP_Alg_Obj.TempPeak;
                Delay = IBP_Alg_Obj.DelayTemp;
            }
        }

        /* Initialize the SYS peak buffer with the first eight 	*/
        /* local maximum peaks detected.						*/
        /*......................    1   ...............................................*/
        if (IBP_Alg_Obj.SpkCnt < 8)
        {
            IBP_Alg_Obj.Count++;
            if (NewPeak != 0)
            {
                IBP_Alg_Obj.Count = CNT_INI;
            }
            if (++IBP_Alg_Obj.InitBlank == IBP_MS1000)
            {
                IBP_Alg_Obj.InitBlank = 0;
                if (IBP_Alg_Obj.InitMax == 0)
                {
                    IBP_Alg_Obj.SysBuf[IBP_Alg_Obj.SpkCnt++] = IBP_Alg_Obj.Dias;
                    IBP_Alg_Obj.SysBuf[IBP_Alg_Obj.SpkCnt] = IBP_Alg_Obj.Dias;
                }
                else
                {
                    IBP_Alg_Obj.SysBuf[IBP_Alg_Obj.SpkCnt++] = (Int)(IBP_Alg_Obj.Dias + IBP_Alg_Obj.TH * (IBP_Alg_Obj.InitMax - IBP_Alg_Obj.Dias));
                    IBP_Alg_Obj.SysBuf[IBP_Alg_Obj.SpkCnt] = (Int)(IBP_Alg_Obj.Dias + IBP_Alg_Obj.TH * (IBP_Alg_Obj.InitMax - IBP_Alg_Obj.Dias));
                }
                IBP_Alg_Obj.InitMax = 0;
                IBP_Alg_Obj.Dias = Data_HI;
                Data_Store.Flag |= 0x08;  // Set Search Flag
                ////////////////////;;;;
                ++IBP_Alg_Obj.SpkCnt;
                if (IBP_Alg_Obj.SpkCnt == 8)
                {
                    Data_Store.Flag &= 0xF7;// clear Search Flag
                    ////////////////////;;;;
                    IBP_Alg_Obj.Det_Thresh_Ret = Median(IBP_Alg_Obj.SysBuf, 8);
                    IBP_Alg_Obj.Det_Thresh = IBP_Alg_Obj.Det_Thresh_Ret;// Median( IBP_Alg_Obj.SysBuf, 8 ) ;
                    IBP_Alg_Obj.RrMedian = IBP_MS1000;
                    IBP_Alg_Obj.SbCount = IBP_MS1400 + IBP_MS10;
                    IBP_Alg_Obj.Count = CNT_INI;
                    IBP_Alg_Obj.SbPeak = Data_LO;
                    ////////////////////////
                    for (t = 0; t < Data_Array_Length; t++)
                    {
                        IbpTempDataArray[t].Systole = 0;
                    }
                    ThrRsh = 0;
                    ////////////////////////

                }//if(IBP_Alg_Obj.SpkCnt == 8)
            }//if(++IBP_Alg_Obj.InitBlank == IBP_MS1000)

            if (NewPeak > IBP_Alg_Obj.InitMax)
            {
                IBP_Alg_Obj.InitMax = NewPeak;
            }

        }//if( IBP_Alg_Obj.SpkCnt < 8 )
        else	/* Else test for a SYS. */
        {
            ++IBP_Alg_Obj.Count;
            if (NewPeak != 0)
            {

                // Classify the beat as a SYS complex
                // if the peak is larger than the detection threshold.

                if (NewPeak > IBP_Alg_Obj.Det_Thresh)
                {

                    memmove(&IBP_Alg_Obj.SysBuf[1], IBP_Alg_Obj.SysBuf, MEMMOVELEN);
                    IBP_Alg_Obj.SysBuf[0] = (Int)(IBP_Alg_Obj.Dias + IBP_Alg_Obj.TH * (NewPeak - IBP_Alg_Obj.Dias));
                    IBP_Alg_Obj.Det_Thresh = Median(IBP_Alg_Obj.SysBuf, 8);
                    //IBP_Alg_Obj.Det_Thresh_Ret= (Int)((Float)(IBP_Alg_Obj.Det_Thresh-IBP_Alg_Obj.Dias)/2.2)+IBP_Alg_Obj.Dias;
                    IBP_Alg_Obj.Det_Thresh_Ret = (Int)((Float)(IBP_Alg_Obj.Det_Thresh - IBP_Alg_Obj.Dias) / 2) + IBP_Alg_Obj.Dias;
                    memmove(&IBP_Alg_Obj.RrBuf[1], IBP_Alg_Obj.RrBuf, MEMMOVELEN);
                    IBP_Alg_Obj.RrBuf[0] = IBP_Alg_Obj.Count - CNT_INI;
                    IBP_Alg_Obj.RrMedian = Median(IBP_Alg_Obj.RrBuf, 8);
                    IBP_Alg_Obj.SbCount = (Int)((1.4 * IBP_Alg_Obj.RrMedian) + CNT_INI);


                    IBP_Alg_Obj.Count = CNT_INI;
                    IBP_Alg_Obj.SbPeak = Data_LO;
                    SYSDelay = FILTER_DELAY + Delay;
                    IBP_Alg_Obj.InitBlank = 0;
                    IBP_Alg_Obj.InitMax = 0;
                    IBP_Alg_Obj.ResetCount = 0;

                    IBP_Alg_Obj.SerachMsgCnt = 0;

                    Data_Store.Flag &= 0xF7;  // Clear Search Flag if Peak is detected
                    IBP_Alg_Obj.Dias = Data_HI;
                }
                // If a peak isn't a sys , Store the peak for possible search back.
                else
                {
                    if ((NewPeak > IBP_Alg_Obj.SbPeak) && ((IBP_Alg_Obj.Count - CNT_INI) >= IBP_MS360))
                    {
                        IBP_Alg_Obj.SbPeak = NewPeak;
                        IBP_Alg_Obj.DelayBack = Delay;
                        IBP_Alg_Obj.SbLoc = IBP_Alg_Obj.Count - CNT_INI;
                    }
                }
            }
            /* Test for search back condition.  If a SYS is found in  */
            /* search back update the SYS buffer and det_thresh.      */

            if ((IBP_Alg_Obj.SbPeak > IBP_Alg_Obj.Det_Thresh_Ret) && (IBP_Alg_Obj.Count > IBP_Alg_Obj.SbCount))
            {
                memmove(&IBP_Alg_Obj.SysBuf[1], IBP_Alg_Obj.SysBuf, MEMMOVELEN);
                IBP_Alg_Obj.SysBuf[0] = (Int)(IBP_Alg_Obj.Dias + IBP_Alg_Obj.TH * (IBP_Alg_Obj.SbPeak - IBP_Alg_Obj.Dias));
                IBP_Alg_Obj.Det_Thresh = Median(IBP_Alg_Obj.SysBuf, 8);
                memmove(&IBP_Alg_Obj.RrBuf[1], IBP_Alg_Obj.RrBuf, MEMMOVELEN);
                IBP_Alg_Obj.RrBuf[0] = IBP_Alg_Obj.SbLoc;

                IBP_Alg_Obj.RrMedian = Median(IBP_Alg_Obj.RrBuf, 8);
                IBP_Alg_Obj.SbCount = (Int)(1.4 * IBP_Alg_Obj.RrMedian) + CNT_INI;
                SYSDelay = IBP_Alg_Obj.Count - IBP_Alg_Obj.SbLoc;
                IBP_Alg_Obj.Count = SYSDelay;// IBP_Alg_Obj.Count - IBP_Alg_Obj.SbLoc ;
                SYSDelay += (IBP_Alg_Obj.DelayBack + FILTER_DELAY - CNT_INI);

                IBP_Alg_Obj.SbPeak = Data_LO;
                IBP_Alg_Obj.InitBlank = 0;
                IBP_Alg_Obj.InitMax = 0;
                IBP_Alg_Obj.ResetCount = 0;
                IBP_Alg_Obj.Dias = Data_HI;

                IBP_Alg_Obj.SerachMsgCnt = 0;
                //;
                Data_Store.Flag &= 0xF7;// clear Search Flag
            }
        }
        /*.................................  1  .......................................*/
        /*.................................  2  .......................................*/

        // In the background estimate threshold to replace adaptive threshold
        // if eight seconds elapses without a SYS detection.

        if (IBP_Alg_Obj.SpkCnt == 8)
        {
            if (++IBP_Alg_Obj.InitBlank == IBP_MS1000)
            {
                IBP_Alg_Obj.InitBlank = 0;
                if (IBP_Alg_Obj.InitMax == 0)
                {                 // 4 S after arrive
                    IBP_Alg_Obj.ResetBuff[IBP_Alg_Obj.ResetCount++] = IBP_Alg_Obj.Dias;
                    IBP_Alg_Obj.ResetBuff[IBP_Alg_Obj.ResetCount] = IBP_Alg_Obj.Dias;
                }
                else
                {
                    IBP_Alg_Obj.ResetBuff[IBP_Alg_Obj.ResetCount++] = (Int)(IBP_Alg_Obj.Dias + IBP_Alg_Obj.TH * (IBP_Alg_Obj.InitMax - IBP_Alg_Obj.Dias));
                    IBP_Alg_Obj.ResetBuff[IBP_Alg_Obj.ResetCount] = (Int)(IBP_Alg_Obj.Dias + IBP_Alg_Obj.TH * (IBP_Alg_Obj.InitMax - IBP_Alg_Obj.Dias));
                }
                IBP_Alg_Obj.InitMax = 0;
                IBP_Alg_Obj.Dias = Data_HI;

                if (++IBP_Alg_Obj.SerachMsgCnt >= 5)
                {
                    Data_Store.Flag |= 0x08;// Set Search Flag
                }

                ++IBP_Alg_Obj.ResetCount;
                // Reset threshold if it has been 8 seconds without
                // a detection.
                if (IBP_Alg_Obj.ResetCount == 8)
                {
                    for (i = 0; i < 8; ++i)
                    {
                        IBP_Alg_Obj.SysBuf[i] = IBP_Alg_Obj.ResetBuff[i];
                    }
                    IBP_Alg_Obj.Det_Thresh_Ret = Median(IBP_Alg_Obj.ResetBuff, 8);
                    IBP_Alg_Obj.Det_Thresh = IBP_Alg_Obj.Det_Thresh_Ret; //Median( IBP_Alg_Obj.ResetBuff, 8 ) ;
                    IBP_Alg_Obj.RrMedian = IBP_MS1000;
                    IBP_Alg_Obj.SbCount = IBP_MS1400 + IBP_MS10;
                    IBP_Alg_Obj.InitBlank = 0;
                    IBP_Alg_Obj.InitMax = 0;
                    IBP_Alg_Obj.ResetCount = 0;
                    IBP_Alg_Obj.Dias = Data_HI;
                    IBP_Alg_Obj.SbPeak = Data_LO;
                    IBP_Alg_Obj.Count = CNT_INI;
                    IBP_Alg_Obj.Max = Data_LO;
                    IBP_Alg_Obj.ThPeak = Data_LO;
                    IBP_Alg_Obj.ThPeak1 = Data_LO;
                    //IBP_Alg_Obj.rrcount=0;
                    ////////////////////////
                    for (t = 0; t < Data_Array_Length; t++)
                    {
                        IbpTempDataArray[t].Systole = 0;
                    }
                    ThrRsh = 0;
                    ////////////////////////
                }
            }
            if (NewPeak > IBP_Alg_Obj.InitMax)
            {
                IBP_Alg_Obj.InitMax = NewPeak;
            }
        }
    }
    /*.................................  2  .......................................*/

    return(SYSDelay);
}

//----------------------------------------------------------------------------------------//
//					             Ibp_Analysis::Peak
//----------------------------------------------------------------------------------------//
/**************************************************************
* peak() takes a datum as input and returns a peak height
* when the signal returns to half its peak height
**************************************************************/
Int Ibp_Analysis::Peak(Int datum, Uchar init)
{
    Word Pk = 0;
    //Char Thr=ThersholdART;
    if (IBP_Alg_Obj.CounterT > 400)
    {
        IBP_Alg_Obj.CounterT = 0;
    }
    if (init)
    {
        IBP_Alg_Obj.Max = Data_LO;
        IBP_Alg_Obj.ThPeak = Data_LO;
        IBP_Alg_Obj.ThPeak1 = Data_LO;
        IBP_Alg_Obj.CounterT = 0;
        IBP_Alg_Obj.LastDatum = 0;
    }
    else
    {
        IBP_Alg_Obj.CounterT++;
        //	if(Data_Store.Label==2)
        //	Thr=ThersholdPAP;
        if ((datum > IBP_Alg_Obj.LastDatum/*+Thr*/) && (datum > IBP_Alg_Obj.Max))
        {
            IBP_Alg_Obj.Max = datum;
            if (Data_Store.Data_16)
            {
                IBP_Alg_Obj.ThPeak = (Int)(IBP_Alg_Obj.Max - 3 * (Data_16_Cof / 4));  // equal 3 mmHg
                IBP_Alg_Obj.ThPeak1 = (Int)(IBP_Alg_Obj.Dias + .8 * (Float)(IBP_Alg_Obj.Max - IBP_Alg_Obj.Dias));  //
            }
            else
            {
                IBP_Alg_Obj.ThPeak = (Int)(IBP_Alg_Obj.Max - 3 * Data_16_Cof);      // equal 3 mmHg
                IBP_Alg_Obj.ThPeak1 = (Int)(IBP_Alg_Obj.Dias + .8 * (Float)(IBP_Alg_Obj.Max - IBP_Alg_Obj.Dias));  //
            }
            IBP_Alg_Obj.CounterT = 0;
        }
        //else if(datum <IBP_Alg_Obj.ThPeak)
        else if ((datum < IBP_Alg_Obj.ThPeak) && (datum < IBP_Alg_Obj.ThPeak1))
        {
            Pk = IBP_Alg_Obj.Max;
            IBP_Alg_Obj.Max = Data_LO;
            IBP_Alg_Obj.ThPeak = Data_LO;
            IBP_Alg_Obj.ThPeak1 = Data_LO;
        }
        IBP_Alg_Obj.LastDatum = datum;
    }
    return(Pk);
}


//----------------------------------------------------------------------------------------//
//					             Ibp_Analysis::Median
//----------------------------------------------------------------------------------------//
/********************************************************************
median returns the median of an array of integers.
********************************************************************/
Int Ibp_Analysis::Median(Int* Array, Int datnum)
{
    Word Sum = 0;
    Word i;
    for (i = 0; i < datnum; ++i)
        Sum += Array[i];
    Sum /= datnum;
    return((Int)Sum);
}
//----------------------------------------------------------------------------------------//
//					             Ibp_Analysis::SYSFilter
//----------------------------------------------------------------------------------------//
Int Ibp_Analysis::SYSFilter(Int datum, Uchar init)
{
    Int fdatum = 0;
    //static Int XXX=0;
    if (init)
    {
        init_iir2_filter(&IIR_LP_10Hz, -3197, 1313, 41, 82, 41, 0);//Data_Store.Zero_Offset>>2
        init_iir2_filter(&IIR_LP_5Hz, -3643, 1640, 11, 23, 11, 0);
        HpFilter(0, 1);
    }
    else
    {
        if (Data_Store.Label == 2)  // PAP
        {  /* 5.1 Hz*/

            fdatum = (Int)iir2_filter(&IIR_LP_5Hz, datum, 0);

        }
        else
        {

            fdatum = (Int)iir2_filter(&IIR_LP_10Hz, datum, 0);
        }
        fdatum = HpFilter(fdatum, 0);

    }
    O_Param.Fdatum_After_Hp_Lp = fdatum;
    return(fdatum);
}



//----------------------------------------------------------------------------------------//
//					             Ibp_Analysis::SYSFilter
//----------------------------------------------------------------------------------------//
/*************************************************************************
*  hpfilter() implements the digital filter represented by the difference
*  equation:
* 	y[n] = 1.9802 * y[n-1] - 0.9804 * y[n-2]  + 0.97881 * x[n] - 1.9576 * x[n-1] + 0.97881 * x[n-2]
*
*	Note that the filter delay is 2
*
**************************************************************************/

Int  Ibp_Analysis::HpFilter(Int datum, Uchar init)
{                // X(t) X(t-1) Y(t-1)
    Int CofNum[3] = { 1016,-1016,1008 };
    Word Yt = 0;
    Char t;

    if (init)
    {
        IBP_Alg_Obj.BuffHp[0] = 0;//Data_Store.Zero_Offset>>2;;//Data_Store.Zero_Offset>>2;
        IBP_Alg_Obj.BuffHp[2] = 0;//Data_Store.Zero_Offset>>2;
    }
    else
    {

        IBP_Alg_Obj.BuffHp[1] = IBP_Alg_Obj.BuffHp[0];
        IBP_Alg_Obj.BuffHp[0] = datum;
        Yt = 0;
        for (t = 0; t < 2; t++)
        {
            Yt += (Word)CofNum[t] * IBP_Alg_Obj.BuffHp[t];
        }

        //IBP_Alg_Obj.BuffHp[2]=Yt>>10;

        Yt += ((Word)CofNum[2] * IBP_Alg_Obj.BuffHp[2]) >> 10;////// a>>10 : rightshift 10 : a/(2^10)
        IBP_Alg_Obj.BuffHp[2] = Yt;

        //Yt=IBP_Alg_Obj.BuffHp[2];

    }
    return  (Int)(Yt >> 10);
}

/*************************************************************************
*  HpFilterAS implements the 0.1 Digital Filter to Autoscale the signal when
"Auto scale always on" is selected by the user
*************************************************************************/
Int  Ibp_Analysis::HpFilterAs(Int datum, Uchar init)
{                // X(t) X(t-1) Y(t-1)
    Int CofNum[3] = { 1022,-1022,1021 };
    Word Yt = 0;
    Char t;

    if (init)
    {
        IBP_Alg_Obj.BuffHpAs[0] = 0;//Data_Store.Zero_Offset>>2;;//Data_Store.Zero_Offset>>2;
        IBP_Alg_Obj.BuffHpAs[2] = 0;//Data_Store.Zero_Offset>>2;
    }
    else
    {

        IBP_Alg_Obj.BuffHpAs[1] = IBP_Alg_Obj.BuffHpAs[0];
        IBP_Alg_Obj.BuffHpAs[0] = datum;
        Yt = 0;
        for (t = 0; t < 2; t++)
        {
            Yt += (Word)CofNum[t] * IBP_Alg_Obj.BuffHpAs[t];
        }

        Yt += ((Word)CofNum[2] * IBP_Alg_Obj.BuffHpAs[2]) >> 10;
        IBP_Alg_Obj.BuffHpAs[2] = Yt;

    }
    return  (Int)(Yt >> 10);
}

/********************************************************************
median returns average of 4 element of array(arr[2-5]) after it sort an array of integers.
It uses a slow sort algorithm, but these arrays are small, so it hardly matters.  (new)
********************************************************************/

Int Ibp_Analysis::Mean(Int* array, Int datnum)
{
    Int i;
    Int	j;
    Int	k;
    Int	temp;
    Int	sort[20];
    Lint sum;
    for (i = 0; i < datnum; ++i)
    {
        sort[i] = array[i];
    }
    for (i = 0; i < datnum; ++i)
    {
        temp = sort[i];
        for (j = 0; (temp < sort[j]) && (j < i); ++j);
        for (k = i - 1; k >= j; --k)
        {
            sort[k + 1] = sort[k];
        }
        sort[j] = temp;
    }
    datnum /= 4;
    for (i = datnum, sum = 0; i < (datnum * 3); i++)
    {
        sum += sort[i];
    }
    sum /= (datnum * 2);

    //	if(sum<25)
    //	 sum=-1;
    //	else if(sum>240)
    //	sum=351;
    return (Int)sum;
}

///////////////////////////////////////////////////////////////////////////////////////////
// The function implements a median filter and returns the filtered data
// data : input data
// order: order of the filter
// Buff: the buffer that holds the data (must have the same length of the order
// Note: the input and output data are Uint
///////////////////////////////////////////////////////////////////////////////////////////

Uint Ibp_Analysis::Sig_MedianFilter(Uint Data, Uchar Order, Uint* Buff)
{
    Char  i, j;
    Uint  temp;
    Uint  sort[Sig_MEDIAN_FILTER_ORDER];
    Uint  Median_Data;

    temp = Buff[Order - 1];
    for (i = 1; i < Order; i++)
    {
        j = Order - i;
        Buff[j] = Buff[j - 1];
    }
    Buff[0] = Data;
    temp = 0;

    for (i = 0; i < Order; i++)
    {
        sort[i] = Buff[i];
    }
    for (j = 0; j < (Order - 1); j++)
    {
        for (i = j + 1; i < Order; i++)
        {
            if (sort[j] > sort[i])
            {
                temp = sort[j];
                sort[j] = sort[i];
                sort[i] = temp;
            }
        }
    }
    Median_Data = sort[Order / 2];
    return Median_Data;
}
//////////////////////////////////////////////-------------------------------------------------------
Word Ibp_Analysis::Param_MedianFilter(Uint* Param_array, Uchar Med_Order)
{
    Char  i, j;
    Uint  k;
    Uint  L1, L2;
    Uint  Mean_Data_Num;
    Uint  temp;
    Uint  sortm[Param_MEDIAN_FILTER_ORDER];
    Word  Median_Mean_Data;
    Word  Med_Sum;

    for (i = 0; i < Med_Order; i++)
    {
        sortm[i] = Param_array[i];
    }
    for (j = 0; j < (Med_Order - 1); j++)
    {
        for (i = j + 1; i < Med_Order; i++)
        {
            if (sortm[j] > sortm[i])
            {
                temp = sortm[j];
                sortm[j] = sortm[i];
                sortm[i] = temp;
            }
        }
    }
    L1 = Med_Order / 4;
    L2 = 3 * Med_Order / 4;
    Mean_Data_Num = Med_Order / 2;
    Med_Sum = 0;
    for (k = L1; k < L2; k++)
    {
        Med_Sum += ((Word)sortm[k]);
    }
    Median_Mean_Data = (Med_Sum / Mean_Data_Num);
    return Median_Mean_Data;
}
//----------------------------------------------------------------------------------------//
//					         Ibp_Analysis::init_iir_filter
//----------------------------------------------------------------------------------------//
void Ibp_Analysis::init_iir2_filter(FILT_IIR2_STRUCT* iir2_ptr, Int a1, Int a2, Int b0, Int b1, Int b2, Uint InitVal)
{
    iir2_ptr->a1 = a1;
    iir2_ptr->a2 = a2;
    iir2_ptr->b0 = b0;
    iir2_ptr->b1 = b1;
    iir2_ptr->b2 = b2;

    iir2_ptr->x_n1 = InitVal;
    iir2_ptr->x_n2 = InitVal;
    iir2_ptr->y_n1 = InitVal;
    iir2_ptr->y_n2 = InitVal;
}
void Ibp_Analysis::init_iir_filter(FILT_IIR_STRUCT* iir2_ptr, Int a1, Int b0, Int b1, Int InitVal)
{
    iir2_ptr->a1 = a1;
    iir2_ptr->b0 = b0;
    iir2_ptr->b1 = b1;

    iir2_ptr->x_n1 = InitVal;
    iir2_ptr->y_n1 = InitVal;
}
//----------------------------------------------------------------------------------------//
//					            Ibp_Analysis::iir2_filter
//----------------------------------------------------------------------------------------//
Int  Ibp_Analysis::iir_filter(FILT_IIR_STRUCT* iir, Int x_n, Uchar init)
{
    Word        acc;    /* 64-bit accumulator */
    Int        lsw;    /* least significant word */
    Int		  msw;    /* most significant word */
    Word        p;      /* product */


    if (init == 1)
    {
        iir->x_n1 = x_n;
        iir->y_n1 = x_n << IIR_SCALE_FACTOR;
        return 0;
    }//else
    {

        /********************************************************************
                    acc = x(n-1)*b1
                    x(n-1) = x(n)
        ********************************************************************/
        acc = (Word)iir->b1 * iir->x_n1;
        iir->x_n1 = x_n;

        /********************************************************************
                    acc = acc +	x(n)*b0
        ********************************************************************/
        acc += (Word)iir->b0 * x_n;

        /********************************************************************
                    acc = acc -	y(n-1)*a1
        ********************************************************************/
        lsw = (Int)((iir->y_n1) & IIR_MASK);
        msw = (Int)((Word)iir->y_n1 >> IIR_SCALE_FACTOR);
        p = lsw * iir->a1;
        p = (Word)(p >> IIR_SCALE_FACTOR) + (Word)msw * iir->a1;
        acc -= p;

        /********************************************************************
                    y(n-1) = y(n)
        ********************************************************************/

        iir->y_n1 = acc;

        return ((Int)(acc >> IIR_SCALE_FACTOR));
    }
}

//----------------------------------------------------------------------------------------//
//					            Ibp_Analysis::iir2_filter
//----------------------------------------------------------------------------------------//
Uint  Ibp_Analysis::iir2_filter(FILT_IIR2_STRUCT* iir, Uint x_n, Uchar init)
{
    Word        acc;    /* 32-bit accumulator */
    Word        lsw;    /* least significant word */
    Uint		  msw;    /* most significant word */
    Word        p;      /* product */

    if (init == 1)
    {
        iir->x_n1 = x_n;
        iir->x_n2 = x_n;
        iir->y_n1 = x_n << IIR_SCALE_FACTOR;
        iir->y_n2 = x_n << IIR_SCALE_FACTOR;
        return 0;
    }
    //else
    {
        /********************************************************************
                    acc = x(n-2)*b2
                    x(n-2) = x(n-1)
        ********************************************************************/

        acc = (Word)iir->b2 * iir->x_n2;
        iir->x_n2 = iir->x_n1;

        /********************************************************************
                    acc = acc +	x(n-1)*b1
                    x(n-1) = x(n)
        ********************************************************************/
        acc += (Word)iir->b1 * iir->x_n1;
        iir->x_n1 = x_n;

        /********************************************************************
                    acc = acc +	x(n)*b0
        ********************************************************************/
        acc += (Word)iir->b0 * x_n;

        /********************************************************************
                    acc = acc -	y(n-2)*a2
                    y(n-2) = y(n-1)
        ********************************************************************/

        lsw = (Word)((iir->y_n2) & IIR_MASK);
        msw = (Uint)((Uword)iir->y_n2 >> IIR_SCALE_FACTOR);
        iir->y_n2 = iir->y_n1;
        p = lsw * iir->a2;
        p = (Word)((Int)((Uword)p >> IIR_SCALE_FACTOR)) + (Word)msw * iir->a2;
        acc -= p;
        /********************************************************************
                    acc = acc -	y(n-1)*a1
        ********************************************************************/
        lsw = (Word)((iir->y_n2) & IIR_MASK);
        msw = (Int)((Uword)iir->y_n1 >> IIR_SCALE_FACTOR);
        p = lsw * iir->a1;
        p = (Word)((Int)((Uword)p >> IIR_SCALE_FACTOR)) + (Word)msw * iir->a1;
        acc -= p;

        /********************************************************************
                    y(n-1) = y(n)
        ********************************************************************/

        iir->y_n1 = acc;

        return ((Uint)((Uword)acc >> IIR_SCALE_FACTOR));
    }
}

////////////////////////////////////////////////
Uint  Ibp_Analysis::Notchfilt50(FILT_NOTCH_STRUCT* notch, Uint datum)
{
    char dt = 0;
    Word acc = 0;

    if (++notch->Cnt >= 4)
    {
        notch->Cnt = 0;
    }
    notch->Buff[notch->Cnt] = datum;

    while (dt < 4)
    {
        acc += notch->Buff[dt];
        dt++;
    }
    acc = acc >> 2;

    return((Uint)acc);
}

