#include "ecg.h"
#include "qdatetime.h"
#include "spo2.h"
#include "qdebug.h"

Ecg::Ecg(QObject *parent) : QObject(parent)
{
    ecgSettingTimer = new QTimer(this);
    ecgSettingTimer->setSingleShot(true);
    connect(ecgSettingTimer, &QTimer::timeout, this, &Ecg::applyPendingEcgSetting);
    CS.UserInputs.HR = -1;
}

bool Ecg::isEcgHrAlarmActivated()
{
    return ECGHrAlarmActivated;
}

void Ecg::EcgFlag(RepEcgFlag value)
{
    CS.Situ.ECG_DEFECT = false;
    CS.Situ.No_CABLE = value.noCable ();
    CS.Situ.SIG_WEAK = value.signalWeak ();


    CS.LeadOff.RL = value.check_RF ();
    CS.LeadOff.RA = value.check_RA ();
    CS.LeadOff.LL = value.check_LL ();
    CS.LeadOff.LA = value.check_LA ();

    CS.LeadOff.C1 = value.check_C1 ();
    CS.LeadOff.C2 = value.check_C2 ();
    CS.LeadOff.C3 = value.check_C3 ();
    CS.LeadOff.C4 = value.check_C4 ();
    CS.LeadOff.C5 = value.check_C5 ();
    CS.LeadOff.C6 = value.check_C6 ();


    techAlarms ();
}

void Ecg::getEcgResultParam(RepEcgParamResult value)
{
    // TODO: selection of heart rate source... below
//    CS.UserInputs.HR = Spo2::PR;
    CS.UserInputs.HR = value.heartRate ();


    CS.Situ.CANNOT_ANALYZE_ECG = value.canNotAnalyzeECG ();
    CS.Situ.ECG_LEARNING = value.learningEcg ();
    techAlarms (); // only for these 2 conditions!

    //------------------------------------------------------------
    // flags
    //------------------------------------------------------------
    arrCS.asys              = value.arrhythmia ()[ECG_ARRHYTHMIA_ASYSTOLE];
    arrCS.vFibVTach         = value.arrhythmia ()[ECG_ARRHYTHMIA_VFIB];
    arrCS.vTach             = value.arrhythmia ()[ECG_ARRHYTHMIA_VTACH];
    arrCS.ventBrady         = value.arrhythmia ()[ECG_ARRHYTHMIA_VENT_BRADY];
    arrCS.extremeTachy      = value.arrhythmia ()[ECG_ARRHYTHMIA_EXTREME_TACHY];
    arrCS.extremeBrady      = value.arrhythmia ()[ECG_ARRHYTHMIA_EXTREME_BRADY];
    arrCS.RonT              = value.arrhythmia ()[ECG_ARRHYTHMIA_RONT];
    arrCS.runPVCs           = value.arrhythmia ()[ECG_ARRHYTHMIA_RUN_PVCS];
    arrCS.couplet           = value.arrhythmia ()[ECG_ARRHYTHMIA_COUPLET];
    arrCS.multiformPvc      = value.arrhythmia ()[ECG_ARRHYTHMIA_MULTIFORM_PVC];
    arrCS.pvc               = value.arrhythmia ()[ECG_ARRHYTHMIA_PVC];
    arrCS.bigeminy          = value.arrhythmia ()[ECG_ARRHYTHMIA_BIGEMINY];
    arrCS.trigeminy         = value.arrhythmia ()[ECG_ARRHYTHMIA_TRIGEMINY];
    arrCS.tachy             = value.arrhythmia ()[ECG_ARRHYTHMIA_TACHY];
    arrCS.brady             = value.arrhythmia ()[ECG_ARRHYTHMIA_BRADY];
    arrCS.pacerNotCapture   = value.arrhythmia ()[ECG_ARRHYTHMIA_PACER_NOT_CAPTURE];
    arrCS.pacerNotPacing    = value.arrhythmia ()[ECG_ARRHYTHMIA_PACER_NOT_PACING];
    arrCS.missedBeat        = value.arrhythmia ()[ECG_ARRHYTHMIA_MISSED_BEAT];
    arrCS.nonsusVtach       = value.arrhythmia ()[ECG_ARRHYTHMIA_NON_SUS_VTACH];
    arrCS.ventRhythm        = value.arrhythmia ()[ECG_ARRHYTHMIA_VENT_RHYTHM];
    arrCS.pause             = value.arrhythmia ()[ECG_ARRHYTHMIA_PAUSE];
    arrCS.irrRhythm         = value.arrhythmia ()[ECG_ARRHYTHMIA_IRREGULAR];
    arrCS.irrRhythmEnd      = value.arrhythmia ()[ECG_ARRHYTHMIA_IRREGULAR_END];
    arrCS.aFib              = value.arrhythmia ()[ECG_ARRHYTHMIA_AFIB];
    arrCS.aFibEnd           = value.arrhythmia ()[ECG_ARRHYTHMIA_AFIB_END];
    arrCS.pvcPerMin         = value.arrhythmia ()[ECG_ARRHYTHMIA_PVC_PER_MINUTE];
    arrCS.pausePerMin       = value.arrhythmia ()[ECG_ARRHYTHMIA_PAUSE_PER_MINUTE];

    //------------------------------------------------------------
    // vlaues
    //------------------------------------------------------------
    arrCS.PVC_PER_MIN_VALUE   = value.arrPerMinValue ()[ECG_ARR_PER_MIN_VALUE_PVC];
    arrCS.PAUSE_PER_MIN_VALUE = value.arrPerMinValue ()[ECG_ARR_PER_MIN_VALUE_PAUSE];




    stCS.stIValue   = value.stValue ()[ECG_LEAD_I];
    stCS.stIIValue  = value.stValue ()[ECG_LEAD_II];
    stCS.stIIIValue = value.stValue ()[ECG_LEAD_III];
    stCS.stAVRValue = value.stValue ()[ECG_LEAD_aVR];
    stCS.stAVLValue = value.stValue ()[ECG_LEAD_aVL];
    stCS.stAVFValue = value.stValue ()[ECG_LEAD_aVF];
    stCS.stV1Value  = value.stValue ()[ECG_LEAD_V1];
    stCS.stV2Value  = value.stValue ()[ECG_LEAD_V2];
    stCS.stV3Value  = value.stValue ()[ECG_LEAD_V3];
    stCS.stV4Value  = value.stValue ()[ECG_LEAD_V4];
    stCS.stV5Value  = value.stValue ()[ECG_LEAD_V5];
    stCS.stV6Value  = value.stValue ()[ECG_LEAD_V6];


    Q_EMIT sendArrAlarmConditions (arrCS);
    Q_EMIT sendStAlarmConditions (stCS);

    physAlarms ();
}

void Ecg::getECGSettingData(RepEcgSetting value)
{
    // TODO: revise this. probably no needed.
    pendingEcgSetting = value;

    if (!ecgSettingTimer->isActive())
    {
        ecgSettingTimer->start(1000);
    }
    else
    {
        // اگر تایمر فعال است، ریست نمی‌شود؛ فقط مقدار جایگزین می‌شود
        // و وقتی تایمر به اتمام رسید، آخرین مقدار اجرا خواهد شد
    }

}

void Ecg::applyPendingEcgSetting()
{
    CS.SelectedLead = pendingEcgSetting.lead();
    CS.LeadOff.WIRES = pendingEcgSetting.wire();
}

void Ecg::getECGAlarmSettingData(RepAlarmEcgSetting value)
{
    ECGHrAlarmActivated = value.enable ().value (ALARM_ECG_ITEM_SETTING_HR_PR);


    CS.UserInputs.HR_ALARM_LEVEL = value.level ().value (ALARM_ECG_ITEM_SETTING_HR_PR);

    // arr activated alarms
    arrCS.ASYSAlarmActivated            = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_ASYSTOLE);
    arrCS.VFibVTachAlarmActivated       = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VFIB_VTACH);
    arrCS.VTachAlarmActivated           = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VTACH);
    arrCS.VentBradyAlarmActivated       = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VENT_BRADY);
    arrCS.ExtremeTachyAlarmActivated    = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_TACHY);
    arrCS.ExtremeBradyAlarmActivated    = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_BRADY);
    arrCS.RonTAlarmActivated            = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_RonT);
    arrCS.RunPVCAlarmActivated          = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Run_PVCs);
    arrCS.CoupletAlarmActivated         = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Couplet);
    arrCS.MultiformPVCAlarmActivated    = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Multiform_PVC);
    arrCS.PVCAlarmActivated             = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVC);
    arrCS.BigeminyAlarmActivated        = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Bigeminy);
    arrCS.TrigeminyAlarmActivated       = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Trigeminy);
    arrCS.TachyAlarmActivated           = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Tachy);
    arrCS.BradyAlarmActivated           = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Brady);
    arrCS.PacerNotCaptureAlarmActivated = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Capture);
    arrCS.PacerNotPacingAlarmActivated  = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Pacing);
    arrCS.MissedBeatAlarmActivated      = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Missed_Beat);
    arrCS.NonsusVTachAlarmActivated     = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_NonsusVtach);
    arrCS.VentRhythmAlarmActivated      = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VentRhythm);
    arrCS.PauseAlarmActivated           = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pause);
    arrCS.IrrRhythmAlarmActivated       = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_IrrRhythm);
    arrCS.AFibAlarmActivated            = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_AFib);
    arrCS.PVCperMinAlarmActivated       = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVCsPerMin);
    arrCS.PauseperMinAlarmActivated     = value.enable ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PausesPerMin);


    arrCS.asysLevel        = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_ASYSTOLE);
    arrCS.vFibLevel        = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VFIB_VTACH);
    arrCS.vTachLevel       = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VTACH);
    arrCS.vBradyLevel      = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VENT_BRADY);
    arrCS.exTachyLevel     = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_TACHY);
    arrCS.exBradyLevel     = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_BRADY);
    arrCS.rOnTLevel        = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_RonT);
    arrCS.runLevel         = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Run_PVCs);
    arrCS.coupletLevel     = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Couplet);
    arrCS.multiFormLevel   = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Multiform_PVC);
    arrCS.pvcLevel         = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVC);
    arrCS.bigemLevel       = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Bigeminy);
    arrCS.trigemLevel      = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Trigeminy);
    arrCS.tachyLevel       = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Tachy);
    arrCS.bradyLevel       = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Brady);
    arrCS.pncLevel         = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Capture);
    arrCS.pnpLevel         = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Pacing);
    arrCS.missedLevel      = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Missed_Beat);
    arrCS.nonSusLevel      = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_NonsusVtach);
    arrCS.vRhythmLevel     = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VentRhythm);
    arrCS.pauseLevel       = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pause);
    arrCS.irrLevel         = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_IrrRhythm);
    arrCS.aFibLevel        = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_AFib);
    arrCS.pvcPerMinLevel   = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVCsPerMin);
    arrCS.pausePerMinLevel = value.level ().value (ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PausesPerMin);


    arrCS.HR                 = CS.UserInputs.HR;
    arrCS.HR_LIMIT_BRADY     = CS.UserInputs.HR_LIMIT_LOW = value.bradyRate ();
    arrCS.HR_LIMIT_TACHY     = CS.UserInputs.HR_LIMIT_HIGH= value.tachyRate ();
    arrCS.HR_LIMIT_EXT_TACHY = value.extremeTachyRate ();
    arrCS.HR_LIMIT_EXT_BRADY = value.extremeBradyRate ();
    arrCS.PAUSE_PER_MIN_LIM  = value.pausePerMinCount ();
    arrCS.PVC_PER_MIN_LIM    = value.pvcPerMinCount ();
    arrCS.AFIB_IRR_END_TIME  = value.aFibIrrEndTime ();


    // TODO check ST alarm settings
    stCS.stIAlarmActivated   = value.enable ().value (ALARM_ECG_ITEM_SETTING_ST_I);     stCS.stIAlarmLevel   = value.level ().value (ALARM_ECG_ITEM_SETTING_ST_I);      stCS.stILimHigh   = value.stLimitHigh ().value (ALARM_ECG_ITEM_SETTING_ST_I);       stCS.stILimLow   = value.stLimitLow ().value (ALARM_ECG_ITEM_SETTING_ST_I);
    stCS.stIIAlarmActivated  = value.enable ().value (ALARM_ECG_ITEM_SETTING_ST_II);    stCS.stIIAlarmLevel  = value.level ().value (ALARM_ECG_ITEM_SETTING_ST_II);     stCS.stIILimHigh  = value.stLimitHigh ().value (ALARM_ECG_ITEM_SETTING_ST_II);      stCS.stIILimLow  = value.stLimitLow ().value (ALARM_ECG_ITEM_SETTING_ST_II);
    stCS.stIIIAlarmActivated = value.enable ().value (ALARM_ECG_ITEM_SETTING_ST_III);   stCS.stIIIAlarmLevel = value.level ().value (ALARM_ECG_ITEM_SETTING_ST_III);    stCS.stIIILimHigh = value.stLimitHigh ().value (ALARM_ECG_ITEM_SETTING_ST_III);     stCS.stIIILimLow = value.stLimitLow ().value (ALARM_ECG_ITEM_SETTING_ST_III);
    stCS.stAVRAlarmActivated = value.enable ().value (ALARM_ECG_ITEM_SETTING_ST_AVR);   stCS.stAVRAlarmLevel = value.level ().value (ALARM_ECG_ITEM_SETTING_ST_AVR);    stCS.stAVRLimHigh = value.stLimitHigh ().value (ALARM_ECG_ITEM_SETTING_ST_AVR);     stCS.stAVRimLow  = value.stLimitLow ().value (ALARM_ECG_ITEM_SETTING_ST_AVR);
    stCS.stAVLAlarmActivated = value.enable ().value (ALARM_ECG_ITEM_SETTING_ST_AVL);   stCS.stAVLAlarmLevel = value.level ().value (ALARM_ECG_ITEM_SETTING_ST_AVL);    stCS.stAVLLimHigh = value.stLimitHigh ().value (ALARM_ECG_ITEM_SETTING_ST_AVL);     stCS.stAVLLimLow = value.stLimitLow ().value (ALARM_ECG_ITEM_SETTING_ST_AVL);
    stCS.stAVFAlarmActivated = value.enable ().value (ALARM_ECG_ITEM_SETTING_ST_AVF);   stCS.stAVFAlarmLevel = value.level ().value (ALARM_ECG_ITEM_SETTING_ST_AVF);    stCS.stAVFLimHigh = value.stLimitHigh ().value (ALARM_ECG_ITEM_SETTING_ST_AVF);     stCS.stAVFLimLow = value.stLimitLow ().value (ALARM_ECG_ITEM_SETTING_ST_AVF);
    stCS.stV1AlarmActivated  = value.enable ().value (ALARM_ECG_ITEM_SETTING_ST_V1);    stCS.stV1AlarmLevel  = value.level ().value (ALARM_ECG_ITEM_SETTING_ST_V1);     stCS.stV1LimHigh  = value.stLimitHigh ().value (ALARM_ECG_ITEM_SETTING_ST_V1);      stCS.stV1LimLow  = value.stLimitLow ().value (ALARM_ECG_ITEM_SETTING_ST_V1);
    stCS.stV2AlarmActivated  = value.enable ().value (ALARM_ECG_ITEM_SETTING_ST_V2);    stCS.stV2AlarmLevel  = value.level ().value (ALARM_ECG_ITEM_SETTING_ST_V2);     stCS.stV2LimHigh  = value.stLimitHigh ().value (ALARM_ECG_ITEM_SETTING_ST_V2);      stCS.stV2LimLow  = value.stLimitLow ().value (ALARM_ECG_ITEM_SETTING_ST_V2);
    stCS.stV3AlarmActivated  = value.enable ().value (ALARM_ECG_ITEM_SETTING_ST_V3);    stCS.stV3AlarmLevel  = value.level ().value (ALARM_ECG_ITEM_SETTING_ST_V3);     stCS.stV3LimHigh  = value.stLimitHigh ().value (ALARM_ECG_ITEM_SETTING_ST_V3);      stCS.stV3LimLow  = value.stLimitLow ().value (ALARM_ECG_ITEM_SETTING_ST_V3);
    stCS.stV4AlarmActivated  = value.enable ().value (ALARM_ECG_ITEM_SETTING_ST_V4);    stCS.stV4AlarmLevel  = value.level ().value (ALARM_ECG_ITEM_SETTING_ST_V4);     stCS.stV4LimHigh  = value.stLimitHigh ().value (ALARM_ECG_ITEM_SETTING_ST_V4);      stCS.stV4LimLow  = value.stLimitLow ().value (ALARM_ECG_ITEM_SETTING_ST_V4);
    stCS.stV5AlarmActivated  = value.enable ().value (ALARM_ECG_ITEM_SETTING_ST_V5);    stCS.stV5AlarmLevel  = value.level ().value (ALARM_ECG_ITEM_SETTING_ST_V5);     stCS.stV5LimHigh  = value.stLimitHigh ().value (ALARM_ECG_ITEM_SETTING_ST_V5);      stCS.stV5LimLow  = value.stLimitLow ().value (ALARM_ECG_ITEM_SETTING_ST_V5);
    stCS.stV6AlarmActivated  = value.enable ().value (ALARM_ECG_ITEM_SETTING_ST_V6);    stCS.stV6AlarmLevel  = value.level ().value (ALARM_ECG_ITEM_SETTING_ST_V6);     stCS.stV6LimHigh  = value.stLimitHigh ().value (ALARM_ECG_ITEM_SETTING_ST_V6);      stCS.stV6LimLow  = value.stLimitLow ().value (ALARM_ECG_ITEM_SETTING_ST_V6);

    // sample log for checking connection
qDebug() << "st I activated: " << stCS.stIAlarmActivated << "\tlevel: " << stCS.stIAlarmLevel << "\tlim high: " << stCS.stILimHigh << "\tlim low: " << stCS.stILimLow;
qDebug() << "st v2 activated: " << stCS.stV2AlarmActivated << "\tlevel: " << stCS.stV2AlarmLevel << "\tlim high: " << stCS.stV2LimHigh << "\tlim low: " << stCS.stV2LimLow;


    Q_EMIT sendArrAlarmConditions (arrCS);
    Q_EMIT sendStAlarmConditions (stCS);
    physAlarms();
}

void Ecg::techAlarms()
{
    final_situation temporary1;



    output O;
    O.  alarmLevel = ALARM_LEVEL_2;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    O.alarmEndTime = formattedTime;



    if (CS.Situ.ECG_DEFECT)             // ECG defect
    {
        O.  alarmMsg = "ECG DEFECT";
        temporary1.alarmParam_ECG_DEFECT = O;
    }
    else
    {
        if (CS.Situ.No_CABLE)           // no cable
        {
            O.  alarmMsg = "ECG NO CABLE";
            temporary1.alarmParam_ECG_NoCable = O;
        }
        else                            // cable is connected
        {
            if (CS.Situ.SIG_WEAK)       // sig weak
            {
                O.  alarmMsg = "ECG SIGNAL WEAK";
                temporary1.alarmParam_ECG_SigWeak = O;
            }
            if (CS.Situ.CANNOT_ANALYZE_ECG)
            {
                O.  alarmMsg = "ECG NOISY";
                O.alarmLevel = ALARM_LEVEL_3;
                temporary1.alarmParam_ECG_CANNOT_ANALYZE = O;
            }
        }


    }
    FS.alarmParam_ECG_DEFECT            = temporary1.alarmParam_ECG_DEFECT;             Q_EMIT sendECGAlarmBoard(ECG_TECH_DEFECT,           FS.alarmParam_ECG_DEFECT);
    FS.alarmParam_ECG_NoCable           = temporary1.alarmParam_ECG_NoCable;            Q_EMIT sendECGAlarmBoard(ECG_TECH_SIGNAL_WEAK,      FS.alarmParam_ECG_SigWeak);
    FS.alarmParam_ECG_SigWeak           = temporary1.alarmParam_ECG_SigWeak;            Q_EMIT sendECGAlarmBoard(ECG_TECH_NO_CABLE,         FS.alarmParam_ECG_NoCable);
    FS.alarmParam_ECG_CANNOT_ANALYZE    = temporary1.alarmParam_ECG_CANNOT_ANALYZE;     Q_EMIT sendECGAlarmBoard(ECG_TECH_CANNOT_ANALYZE_ECG,         FS.alarmParam_ECG_CANNOT_ANALYZE);
    ecgCheckLeadOffs(O);


    if (CS.Situ.ECG_LEARNING)
    {
        O.alarmMsg = "ECG LEARNING";
        O.alarmLevel = ALARM_LEVEL_4;
        temporary1.alarmParam_ECG_LEARNING = O;
    }
    FS.alarmParam_ECG_LEARNING  = temporary1.alarmParam_ECG_LEARNING;   Q_EMIT sendECGAlarmBoard (ECG_TECH_LEARNING,  FS.alarmParam_ECG_LEARNING);

}

void Ecg::ecgCheckLeadOffs(output o)
{

    final_situation temporary2;

    if (!CS.Situ.ECG_DEFECT && !CS.Situ.No_CABLE)           // higher level tech. conditions.
    {
        if (CS.LeadOff.WIRES == ECG_WIRE_3)                                        // 3-wires
        {
            if (CS.SelectedLead == ECG_LEAD_I)
            {
                if (CS.LeadOff.RA && CS.LeadOff.LA)  // LL ==> will not be detected  individually. this situation appearse as disconnection of 2 other wires.
                {
                    o.  alarmMsg = "ECG CHECK LL OR ALL";
                    temporary2.alarmParam_ECG_ForALL = o;
                }

                if (CS.LeadOff.LA && !CS.LeadOff.RA)  // LA
                {
                    o.  alarmMsg = "ECG CHECK LA";
                    temporary2.alarmParam_ECG_L = o;
                }

                if (CS.LeadOff.RA && !CS.LeadOff.LA)  // RA
                {
                    o.  alarmMsg = "ECG CHECK RA";
                    temporary2.alarmParam_ECG_R = o;
                }
            }

            if (CS.SelectedLead == ECG_LEAD_II)
            {
                if (CS.LeadOff.LL && CS.LeadOff.RA)  // LA  ==> will not be detected  individually. this situation appearse as disconnection of 2 other wires.
                {
                    o.  alarmMsg = "ECG CHECK LA OR ALL";
                    temporary2.alarmParam_ECG_LorALL = o;
                }

                if (CS.LeadOff.LL && !CS.LeadOff.RA)  // LL
                {
                    o.  alarmMsg = "ECG CHECK LL";
                    temporary2.alarmParam_ECG_F = o;
                }

                if (CS.LeadOff.RA && !CS.LeadOff.LL)  // RA
                {
                    o.  alarmMsg = "ECG CHECK RA";
                    temporary2.alarmParam_ECG_R = o;
                }
            }

            if (CS.SelectedLead == ECG_LEAD_III)
            {
                if (CS.LeadOff.LL && CS.LeadOff.LA)  // RA ==> will not be detected  individually. this situation appearse as disconnection of 2 other wires.
                {
                    o.  alarmMsg = "ECG CHECK RA OR ALL";
                    temporary2.alarmParam_ECG_RorALL = o;
                }

                if (CS.LeadOff.LL && !CS.LeadOff.LA)  // LL
                {
                    o.  alarmMsg = "ECG CHECK LL";
                    temporary2.alarmParam_ECG_F = o;
                }

                if (CS.LeadOff.LA && !CS.LeadOff.LL)  // LA
                {
                    o.  alarmMsg = "ECG CHECK LA";
                    temporary2.alarmParam_ECG_L = o;
                }
            }
        }
        else        // 5/10 -wires
        {
            if (CS.LeadOff.LA && !CS.LeadOff.RA && !CS.LeadOff.LL)  // LA
            {
                o.  alarmMsg = "ECG CHECK LA";
                temporary2.alarmParam_ECG_L = o;
            }

            if (!CS.LeadOff.LA && CS.LeadOff.RA && !CS.LeadOff.LL)  // RA
            {
                o.  alarmMsg = "ECG CHECK RA";
                temporary2.alarmParam_ECG_R = o;
            }

            if (!CS.LeadOff.LA && !CS.LeadOff.RA && CS.LeadOff.LL)  // LL
            {
                o.  alarmMsg = "ECG CHECK LL";
                temporary2.alarmParam_ECG_F = o;
            }

            // dual wire disconnection
            if (CS.LeadOff.LA && CS.LeadOff.RA && !CS.LeadOff.LL)  // LA, RA
            {
                o.  alarmMsg = "ECG CHECK LA";
                temporary2.alarmParam_ECG_L = o;

                o.  alarmMsg = "ECG CHECK RA";
                temporary2.alarmParam_ECG_R = o;
            }

            if (!CS.LeadOff.LA && CS.LeadOff.RA && CS.LeadOff.LL)  // RA, LL
            {
                o.  alarmMsg = "ECG CHECK RA";
                temporary2.alarmParam_ECG_R = o;

                o.  alarmMsg = "ECG CHECK LL";
                temporary2.alarmParam_ECG_F = o;
            }

            if (CS.LeadOff.LA && !CS.LeadOff.RA && CS.LeadOff.LL)  // LL, LA
            {
                o.  alarmMsg = "ECG CHECK LL";
                temporary2.alarmParam_ECG_F = o;

                o.  alarmMsg = "ECG CHECK LA";
                temporary2.alarmParam_ECG_L = o;
            }

            // triple wire disconnection
            if (CS.LeadOff.LA && CS.LeadOff.RA && CS.LeadOff.LL)  // LL, LA, RA or (===) RL
            {
                o.  alarmMsg = "ECG CHECK ALL";
                temporary2.alarmParam_ECG_ALL = o;
            }
        }
    }

    FS.alarmParam_ECG_RorALL    = temporary2.alarmParam_ECG_RorALL;     Q_EMIT sendECGAlarmBoard(ECG_TECH_CHECK_R_OR_ALL,   FS.alarmParam_ECG_RorALL);
    FS.alarmParam_ECG_LorALL    = temporary2.alarmParam_ECG_LorALL;     Q_EMIT sendECGAlarmBoard(ECG_TECH_CHECK_L_OR_ALL,   FS.alarmParam_ECG_LorALL);
    FS.alarmParam_ECG_ForALL    = temporary2.alarmParam_ECG_ForALL;     Q_EMIT sendECGAlarmBoard(ECG_TECH_CHECK_F_OR_ALL,   FS.alarmParam_ECG_ForALL);
    FS.alarmParam_ECG_F         = temporary2.alarmParam_ECG_F;          Q_EMIT sendECGAlarmBoard(ECG_TECH_CHECK_F,          FS.alarmParam_ECG_F);
    FS.alarmParam_ECG_R         = temporary2.alarmParam_ECG_R;          Q_EMIT sendECGAlarmBoard(ECG_TECH_CHECK_R,          FS.alarmParam_ECG_R);
    FS.alarmParam_ECG_L         = temporary2.alarmParam_ECG_L;          Q_EMIT sendECGAlarmBoard(ECG_TECH_CHECK_L,          FS.alarmParam_ECG_L);
    FS.alarmParam_ECG_ALL       = temporary2.alarmParam_ECG_ALL;        Q_EMIT sendECGAlarmBoard(ECG_TECH_CHECK_ALL,        FS.alarmParam_ECG_ALL);
    ecgCheckLeadOff10Wires(o);

}

void Ecg::ecgCheckLeadOff10Wires(output O)
{
    final_situation temporary3;

    if (!CS.Situ.ECG_DEFECT && !CS.Situ.No_CABLE)           // higher level tech. conditions.
    {
        if (!(CS.LeadOff.LA && CS.LeadOff.RA && CS.LeadOff.LL))     // not ALL
        {
            if (CS.LeadOff.C1)     // c1
            {
                if ( CS.LeadOff.WIRES == ECG_WIRE_5)       // 5 wire
                {
                    O.  alarmMsg = "ECG CHECK C";
                    temporary3.alarmParam_ECG_C = O;
                }

                else if (CS.LeadOff.WIRES == ECG_WIRE_10)                          // 10 wire
                {
                    O.  alarmMsg = "ECG CHECK C1";
                    temporary3.alarmParam_ECG_C1 = O;
                }
            }

            if (CS.LeadOff.WIRES == ECG_WIRE_10)    // 10 wire
            {
                if (CS.LeadOff.C2)     // c2
                {
                    O.  alarmMsg = "ECG CHECK C2";
                    temporary3.alarmParam_ECG_C2 = O;
                }

                if (CS.LeadOff.C3)     // c3
                {
                    O.  alarmMsg = "ECG CHECK C3";
                    temporary3.alarmParam_ECG_C3 = O;
                }

                if (CS.LeadOff.C4)     // c4
                {
                    O.  alarmMsg = "ECG CHECK C4";
                    temporary3.alarmParam_ECG_C4 = O;
                }

                if (CS.LeadOff.C5)     // c5
                {
                    O.  alarmMsg = "ECG CHECK C5";
                    temporary3.alarmParam_ECG_C5 = O;
                }

                if (CS.LeadOff.C6)     // c6
                {
                    O.  alarmMsg = "ECG CHECK C6";
                    temporary3.alarmParam_ECG_C6 = O;
                }
            }
        }
    }

    FS.alarmParam_ECG_C  = temporary3.alarmParam_ECG_C;       Q_EMIT sendECGAlarmBoard(ECG_TECH_CHECK_C,          FS.alarmParam_ECG_C);
    FS.alarmParam_ECG_C1 = temporary3.alarmParam_ECG_C1;      Q_EMIT sendECGAlarmBoard(ECG_TECH_CHECK_C1,         FS.alarmParam_ECG_C1);
    FS.alarmParam_ECG_C2 = temporary3.alarmParam_ECG_C2;      Q_EMIT sendECGAlarmBoard(ECG_TECH_CHECK_C2,         FS.alarmParam_ECG_C2);
    FS.alarmParam_ECG_C3 = temporary3.alarmParam_ECG_C3;      Q_EMIT sendECGAlarmBoard(ECG_TECH_CHECK_C3,         FS.alarmParam_ECG_C3);
    FS.alarmParam_ECG_C4 = temporary3.alarmParam_ECG_C4;      Q_EMIT sendECGAlarmBoard(ECG_TECH_CHECK_C4,         FS.alarmParam_ECG_C4);
    FS.alarmParam_ECG_C5 = temporary3.alarmParam_ECG_C5;      Q_EMIT sendECGAlarmBoard(ECG_TECH_CHECK_C5,         FS.alarmParam_ECG_C5);
    FS.alarmParam_ECG_C6 = temporary3.alarmParam_ECG_C6;      Q_EMIT sendECGAlarmBoard(ECG_TECH_CHECK_C6,         FS.alarmParam_ECG_C6);


}

void Ecg::physAlarms()
{
    final_situation temporary4;



    output O;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    O.alarmEndTime = formattedTime;
    O.alarmLevel = CS.UserInputs.HR_ALARM_LEVEL;
    O.alarmParameterLimHigh = CS.UserInputs.HR_LIMIT_HIGH;
    O.alarmParameterLimLow  = CS.UserInputs.HR_LIMIT_LOW;


    ecgHeartRateRange (O);
    publishRateCandidates();
}

void Ecg::ecgHeartRateRange(output O)
{
    final_situation temporary5;
    if ( // exclusion conditions
            !arrCS.asys &&
            (!(arrCS.vFibVTach && arrCS.VFibVTachAlarmActivated)) &&
            (!(arrCS.vTach && arrCS.VTachAlarmActivated)) &&
            (!(arrCS.ventBrady && arrCS.VentBradyAlarmActivated)) &&
            (!(arrCS.extremeTachy && arrCS.ExtremeTachyAlarmActivated)) &&
            (!(arrCS.extremeBrady && arrCS.ExtremeBradyAlarmActivated)) &&
            CS.UserInputs.HR != -1)       // CS.UserInputs.HR != -1 :--> VALID HR
    {
        O.alarmParameterValue = CS.UserInputs.HR;
        if (CS.UserInputs.HR > CS.UserInputs.HR_LIMIT_HIGH && ECGHrAlarmActivated)
        {
            O.physioAlarmSituation = ALARM_SITUATION_HIGH;
            O.alarmMsg = "HR HIGH";
            temporary5.alarmParam_HR_HIGH = O;
        }

        if (CS.UserInputs.HR < CS.UserInputs.HR_LIMIT_LOW && ECGHrAlarmActivated)
        {
            O.physioAlarmSituation = ALARM_SITUATION_LOW;
            O.alarmMsg = "HR LOW";
            temporary5.alarmParam_HR_LOW = O;
        }
    }

    FS.alarmParam_HR_HIGH       = temporary5.alarmParam_HR_HIGH;
    FS.alarmParam_HR_LOW        = temporary5.alarmParam_HR_LOW;
}

void Ecg::getArrAlarmCondition(arrhythmiaFinalSituation afs)
{

    Q_EMIT sendECGAlarmBoard (ARR_PHYS_ASYSTOLE,            afs.alarmParam_ARR_ASYS);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_VFIB_VTACH,          afs.alarmParam_ARR_VFibVTach);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_VTACH,               afs.alarmParam_ARR_VTach);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_VENT_BRADY,          afs.alarmParam_ARR_VentBrady);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_RonT,                afs.alarmParam_ARR_RonT);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_Run_PVCs,            afs.alarmParam_ARR_RunPVC);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_Couplet,             afs.alarmParam_ARR_Couplet);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_Multiform_PVC,       afs.alarmParam_ARR_MultiformPVC);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_PVC,                 afs.alarmParam_ARR_PVC);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_Bigeminy,            afs.alarmParam_ARR_Bigeminy);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_Trigeminy,           afs.alarmParam_ARR_Trigeminy);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_Pacer_Not_Capture,   afs.alarmParam_ARR_PacerNotCapture);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_Pacer_Not_Pacing,    afs.alarmParam_ARR_PacerNotPacing);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_Missed_Beat,         afs.alarmParam_ARR_MissedBeat);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_NonsusVtach,         afs.alarmParam_ARR_NonsusVTach);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_VentRhythm,          afs.alarmParam_ARR_VentRhythm);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_Pause,               afs.alarmParam_ARR_Pause);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_IrrRhythm,           afs.alarmParam_ARR_IrrRhythm);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_IrrRhythm_End,       afs.alarmParam_ARR_IrrRhythm_End);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_AFib,                afs.alarmParam_ARR_AFib);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_AFib_End,            afs.alarmParam_ARR_AFib_End);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_PVCsPerMin,          afs.alarmParam_ARR_PVCperMin);
    Q_EMIT sendECGAlarmBoard (ARR_PHYS_PausesPerMin,        afs.alarmParam_ARR_PauseperMin);


    // overlaps in ARR & ECG
//    if (isActive(afs.alarmParam_ARR_ExtremeTachy))
//        Q_EMIT sendECGAlarmBoard (ECG_PHYS_HR_HIGH,     afs.alarmParam_ARR_ExtremeTachy);

//    else if (isActive(afs.alarmParam_ARR_Tachy))
//        Q_EMIT sendECGAlarmBoard (ECG_PHYS_HR_HIGH,     afs.alarmParam_ARR_Tachy);

//    else
//        Q_EMIT sendECGAlarmBoard (ECG_PHYS_HR_HIGH,     FS.alarmParam_HR_HIGH);




//    if (isActive(afs.alarmParam_ARR_ExtremeBrady))
//        Q_EMIT sendECGAlarmBoard (ECG_PHYS_HR_LOW,     afs.alarmParam_ARR_ExtremeBrady);

//    else if (isActive(afs.alarmParam_ARR_Brady))
//        Q_EMIT sendECGAlarmBoard (ECG_PHYS_HR_LOW,     afs.alarmParam_ARR_Brady);

//    else
//        Q_EMIT sendECGAlarmBoard (ECG_PHYS_HR_LOW,     FS.alarmParam_HR_LOW);

    lastRateArr = afs;
    publishRateCandidates();
}

void Ecg::getStAlarmCondition(stFinalSituation stfs)
{
    Q_EMIT sendECGAlarmBoard (ST_PHYS_I_HIGH,     stfs.alarmParam_ST_I_HIGH);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_I_LOW ,     stfs.alarmParam_ST_I_LOW );
    Q_EMIT sendECGAlarmBoard (ST_PHYS_II_HIGH,    stfs.alarmParam_ST_II_HIGH);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_II_LOW,     stfs.alarmParam_ST_II_LOW);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_III_HIGH,   stfs.alarmParam_ST_III_HIGH);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_III_LOW,    stfs.alarmParam_ST_III_LOW);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_AVR_HIGH,   stfs.alarmParam_ST_AVR_HIGH);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_AVR_LOW,    stfs.alarmParam_ST_AVR_LOW);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_AVL_HIGH,   stfs.alarmParam_ST_AVL_HIGH);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_AVL_LOW,    stfs.alarmParam_ST_AVL_LOW);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_AVF_HIGH,   stfs.alarmParam_ST_AVF_HIGH);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_AVF_LOW,    stfs.alarmParam_ST_AVF_LOW);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_V1_HIGH,    stfs.alarmParam_ST_V1_HIGH);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_V1_LOW,     stfs.alarmParam_ST_V1_LOW);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_V2_HIGH,    stfs.alarmParam_ST_V2_HIGH);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_V2_LOW,     stfs.alarmParam_ST_V2_LOW);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_V3_HIGH,    stfs.alarmParam_ST_V3_HIGH);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_V3_LOW,     stfs.alarmParam_ST_V3_LOW);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_V4_HIGH,    stfs.alarmParam_ST_V4_HIGH);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_V4_LOW,     stfs.alarmParam_ST_V4_LOW);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_V5_HIGH,    stfs.alarmParam_ST_V5_HIGH);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_V5_LOW,     stfs.alarmParam_ST_V5_LOW);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_V6_HIGH,    stfs.alarmParam_ST_V6_HIGH);
    Q_EMIT sendECGAlarmBoard (ST_PHYS_V6_LOW,     stfs.alarmParam_ST_V6_LOW);
}

void Ecg::resetRateInput()
{
    CS.UserInputs.HR = -1;

    lastRateArr = arrhythmiaFinalSituation{};

    physAlarms();
}

void Ecg::publishRateCandidates()
{
    output high = FS.alarmParam_HR_HIGH;
    output low = FS.alarmParam_HR_LOW;

    // Preserve the current ECG priority.
    if (isActive(lastRateArr.alarmParam_ARR_ExtremeTachy)) {
        high = lastRateArr.alarmParam_ARR_ExtremeTachy;
    }
    else if (isActive(lastRateArr.alarmParam_ARR_Tachy)) {
        high = lastRateArr.alarmParam_ARR_Tachy;
    }

    if (isActive(lastRateArr.alarmParam_ARR_ExtremeBrady)) {
        low = lastRateArr.alarmParam_ARR_ExtremeBrady;
    }
    else if (isActive(lastRateArr.alarmParam_ARR_Brady)) {
        low = lastRateArr.alarmParam_ARR_Brady;
    }

    // HeartRateAlarm decides whether ECG is the effective source.
    Q_EMIT sendRateCandidates(
        CS.UserInputs.HR,
        high,
        low
    );
}

