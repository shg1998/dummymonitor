#include <QPointer>
#include "arr.h"
#include "qcoreevent.h"
#include "qdatetime.h"
#include "qdebug.h"

Arr::Arr(QObject *parent)
    : QObject{parent}
{
    for (int u = EnumECG::ECG_ARRHYTHMIA_ASYSTOLE; u <= EnumECG::ECG_ARRHYTHMIA_PACER_NOT_PACING; u++)
    {
        heldFlags.append (false);
    }
    startTimer(HOLDING_PERIOD);
}

void Arr::resetHoldedFlags()
{
    for (int u = EnumECG::ECG_ARRHYTHMIA_ASYSTOLE; u <= EnumECG::ECG_ARRHYTHMIA_PACER_NOT_PACING; u++)
    {
        heldFlags[u] = false;
    }
}

void Arr::transferActiveFlags(arrhythmiaCurrentSituation temp)
{
    currentNumberOfTrues = 0;
    // current flags                previous flags (false)                                                           current latched flag
    // ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
    if (temp.asys           && !heldFlags[EnumECG::ECG_ARRHYTHMIA_ASYSTOLE]          ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_ASYSTOLE]           = temp.asys           ; currentNumberOfTrues ++;};
    if (temp.vFibVTach      && !heldFlags[EnumECG::ECG_ARRHYTHMIA_VFIB]              ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_VFIB]               = temp.vFibVTach      ; currentNumberOfTrues ++;};
    if (temp.vTach          && !heldFlags[EnumECG::ECG_ARRHYTHMIA_VTACH]             ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_VTACH]              = temp.vTach          ; currentNumberOfTrues ++;};
    if (temp.ventBrady      && !heldFlags[EnumECG::ECG_ARRHYTHMIA_VENT_BRADY]        ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_VENT_BRADY]         = temp.ventBrady      ; currentNumberOfTrues ++;};
    if (temp.extremeTachy   && !heldFlags[EnumECG::ECG_ARRHYTHMIA_EXTREME_TACHY]     ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_EXTREME_TACHY]      = temp.extremeTachy   ; currentNumberOfTrues ++;};
    if (temp.extremeBrady   && !heldFlags[EnumECG::ECG_ARRHYTHMIA_EXTREME_BRADY]     ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_EXTREME_BRADY]      = temp.extremeBrady   ; currentNumberOfTrues ++;};
    if (temp.RonT           && !heldFlags[EnumECG::ECG_ARRHYTHMIA_RONT]              ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_RONT]               = temp.RonT           ; currentNumberOfTrues ++;};
    if (temp.runPVCs        && !heldFlags[EnumECG::ECG_ARRHYTHMIA_RUN_PVCS]          ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_RUN_PVCS]           = temp.runPVCs        ; currentNumberOfTrues ++;};
    if (temp.couplet        && !heldFlags[EnumECG::ECG_ARRHYTHMIA_COUPLET]           ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_COUPLET]            = temp.couplet        ; currentNumberOfTrues ++;};
    if (temp.multiformPvc   && !heldFlags[EnumECG::ECG_ARRHYTHMIA_MULTIFORM_PVC]     ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_MULTIFORM_PVC]      = temp.multiformPvc   ; currentNumberOfTrues ++;};
    if (temp.pvc            && !heldFlags[EnumECG::ECG_ARRHYTHMIA_PVC]               ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_PVC]                = temp.pvc            ; currentNumberOfTrues ++;};
    if (temp.bigeminy       && !heldFlags[EnumECG::ECG_ARRHYTHMIA_BIGEMINY]          ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_BIGEMINY]           = temp.bigeminy       ; currentNumberOfTrues ++;};
    if (temp.trigeminy      && !heldFlags[EnumECG::ECG_ARRHYTHMIA_TRIGEMINY]         ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_TRIGEMINY]          = temp.trigeminy      ; currentNumberOfTrues ++;};
    if (temp.tachy          && !heldFlags[EnumECG::ECG_ARRHYTHMIA_TACHY]             ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_TACHY]              = temp.tachy          ; currentNumberOfTrues ++;};
    if (temp.brady          && !heldFlags[EnumECG::ECG_ARRHYTHMIA_BRADY]             ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_BRADY]              = temp.brady          ; currentNumberOfTrues ++;};
    if (temp.pacerNotCapture&& !heldFlags[EnumECG::ECG_ARRHYTHMIA_PACER_NOT_CAPTURE] ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_PACER_NOT_CAPTURE]  = temp.pacerNotCapture; currentNumberOfTrues ++;};
    if (temp.pacerNotPacing && !heldFlags[EnumECG::ECG_ARRHYTHMIA_PACER_NOT_PACING]  ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_PACER_NOT_PACING]   = temp.pacerNotPacing ; currentNumberOfTrues ++;};
    if (temp.missedBeat     && !heldFlags[EnumECG::ECG_ARRHYTHMIA_MISSED_BEAT]       ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_MISSED_BEAT]        = temp.missedBeat     ; currentNumberOfTrues ++;};
    if (temp.nonsusVtach    && !heldFlags[EnumECG::ECG_ARRHYTHMIA_NON_SUS_VTACH]     ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_NON_SUS_VTACH]      = temp.nonsusVtach    ; currentNumberOfTrues ++;};
    if (temp.ventRhythm     && !heldFlags[EnumECG::ECG_ARRHYTHMIA_VENT_RHYTHM]       ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_VENT_RHYTHM]        = temp.ventRhythm     ; currentNumberOfTrues ++;};
    if (temp.pause          && !heldFlags[EnumECG::ECG_ARRHYTHMIA_PAUSE]             ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_PAUSE]              = temp.pause          ; currentNumberOfTrues ++;};
    if (temp.irrRhythm      && !heldFlags[EnumECG::ECG_ARRHYTHMIA_IRREGULAR]         ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_IRREGULAR]          = temp.irrRhythm      ; currentNumberOfTrues ++;};
    if (temp.aFib           && !heldFlags[EnumECG::ECG_ARRHYTHMIA_AFIB]              ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_AFIB]               = temp.aFib           ; currentNumberOfTrues ++;};
    if (temp.pvcPerMin      && !heldFlags[EnumECG::ECG_ARRHYTHMIA_PVC_PER_MINUTE]    ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_PVC_PER_MINUTE]     = temp.pvcPerMin      ; currentNumberOfTrues ++;};
    if (temp.pausePerMin    && !heldFlags[EnumECG::ECG_ARRHYTHMIA_PAUSE_PER_MINUTE]  ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_PAUSE_PER_MINUTE]   = temp.pausePerMin    ; currentNumberOfTrues ++;};


    if (temp.aFibEnd        && !heldFlags[EnumECG::ECG_ARRHYTHMIA_AFIB_END]          ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_AFIB_END]           = temp.aFibEnd        ; currentNumberOfTrues ++;
                                                                                          heldFlags[EnumECG::ECG_ARRHYTHMIA_AFIB]               = temp.aFib           ; }; // the item must be removed

    if (temp.irrRhythmEnd   && !heldFlags[EnumECG::ECG_ARRHYTHMIA_IRREGULAR_END]     ) {heldFlags[EnumECG::ECG_ARRHYTHMIA_IRREGULAR_END]      = temp.irrRhythmEnd   ; currentNumberOfTrues ++;
                                                                                          heldFlags[EnumECG::ECG_ARRHYTHMIA_IRREGULAR]          = temp.irrRhythm      ; }; // the item must be removed



    if (timerId != -2 && currentNumberOfTrues > 0) // a NEW true happened.
    {
        // re-start timer
        killTimer (timerId);
        startTimer (HOLDING_PERIOD);
    }

    handleRefractoryPeriod();
}

void Arr::handleRefractoryPeriod()
{
    if (heldFlags[EnumECG::ECG_ARRHYTHMIA_COUPLET]) // start of condition
    {
        if (refrac.couplet == false)
        {
            prevFlag.couplet = true;
        }
        else  // in refractory period
        {
            heldFlags[EnumECG::ECG_ARRHYTHMIA_COUPLET] = false; // remove the holded condition and wait till refrac. period is end.
        }
    }
    else if (prevFlag.couplet && !refrac.couplet)       // end of condition
    {
        refrac.couplet = true;
        timerCouplet->singleShot (REFRACTORY_PERIOD, [this]()
        {
            prevFlag.couplet = false;
            refrac.couplet = false;
        });
    }

    if (heldFlags[EnumECG::ECG_ARRHYTHMIA_RONT]) // start of condition
    {
        if (refrac.rOnT == false)
        {
            prevFlag.rOnT = true;
        }
        else  // in refractory period
        {
            heldFlags[EnumECG::ECG_ARRHYTHMIA_RONT] = false; // remove the holded condition and wait till refrac. period is end.
        }
    }
    else if (prevFlag.rOnT && !refrac.rOnT)       // end of condition
    {
        refrac.rOnT = true;
        timerRonT->singleShot (REFRACTORY_PERIOD, [this]()
        {
            prevFlag.rOnT = false;
            refrac.rOnT = false;
        });
    }

    if (heldFlags[EnumECG::ECG_ARRHYTHMIA_PVC_PER_MINUTE]) // start of condition
    {
        if (refrac.pvcPerMin == false)
        {
            prevFlag.pvcPerMin = true;
        }
        else  // in refractory period
        {
            heldFlags[EnumECG::ECG_ARRHYTHMIA_PVC_PER_MINUTE] = false; // remove the holded condition and wait till refrac. period is end.
        }
    }
    else if (prevFlag.pvcPerMin && !refrac.pvcPerMin)       // end of condition
    {
        refrac.pvcPerMin = true;
        timerPvcPerMin->singleShot (REFRACTORY_PERIOD, [this]()
        {
            prevFlag.pvcPerMin = false;
            refrac.pvcPerMin = false;
        });
    }


    if (heldFlags[EnumECG::ECG_ARRHYTHMIA_MULTIFORM_PVC]) // start of condition
    {
        if (refrac.multiForm == false)
        {
            prevFlag.multiForm = true;
        }
        else  // in refractory period
        {
            heldFlags[EnumECG::ECG_ARRHYTHMIA_MULTIFORM_PVC] = false; // remove the holded condition and wait till refrac. period is end.
        }
    }
    else if (prevFlag.multiForm && !refrac.multiForm)       // end of condition
    {
        refrac.multiForm = true;
        timerMultiForm->singleShot (REFRACTORY_PERIOD, [this]()
        {
            prevFlag.multiForm = false;
            refrac.multiForm = false;
        });
    }


    if (heldFlags[EnumECG::ECG_ARRHYTHMIA_PVC]) // start of condition
    {
        if (refrac.pvc == false)
        {
            prevFlag.pvc = true;
        }
        else  // in refractory period
        {
            heldFlags[EnumECG::ECG_ARRHYTHMIA_PVC] = false; // remove the holded condition and wait till refrac. period is end.
        }
    }
    else if (prevFlag.pvc && !refrac.pvc)       // end of condition
    {
        refrac.pvc = true;
        timerPvc->singleShot (REFRACTORY_PERIOD, [this]()
        {
            prevFlag.pvc = false;
            refrac.pvc = false;
        });
    }

    if (heldFlags[EnumECG::ECG_ARRHYTHMIA_MISSED_BEAT]) // start of condition
    {
        if (refrac.missedBeat == false)
        {
            prevFlag.missedBeat = true;
        }
        else  // in refractory period
        {
            heldFlags[EnumECG::ECG_ARRHYTHMIA_MISSED_BEAT] = false; // remove the holded condition and wait till refrac. period is end.
        }
    }
    else if (prevFlag.missedBeat && !refrac.missedBeat)       // end of condition
    {
        refrac.missedBeat = true;
        timerMissedBeat->singleShot (REFRACTORY_PERIOD, [this]()
        {
            prevFlag.missedBeat = false;
            refrac.missedBeat = false;
        });
    }


    if (heldFlags[EnumECG::ECG_ARRHYTHMIA_PACER_NOT_CAPTURE]) // start of condition
    {
        if (refrac.pacerNotCapture == false)
        {
            prevFlag.pacerNotCapture = true;
        }
        else  // in refractory period
        {
            heldFlags[EnumECG::ECG_ARRHYTHMIA_PACER_NOT_CAPTURE] = false; // remove the holded condition and wait till refrac. period is end.
        }
    }
    else if (prevFlag.pacerNotCapture && !refrac.pacerNotCapture)       // end of condition
    {
        refrac.pacerNotCapture = true;
        timerPacerNotCapture->singleShot (REFRACTORY_PERIOD, [this]()
        {
            prevFlag.pacerNotCapture = false;
            refrac.pacerNotCapture = false;
        });
    }

    if (heldFlags[EnumECG::ECG_ARRHYTHMIA_PACER_NOT_PACING]) // start of condition
    {
        if (refrac.pacerNotPacing == false)
        {
            prevFlag.pacerNotPacing = true;
        }
        else  // in refractory period
        {
            heldFlags[EnumECG::ECG_ARRHYTHMIA_PACER_NOT_PACING] = false; // remove the holded condition and wait till refrac. period is end.
        }
    }
    else if (prevFlag.pacerNotPacing && !refrac.pacerNotPacing)       // end of condition
    {
        refrac.pacerNotPacing = true;
        timerPacerNotPacing->singleShot (REFRACTORY_PERIOD, [this]()
        {
            prevFlag.pacerNotPacing = false;
            refrac.pacerNotPacing = false;
        });
    }

}

void Arr::timerEvent(QTimerEvent *event)
{
    timerId = event->timerId();
    resetHoldedFlags();
    Arr::getArrFlagConditions(AcsCopy);
}

void Arr::getArrFlagConditions(const arrhythmiaCurrentSituation ACS)
{
    transferActiveFlags(ACS);
    AcsCopy = ACS;
    arrhythmiaFinalSituation AFS;


    output O;
    QDateTime date = QDateTime::currentDateTime ();
    QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
    O.alarmEndTime = formattedTime;

    if (heldFlags[EnumECG::ECG_ARRHYTHMIA_ASYSTOLE]           && ACS.ASYSAlarmActivated)
    {
        O.alarmMsg = "ASYSTOLE";
        O.alarmParameterValue = 0;
        O.alarmLevel = ACS.asysLevel;
        AFS.alarmParam_ARR_ASYS = O;
        Q_EMIT sendArrAlarmConditionToECG (AFS);

        return;
    }

    else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_VFIB]               && ACS.VFibVTachAlarmActivated)
    {
        O.alarmMsg = "VFIB/VTACH";
        O.alarmParameterValue = 0;
        O.alarmLevel = ACS.vFibLevel;
        AFS.alarmParam_ARR_VFibVTach = O;
        Q_EMIT sendArrAlarmConditionToECG (AFS);
        return;
    }

    else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_VTACH] && ACS.VTachAlarmActivated)
    {
        O.alarmMsg = "VTACH";
        O.alarmParameterValue = 0;
        O.alarmLevel = ACS.vTachLevel;
        AFS.alarmParam_ARR_VTach = O;
        Q_EMIT sendArrAlarmConditionToECG (AFS);
        return;
    }

    else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_VENT_BRADY] && ACS.VentBradyAlarmActivated)
    {
        O.alarmMsg = "VentBrady";
        O.alarmParameterValue = 0;
        O.alarmLevel = ACS.vBradyLevel;
        AFS.alarmParam_ARR_VentBrady = O;
        Q_EMIT sendArrAlarmConditionToECG (AFS);
        return;
    }

    if (heldFlags[EnumECG::ECG_ARRHYTHMIA_AFIB] && ACS.AFibAlarmActivated)
    {
        O.alarmMsg = "AFIB";
        O.alarmParameterValue = 0;
        O.alarmLevel = ACS.aFibLevel;
        AFS.alarmParam_ARR_AFib = O;
    }
    else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_IRREGULAR] && ACS.IrrRhythmAlarmActivated)
    {
        O.alarmMsg = "IRREG. RHYTHM";
        O.alarmParameterValue = 0;
        O.alarmLevel = ACS.irrLevel;
        AFS.alarmParam_ARR_IrrRhythm = O;
    }


    if (heldFlags[EnumECG::ECG_ARRHYTHMIA_AFIB_END] && ACS.AFibAlarmActivated)
    {
        O.alarmMsg = "AFIB END";
        O.alarmParameterValue = 0;
        O.alarmLevel = EnumALARM::ALARM_LEVEL_4;
        AFS.alarmParam_ARR_AFib_End = O;

    }

    else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_IRREGULAR_END]  && ACS.IrrRhythmAlarmActivated)
    {
        O.alarmMsg = "IRREG. RHYTHM END";
        O.alarmParameterValue = 0;
        O.alarmLevel = EnumALARM::ALARM_LEVEL_4;
        AFS.alarmParam_ARR_IrrRhythm_End = O;
    }

    // EXT TACHY, EXT BRADY
    if ((heldFlags[EnumECG::ECG_ARRHYTHMIA_EXTREME_BRADY] && ACS.ExtremeBradyAlarmActivated) || (heldFlags[EnumECG::ECG_ARRHYTHMIA_EXTREME_TACHY] && ACS.ExtremeTachyAlarmActivated))
    {
        if (heldFlags[EnumECG::ECG_ARRHYTHMIA_EXTREME_BRADY] && ACS.ExtremeBradyAlarmActivated)
        {
            O.alarmParameterValue = ACS.HR;
            O.alarmMsg = "EXT BRADY";
            O.alarmLevel = ACS.exBradyLevel;
            O.alarmParameterLimLow = ACS.HR_LIMIT_EXT_BRADY;
            AFS.alarmParam_ARR_ExtremeBrady = O;
            // reset for continue with next conditions
            O.alarmParameterLimLow = -1;
            O.alarmParameterLimHigh = -1;
            O.physioAlarmSituation = -1;
        }

        if (heldFlags[EnumECG::ECG_ARRHYTHMIA_EXTREME_TACHY] && ACS.ExtremeTachyAlarmActivated)
        {
            O.alarmParameterValue = ACS.HR;
            O.alarmMsg = "EXT TACHY";
            O.alarmLevel = ACS.exTachyLevel;
            O.alarmParameterLimHigh = ACS.HR_LIMIT_EXT_TACHY;
            AFS.alarmParam_ARR_ExtremeTachy = O;
            // reset for continue with next conditions
            O.alarmParameterLimLow = -1;
            O.alarmParameterLimHigh = -1;
            O.physioAlarmSituation = -1;
        }
        Q_EMIT sendArrAlarmConditionToECG (AFS);
        return;

    }

    else
    {
        // PVC alarm chain
        //-------------------------
        if (heldFlags[EnumECG::ECG_ARRHYTHMIA_VENT_RHYTHM] && ACS.VentRhythmAlarmActivated)
        {
            O.alarmMsg = "VENT RHYTHM";
            O.alarmParameterValue = 0;
            O.alarmLevel = ACS.vRhythmLevel;
            AFS.alarmParam_ARR_VentRhythm = O;
        }
        else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_NON_SUS_VTACH] && ACS.NonsusVTachAlarmActivated)
        {
            O.alarmMsg = "NON SUS. VT";
            O.alarmParameterValue = 0;
            O.alarmLevel = ACS.nonSusLevel;
            AFS.alarmParam_ARR_NonsusVTach = O;
        }
        else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_RUN_PVCS] && ACS.RunPVCAlarmActivated)
        {
            O.alarmMsg = "RUN PVC";
            O.alarmParameterValue = 0;
            O.alarmLevel = ACS.runLevel;
            AFS.alarmParam_ARR_RunPVC = O;
        }
        else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_COUPLET] && ACS.CoupletAlarmActivated)
        {
            O.alarmMsg = "COUPLET";
            O.alarmParameterValue = 0;
            O.alarmLevel = ACS.coupletLevel;
            AFS.alarmParam_ARR_Couplet = O;
        }
        else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_RONT] && ACS.RonTAlarmActivated)
        {
            O.alarmMsg = "R ON T";
            O.alarmParameterValue = 0;
            O.alarmLevel = ACS.rOnTLevel;
            AFS.alarmParam_ARR_RonT = O;
        }
        else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_BIGEMINY] && ACS.BigeminyAlarmActivated)
        {
            O.alarmMsg = "BIGEMINY";
            O.alarmParameterValue = 0;
            O.alarmLevel = ACS.bigemLevel;
            AFS.alarmParam_ARR_Bigeminy = O;
        }
        else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_TRIGEMINY]   && ACS.TrigeminyAlarmActivated)
        {
            O.alarmMsg = "TRIGEMINY";
            O.alarmParameterValue = 0;
            O.alarmLevel = ACS.trigemLevel;
            AFS.alarmParam_ARR_Trigeminy = O;
        }
        else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_PVC_PER_MINUTE]  && ACS.PVCperMinAlarmActivated)
        {
            O.alarmMsg = "PVCs/min";
            O.alarmParameterValue = ACS.PVC_PER_MIN_VALUE;
            O.alarmParameterLimHigh = ACS.PVC_PER_MIN_LIM;
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_HIGH;
            O.alarmLevel = ACS.pvcPerMinLevel;
            AFS.alarmParam_ARR_PVCperMin = O;
            // reset for continue with next conditions
            O.alarmParameterLimLow = -1;
            O.alarmParameterLimHigh = -1;
            O.physioAlarmSituation = -1;
        }
        else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_MULTIFORM_PVC] && ACS.MultiformPVCAlarmActivated && !refrac.multiForm)
        {
            O.alarmMsg = "MULTI FORM PVCs";
            O.alarmParameterValue = 0;
            O.alarmLevel = ACS.multiFormLevel;
            AFS.alarmParam_ARR_MultiformPVC = O;
        }
        else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_PVC] && ACS.PVCAlarmActivated)
        {
            O.alarmMsg = "PVC";
            O.alarmParameterValue = 0;
            O.alarmLevel = ACS.pvcLevel;
            AFS.alarmParam_ARR_PVC = O;
        }


        // Beat detection alarm chain
        //-------------------------
        if (heldFlags[EnumECG::ECG_ARRHYTHMIA_PAUSE_PER_MINUTE] && ACS.PauseperMinAlarmActivated)
        {
            O.alarmMsg = "PAUSEs/min";
            O.alarmParameterValue = ACS.PAUSE_PER_MIN_VALUE;
            O.alarmParameterLimHigh = ACS.PAUSE_PER_MIN_LIM;
            O.physioAlarmSituation = EnumALARM::ALARM_SITUATION_HIGH;
            O.alarmLevel = ACS.pausePerMinLevel;
            AFS.alarmParam_ARR_PauseperMin = O;
            // reset for continue with next conditions
            O.alarmParameterLimLow = -1;
            O.alarmParameterLimHigh = -1;
            O.physioAlarmSituation = -1;
        }
        else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_PAUSE] && ACS.PauseAlarmActivated)
        {
            O.alarmMsg = "PAUSE";
            O.alarmParameterValue = 0;
            O.alarmLevel = ACS.pauseLevel;
            AFS.alarmParam_ARR_Pause = O;
        }

        else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_PACER_NOT_CAPTURE] && ACS.PacerNotCaptureAlarmActivated)
        {
            O.alarmMsg = "PACER NOT CAPTURE";
            O.alarmParameterValue = 0;
            O.alarmLevel = ACS.pncLevel;
            AFS.alarmParam_ARR_PacerNotCapture = O;
        }
        else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_PACER_NOT_PACING] && ACS.PacerNotPacingAlarmActivated)
        {
            O.alarmMsg = "PACER NOT PACING";
            O.alarmParameterValue = 0;
            O.alarmLevel = ACS.pnpLevel;
            AFS.alarmParam_ARR_PacerNotPacing = O;
        }
        else if (heldFlags[EnumECG::ECG_ARRHYTHMIA_MISSED_BEAT]  && ACS.MissedBeatAlarmActivated)
        {
            O.alarmMsg = "MISSED BEAT";
            O.alarmParameterValue = 0;
            O.alarmLevel = ACS.missedLevel;
            AFS.alarmParam_ARR_MissedBeat = O;
        }

        // Rate alarm chain
        //-------------------------
        if (heldFlags[EnumECG::ECG_ARRHYTHMIA_TACHY] && ACS.TachyAlarmActivated)
        {
            O.alarmParameterValue = ACS.HR;
            O.alarmMsg = "TACHY";
            O.alarmLevel = ACS.tachyLevel;
            O.alarmParameterLimHigh = ACS.HR_LIMIT_TACHY;
            AFS.alarmParam_ARR_Tachy = O;
            // reset for continue with next conditions
            O.alarmParameterLimLow = -1;
            O.alarmParameterLimHigh = -1;
            O.physioAlarmSituation = -1;
        }
        if (heldFlags[EnumECG::ECG_ARRHYTHMIA_BRADY] && ACS.BradyAlarmActivated)
        {
            O.alarmParameterValue = ACS.HR;
            O.alarmMsg = "BRADY";
            O.alarmParameterLimLow = ACS.HR_LIMIT_BRADY;
            O.alarmLevel = ACS.bradyLevel;
            AFS.alarmParam_ARR_Brady = O;
            // reset for continue with next conditions
            O.alarmParameterLimLow = -1;
            O.alarmParameterLimHigh = -1;
            O.physioAlarmSituation = -1;
        }
    }
    Q_EMIT sendArrAlarmConditionToECG (AFS);

}
