#ifndef MODULEALARM_H
#define MODULEALARM_H
#include "qobject.h"
#include <enumeration/ealarm.h>

class moduleAlarm
{

public:
    moduleAlarm();

    struct output
        {
            int acknowledged = EnumALARM::ACKNOWLEDGED_NONE;
            bool blinking = false;
            int conditionIndex = -1;
            float alarmParameterValue = -1;
            float alarmParameterLimLow= -1;
            float alarmParameterLimHigh= -1;
            int physioAlarmSituation= -1;       // high/low
            int alarmLevel = -1;
            int alarmColor = -1;
            QString alarmEndTime = "";
            QString alarmMsg = "";
            bool displayed = false;
            bool latched = false;
            int smnCode = -1;

            QString alarmStartTime = "";
            QString ackTime = "";
            bool isNew = false;



            bool operator== (const output& o) const
            {
                if (
                        conditionIndex == o.conditionIndex &&
                        acknowledged == o.acknowledged

                        )
                    return true;
                else
                    return false;
            }
        };

    struct arrhythmiaCurrentSituation
    {
            /*flags*/                               /*activations*/                                 /*levels*/
        //-------------------------------------------------------------------------------------------------------------------
        bool asys               = false;       bool ASYSAlarmActivated             = false;         int asysLevel       = EnumALARM::ALARM_LEVEL_1;
        bool vFibVTach          = false;       bool VFibVTachAlarmActivated        = false;         int vFibLevel       = EnumALARM::ALARM_LEVEL_1;
        bool vTach              = false;       bool VTachAlarmActivated            = false;         int vTachLevel      = EnumALARM::ALARM_LEVEL_1;
        bool ventBrady          = false;       bool VentBradyAlarmActivated        = false;         int vBradyLevel     = EnumALARM::ALARM_LEVEL_1;
        bool extremeTachy       = false;       bool ExtremeTachyAlarmActivated     = false;         int exTachyLevel    = EnumALARM::ALARM_LEVEL_1;
        bool extremeBrady       = false;       bool ExtremeBradyAlarmActivated     = false;         int exBradyLevel    = EnumALARM::ALARM_LEVEL_1;
        bool RonT               = false;       bool RonTAlarmActivated             = false;         int rOnTLevel       = EnumALARM::ALARM_LEVEL_2;
        bool runPVCs            = false;       bool RunPVCAlarmActivated           = false;         int runLevel        = EnumALARM::ALARM_LEVEL_3;
        bool couplet            = false;       bool CoupletAlarmActivated          = false;         int coupletLevel    = EnumALARM::ALARM_LEVEL_4;
        bool multiformPvc       = false;       bool MultiformPVCAlarmActivated     = false;         int multiFormLevel  = EnumALARM::ALARM_LEVEL_2;
        bool pvc                = false;       bool PVCAlarmActivated              = false;         int pvcLevel        = EnumALARM::ALARM_LEVEL_4;
        bool bigeminy           = false;       bool BigeminyAlarmActivated         = false;         int bigemLevel      = EnumALARM::ALARM_LEVEL_2;
        bool trigeminy          = false;       bool TrigeminyAlarmActivated        = false;         int trigemLevel     = EnumALARM::ALARM_LEVEL_2;
        bool tachy              = false;       bool TachyAlarmActivated            = false;         int tachyLevel      = EnumALARM::ALARM_LEVEL_1;
        bool brady              = false;       bool BradyAlarmActivated            = false;         int bradyLevel      = EnumALARM::ALARM_LEVEL_2;
        bool pacerNotCapture    = false;       bool PacerNotCaptureAlarmActivated  = false;         int pncLevel        = EnumALARM::ALARM_LEVEL_4;
        bool pacerNotPacing     = false;       bool PacerNotPacingAlarmActivated   = false;         int pnpLevel        = EnumALARM::ALARM_LEVEL_4;
        bool missedBeat         = false;       bool MissedBeatAlarmActivated       = false;         int missedLevel     = EnumALARM::ALARM_LEVEL_4;
        bool nonsusVtach        = false;       bool NonsusVTachAlarmActivated      = false;         int nonSusLevel     = EnumALARM::ALARM_LEVEL_2;
        bool ventRhythm         = false;       bool VentRhythmAlarmActivated       = false;         int vRhythmLevel    = EnumALARM::ALARM_LEVEL_2;
        bool pause              = false;       bool PauseAlarmActivated            = false;         int pauseLevel      = EnumALARM::ALARM_LEVEL_3;
        bool irrRhythm          = false;       bool IrrRhythmAlarmActivated        = false;         int irrLevel        = EnumALARM::ALARM_LEVEL_4;
        bool irrRhythmEnd       = false;
        bool aFib               = false;       bool AFibAlarmActivated             = false;         int aFibLevel       = EnumALARM::ALARM_LEVEL_4;
        bool aFibEnd            = false;
        bool pvcPerMin          = false;       bool PVCperMinAlarmActivated        = false;         int pvcPerMinLevel  = EnumALARM::ALARM_LEVEL_2;
        bool pausePerMin        = false;       bool PauseperMinAlarmActivated      = false;         int pausePerMinLevel= EnumALARM::ALARM_LEVEL_2;

        int HR;
        int HR_LIMIT_TACHY;
        int HR_LIMIT_BRADY;
        int HR_LIMIT_EXT_TACHY;
        int HR_LIMIT_EXT_BRADY;

        int PVC_PER_MIN_VALUE;
        int PVC_PER_MIN_LIM;

        int PAUSE_PER_MIN_VALUE;
        int PAUSE_PER_MIN_LIM;

        int AFIB_IRR_END_TIME;



    };


    // finals to send to MGMT (setAlarmBoard)
    struct arrhythmiaFinalSituation
    {
        output alarmParam_ARR_ASYS;
        output alarmParam_ARR_VFibVTach;
        output alarmParam_ARR_VTach;
        output alarmParam_ARR_VentBrady;
        output alarmParam_ARR_ExtremeTachy;
        output alarmParam_ARR_ExtremeBrady;
        output alarmParam_ARR_RonT;
        output alarmParam_ARR_RunPVC;
        output alarmParam_ARR_Couplet;
        output alarmParam_ARR_MultiformPVC;
        output alarmParam_ARR_PVC;
        output alarmParam_ARR_Bigeminy;
        output alarmParam_ARR_Trigeminy;
        output alarmParam_ARR_Tachy;
        output alarmParam_ARR_Brady;
        output alarmParam_ARR_PacerNotCapture;
        output alarmParam_ARR_PacerNotPacing;
        output alarmParam_ARR_MissedBeat;
        output alarmParam_ARR_NonsusVTach;
        output alarmParam_ARR_VentRhythm;
        output alarmParam_ARR_Pause;
        output alarmParam_ARR_IrrRhythm;
        output alarmParam_ARR_IrrRhythm_End;
        output alarmParam_ARR_AFib;
        output alarmParam_ARR_AFib_End;
        output alarmParam_ARR_PVCperMin;
        output alarmParam_ARR_PauseperMin;
    };


    struct stCurrentSituation
    {
        /*activations*/                                             /*levels*/                                                                  /*limits*/                                            /*values*/
        //---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
        bool stIAlarmActivated      = false;            int stIAlarmLevel   = EnumALARM::ALARM_LEVEL_2;                  float stILimLow   = -0.2;         float stILimHigh    = 0.2;               float stIValue;
        bool stIIAlarmActivated     = false;            int stIIAlarmLevel  = EnumALARM::ALARM_LEVEL_2;                  float stIILimLow  = -0.2;         float stIILimHigh   = 0.2;               float stIIValue;
        bool stIIIAlarmActivated    = false;            int stIIIAlarmLevel = EnumALARM::ALARM_LEVEL_2;                  float stIIILimLow = -0.2;         float stIIILimHigh  = 0.2;               float stIIIValue;
        bool stAVRAlarmActivated    = false;            int stAVRAlarmLevel = EnumALARM::ALARM_LEVEL_2;                  float stAVRimLow  = -0.2;         float stAVRLimHigh  = 0.2;               float stAVRValue;
        bool stAVLAlarmActivated    = false;            int stAVLAlarmLevel = EnumALARM::ALARM_LEVEL_2;                  float stAVLLimLow = -0.2;         float stAVLLimHigh  = 0.2;               float stAVLValue;
        bool stAVFAlarmActivated    = false;            int stAVFAlarmLevel = EnumALARM::ALARM_LEVEL_2;                  float stAVFLimLow = -0.2;         float stAVFLimHigh  = 0.2;               float stAVFValue;
        bool stV1AlarmActivated     = false;            int stV1AlarmLevel  = EnumALARM::ALARM_LEVEL_2;                  float stV1LimLow  = -0.2;         float stV1LimHigh   = 0.2;               float stV1Value;
        bool stV2AlarmActivated     = false;            int stV2AlarmLevel  = EnumALARM::ALARM_LEVEL_2;                  float stV2LimLow  = -0.2;         float stV2LimHigh   = 0.2;               float stV2Value;
        bool stV3AlarmActivated     = false;            int stV3AlarmLevel  = EnumALARM::ALARM_LEVEL_2;                  float stV3LimLow  = -0.2;         float stV3LimHigh   = 0.2;               float stV3Value;
        bool stV4AlarmActivated     = false;            int stV4AlarmLevel  = EnumALARM::ALARM_LEVEL_2;                  float stV4LimLow  = -0.2;         float stV4LimHigh   = 0.2;               float stV4Value;
        bool stV5AlarmActivated     = false;            int stV5AlarmLevel  = EnumALARM::ALARM_LEVEL_2;                  float stV5LimLow  = -0.2;         float stV5LimHigh   = 0.2;               float stV5Value;
        bool stV6AlarmActivated     = false;            int stV6AlarmLevel  = EnumALARM::ALARM_LEVEL_2;                  float stV6LimLow  = -0.2;         float stV6LimHigh   = 0.2;               float stV6Value;


        int AlarmDelay = 10; //seconds
    };


    // finals to send to MGMT (setAlarmBoard)
    struct stFinalSituation
    {
        output alarmParam_ST_I_HIGH;
        output alarmParam_ST_I_LOW;
        output alarmParam_ST_II_HIGH;
        output alarmParam_ST_II_LOW;
        output alarmParam_ST_III_HIGH;
        output alarmParam_ST_III_LOW;
        output alarmParam_ST_AVR_HIGH;
        output alarmParam_ST_AVR_LOW;
        output alarmParam_ST_AVL_HIGH;
        output alarmParam_ST_AVL_LOW;
        output alarmParam_ST_AVF_HIGH;
        output alarmParam_ST_AVF_LOW;
        output alarmParam_ST_V1_HIGH;
        output alarmParam_ST_V1_LOW;
        output alarmParam_ST_V2_HIGH;
        output alarmParam_ST_V2_LOW;
        output alarmParam_ST_V3_HIGH;
        output alarmParam_ST_V3_LOW;
        output alarmParam_ST_V4_HIGH;
        output alarmParam_ST_V4_LOW;
        output alarmParam_ST_V5_HIGH;
        output alarmParam_ST_V5_LOW;
        output alarmParam_ST_V6_HIGH;
        output alarmParam_ST_V6_LOW;
    };






    bool isActive (output alarmParam);
    output nullOutput = output();




};

#endif // MODULEALARM_H
