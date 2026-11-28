#include "ArrhythmiaAlg.h"

void ArrhythmiaAlg::ArrhythmiaAlgInit(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut)
{
    if (isInitiated) return;

    //Init ArrhythmiaAlg inputs
    ArrhythmiaAlgIn->ecgSample = 0;
    ArrhythmiaAlgIn->hrValue = HR_INVALID;
    ArrhythmiaAlgIn->paceLabel = false;
    ArrhythmiaAlgIn->paceDetectSetting = false;

    ArrhythmiaAlgIn->delay = 0;
    ArrhythmiaAlgIn->beatType = UNKNOWN;
    ArrhythmiaAlgIn->beatMatch = 0;
    ArrhythmiaAlgIn->pWaveFlag = true;

    for (Int i = 0; i < ECG_ARRHYTHMIA_SIZE; i++)
    {
        ArrhythmiaAlgIn->arrhythmiaOnOff[i] = true;
    }

    ArrhythmiaAlgIn->vTachPvcs = 6;
    ArrhythmiaAlgIn->vTachRate = 130;
    ArrhythmiaAlgIn->vBradyPvcs = 5;
    ArrhythmiaAlgIn->vBradyRate = 40;

    ArrhythmiaAlgIn->extremeTachyRate = 160;
    ArrhythmiaAlgIn->extremeBradyRate = 35;
    ArrhythmiaAlgIn->tachyRate = 120;
    ArrhythmiaAlgIn->bradyRate = 50;

    ArrhythmiaAlgIn->pvcPerMinCount = 10;
    ArrhythmiaAlgIn->pausePerMinCount = 8;

    ArrhythmiaAlgIn->pauseThreshold = 2.0;

    ArrhythmiaAlgIn->multiformWindow = 15;

    ArrhythmiaAlgIn->aFibIrrEndTime = 0;

    //Init ArrhythmiaAlg outputs
    for (Int i = 0; i < ECG_ARRHYTHMIA_SIZE; i++)
    {
        ArrhythmiaAlgOut->arrhythmiaList[i] = false;
        ArrhythmiaAlgOut->arrhythmiaListSorted[i] = false;
    }
    for (Int i = 0; i < ECG_ARR_PER_MIN_VALUE_SIZE; i++)
    {
        ArrhythmiaAlgOut->arrPerMinValue[i] = ARR_INVALID;
    }

    //Init counters
    sampleCounter = 0;
    firstBeatCounter = 0;

    //Init beat buffers
    for (Int i = 0; i < BEAT_BUFFER_COUNT; i++)
    {
        rrBuffer[i] = RR_INVALID;
        beatTypeBuffer[i] = UNKNOWN;
        beatMatchBuffer[i] = 0;
        pWaveFlagBuffer[i] = true;
    }

    //Init arrhy/min tempCounters, tempBuffers
    tempPvcCounter = 0;
    tempPauseCounter = 0;
    tempVpbCounter = 0;
    tempCoupletCounter = 0;
    tempMissedBeatCounter = 0;
    tempRonTCounter = 0;
    tempPncCounter = 0;
    tempPnpCounter = 0;

    for (Int i = 0; i < ARRHY_PER_MIN_BUFF_COUNT; i++)
    {
        tempPvcBuffer[i] = 0;
        tempPauseBuffer[i] = 0;
        tempVpbBuffer[i] = 0;
        tempCoupletBuffer[i] = 0;
        tempMissedBeatBuffer[i] = 0;
        tempROnTBuffer[i] = 0;
        tempPncBuffer[i] = 0;
        tempPnpBuffer[i] = 0;
    }

    timeCounterArrhyPerMinute = 0;
    bufferIndexArrhyPerMinute = 0;

    paceCounterCurrentBeat = 0;
    paceCountPreviousBeat = 0;

    timeCounterIrregularEnd = 0;
    timeCounterAFibEnd = 0;

    for (Int i = 0; i < V_FIB_BUFFER_COUNT; i++)
    {
        vFibLabelBuffer[i] = false;
    }

    Shock.ShockAlgInit(&ShockAlgIn, &ShockAlgOut);

    isInitiated = true;
}

void ArrhythmiaAlg::ArrhythmiaAlgMain(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut)
{
    isInitiated = false;

    sampleCounter++;
    timeCounterArrhyPerMinute++;
    if (ArrhythmiaAlgIn->paceLabel)
    {
        paceCounterCurrentBeat += 1;
    }

    if (ArrhythmiaAlgIn->delay)
    {
        firstBeatCounter++;
        if (firstBeatCounter >= FIRST_BEATS_REJECT_COUNT)        //reject first rr interval
        {
            firstBeatCounter = FIRST_BEATS_REJECT_COUNT;
            updateBeatBuffers(sampleCounter - ArrhythmiaAlgIn->delay, ArrhythmiaAlgIn->beatType, ArrhythmiaAlgIn->beatMatch, ArrhythmiaAlgIn->pWaveFlag);

            pvcBasedArrhythmiaDetection(ArrhythmiaAlgIn, ArrhythmiaAlgOut);
            beatBasedArrhythmiaDetection(ArrhythmiaAlgIn, ArrhythmiaAlgOut);
            aFibArrhythmiaDetection(ArrhythmiaAlgIn, ArrhythmiaAlgOut);

            updateTempCounters(ArrhythmiaAlgIn, ArrhythmiaAlgOut);
        }

        sampleCounter = ArrhythmiaAlgIn->delay;
    }

    if (timeCounterArrhyPerMinute >= ARRHY_PER_MIN_UPDATE_TIME * SAMPLE_RATE && firstBeatCounter >= FIRST_BEATS_REJECT_COUNT)
    {
        measureArrhyPerMinute(ArrhythmiaAlgIn, ArrhythmiaAlgOut);
    }


    rateBasedArrhythmiaDetection(ArrhythmiaAlgIn, ArrhythmiaAlgOut);
    vFibArrhythmiaDetection(ArrhythmiaAlgIn, ArrhythmiaAlgOut);

    if (ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_VFIB] || ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_ASYSTOLE])
    {
        for (Int i = 0; i < ECG_ARR_PER_MIN_VALUE_SIZE; i++)
        {
            ArrhythmiaAlgOut->arrPerMinValue[i] = 0;
        }

        if (ArrhythmiaAlgIn->paceDetectSetting)
        {
            ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_MISSED_BEAT] = ARR_INVALID;
            ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_PAUSE] = ARR_INVALID;
        }
        else
        {
            ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_PNC] = ARR_INVALID;
            ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_PNP] = ARR_INVALID;
        }

        //Init arrhy/min tempCounters, tempBuffers
        tempPvcCounter = 0;
        tempPauseCounter = 0;
        tempVpbCounter = 0;
        tempCoupletCounter = 0;
        tempMissedBeatCounter = 0;
        tempRonTCounter = 0;
        tempPncCounter = 0;
        tempPnpCounter = 0;

        for (Int i = 0; i < ARRHY_PER_MIN_BUFF_COUNT; i++)
        {
            tempPvcBuffer[i] = 0;
            tempPauseBuffer[i] = 0;
            tempVpbBuffer[i] = 0;
            tempCoupletBuffer[i] = 0;
            tempMissedBeatBuffer[i] = 0;
            tempROnTBuffer[i] = 0;
            tempPncBuffer[i] = 0;
            tempPnpBuffer[i] = 0;
        }

        timeCounterArrhyPerMinute = 0;
        bufferIndexArrhyPerMinute = 0;

        timeCounterIrregularEnd = 0;
        timeCounterAFibEnd = 0;
    }

    arrhythmiaAlarmChain(ArrhythmiaAlgIn, ArrhythmiaAlgOut);

}

void ArrhythmiaAlg::arrhythmiaAlarmChain(ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, ArrhythmiaAlgStrOut* ArrhythmiaAlgOut)
{
    // Clear previous output
    for (Int i = ECG_ARRHYTHMIA_ASYSTOLE; i < ECG_ARRHYTHMIA_SIZE; i++)
    {
        ArrhythmiaAlgOut->arrhythmiaListSorted[i] = false;
    }

    // Lethal chain
    if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_ASYSTOLE] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_ASYSTOLE])
    {
        ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_ASYSTOLE] = true;
    }
    else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_VFIB] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_VFIB])
    {
        ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_VFIB] = true;
    }
    else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_VTACH] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_VTACH])
    {
        ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_VTACH] = true;
    }
    else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_VENT_BRADY] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_VENT_BRADY])
    {
        ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_VENT_BRADY] = true;
    }
    else
    {
        // A-Fib chain
        if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_AFIB] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_AFIB])
        {
            ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_AFIB] = true;
        }
        else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_IRREGULAR] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_IRREGULAR])
        {
            ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_IRREGULAR] = true;
        }
        if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_AFIB] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_AFIB_END])
        {
            ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_AFIB_END] = true;
        }
        else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_IRREGULAR] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_IRREGULAR_END])
        {
            ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_IRREGULAR_END] = true;
        }

        // continue major chain
        if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_EXTREME_TACHY] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_EXTREME_TACHY])
        {
            ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_EXTREME_TACHY] = true;
        }
        else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_EXTREME_BRADY] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_EXTREME_BRADY])
        {
            ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_EXTREME_BRADY] = true;
        }
        else
        {
            // PVC chain
            if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_NON_SUS_VTACH] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_NON_SUS_VTACH])
            {
                ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_NON_SUS_VTACH] = true;
            }
            else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_VENT_RHYTHM] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_VENT_RHYTHM])
            {
                ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_VENT_RHYTHM] = true;
            }
            else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_RUN_PVCS] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_RUN_PVCS])
            {
                ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_RUN_PVCS] = true;
            }
            else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_COUPLET] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_COUPLET])
            {
                ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_COUPLET] = true;
            }
            else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_RONT] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_RONT])
            {
                ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_RONT] = true;
            }
            else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_BIGEMINY] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_BIGEMINY])
            {
                ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_BIGEMINY] = true;
            }
            else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_TRIGEMINY] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_TRIGEMINY])
            {
                ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_TRIGEMINY] = true;
            }
            else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_PVC_PER_MINUTE] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PVC_PER_MINUTE])
            {
                ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_PVC_PER_MINUTE] = true;
            }
            else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_MULTIFORM_PVC] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_MULTIFORM_PVC])
            {
                ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_MULTIFORM_PVC] = true;
            }
            else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_PVC] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PVC])
            {
                ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_PVC] = true;
            }

            // Beat chain
            if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_PAUSE_PER_MINUTE] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PAUSE_PER_MINUTE])
            {
                ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_PAUSE_PER_MINUTE] = true;
            }
            else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_PAUSE] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PAUSE])
            {
                ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_PAUSE] = true;
            }
            else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_MISSED_BEAT] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_MISSED_BEAT])
            {
                ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_MISSED_BEAT] = true;
            }
            else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_PACER_NOT_CAPTURE] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PACER_NOT_CAPTURE])
            {
                ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_PACER_NOT_CAPTURE] = true;
            }
            else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_PACER_NOT_PACING] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PACER_NOT_PACING])
            {
                ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_PACER_NOT_PACING] = true;
            }

            // Rate chain
            if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_TACHY] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_TACHY])
            {
                ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_TACHY] = true;
            }
            else if (ArrhythmiaAlgIn->arrhythmiaOnOff[ECG_ARRHYTHMIA_BRADY] && ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_BRADY])
            {
                ArrhythmiaAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_BRADY] = true;
            }
        }
    }
}

void ArrhythmiaAlg::updateBeatBuffers(Int newRr, Int beatType, Int beatMatch, bool pWaveFlag)
{
    // New value goes to 0 index of buffer and the oldest one is in last index of buffer

    for (Int i = BEAT_BUFFER_COUNT - 1; i > 0; i--)
    {
        rrBuffer[i] = rrBuffer[i - 1];
        beatTypeBuffer[i] = beatTypeBuffer[i - 1];
        beatMatchBuffer[i] = beatMatchBuffer[i - 1];
        pWaveFlagBuffer[i] = pWaveFlagBuffer[i - 1];
    }
    rrBuffer[0] = newRr;
    beatTypeBuffer[0] = beatType;
    beatMatchBuffer[0] = beatMatch;
    pWaveFlagBuffer[0] = pWaveFlag;
}

void ArrhythmiaAlg::updateTempCounters(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut)
{
    if (ArrhythmiaAlgIn->beatType == PVC)
    {
        tempPvcCounter++;
    }
    if (ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PAUSE])
    {
        tempPauseCounter++;
    }
    if (ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_MULTIFORM_PVC])
    {
        tempVpbCounter++;
    }
    if (ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_COUPLET])
    {
        tempCoupletCounter++;
    }
    if (ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_MISSED_BEAT])
    {
        tempMissedBeatCounter++;
    }
    if (ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_RONT])
    {
        tempRonTCounter++;
    }
    if (ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PACER_NOT_CAPTURE])
    {
        tempPncCounter++;
    }
    if (ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PACER_NOT_PACING])
    {
        tempPnpCounter++;
    }
}

void ArrhythmiaAlg::measureArrhyPerMinute(ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut)
{
    tempPvcBuffer[bufferIndexArrhyPerMinute] = tempPvcCounter;
    tempPauseBuffer[bufferIndexArrhyPerMinute] = tempPauseCounter;
    tempVpbBuffer[bufferIndexArrhyPerMinute] = tempVpbCounter;
    tempCoupletBuffer[bufferIndexArrhyPerMinute] = tempCoupletCounter;
    tempMissedBeatBuffer[bufferIndexArrhyPerMinute] = tempMissedBeatCounter;
    tempROnTBuffer[bufferIndexArrhyPerMinute] = tempRonTCounter;
    tempPncBuffer[bufferIndexArrhyPerMinute] = tempPncCounter;
    tempPnpBuffer[bufferIndexArrhyPerMinute] = tempPnpCounter;

    tempPvcCounter = 0;
    tempPauseCounter = 0;
    tempVpbCounter = 0;
    tempCoupletCounter = 0;
    tempMissedBeatCounter = 0;
    tempRonTCounter = 0;
    tempPncCounter = 0;
    tempPnpCounter = 0;

    timeCounterArrhyPerMinute = 0;
    bufferIndexArrhyPerMinute++;

    if (bufferIndexArrhyPerMinute >= ARRHY_PER_MIN_BUFF_COUNT)
    {
        bufferIndexArrhyPerMinute = 0;
    }

    for (Int i = 0; i < ECG_ARR_PER_MIN_VALUE_SIZE; i++)
    {
        ArrhythmiaAlgOut->arrPerMinValue[i] = 0;
    }


    for (Int i = 0; i < ARRHY_PER_MIN_BUFF_COUNT; i++)
    {
        ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_PVC] += tempPvcBuffer[i];
        ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_PAUSE] += tempPauseBuffer[i];
        ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_VPB] += tempVpbBuffer[i];
        ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_COUPLET] += tempCoupletBuffer[i];
        ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_MISSED_BEAT] += tempMissedBeatBuffer[i];
        ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_RONT] += tempROnTBuffer[i];
        ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_PNC] += tempPncBuffer[i];
        ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_PNP] += tempPnpBuffer[i];
    }

    if (ArrhythmiaAlgIn->paceDetectSetting)
    {
        ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_MISSED_BEAT] = ARR_INVALID;
        ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_PAUSE] = ARR_INVALID;
    }
    else
    {
        ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_PNC] = ARR_INVALID;
        ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_PNP] = ARR_INVALID;
    }
}

void ArrhythmiaAlg::pvcBasedArrhythmiaDetection(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut)
{
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_BIGEMINY] = checkBigeminy();
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_TRIGEMINY] = checkTrigeminy();
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_COUPLET] = checkCouplet();
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PVC] = checkPvc();
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_VTACH] = checkVTach(ArrhythmiaAlgIn->vTachPvcs, ArrhythmiaAlgIn->vTachRate);
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_NON_SUS_VTACH] = checkNonsusVTach(ArrhythmiaAlgIn->vTachPvcs, ArrhythmiaAlgIn->vTachRate);
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_VENT_RHYTHM] = checkVentRhythm(ArrhythmiaAlgIn->vBradyPvcs, ArrhythmiaAlgIn->vBradyRate, ArrhythmiaAlgIn->vTachRate);
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_VENT_BRADY] = checkVentBrady(ArrhythmiaAlgIn->vBradyPvcs, ArrhythmiaAlgIn->vBradyRate);
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_RUN_PVCS] = checkRunPvcs(ArrhythmiaAlgIn->vBradyPvcs, ArrhythmiaAlgIn->vTachRate);
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_RONT] = checkRonT(ArrhythmiaAlgIn->hrValue);
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_MULTIFORM_PVC] = checkMultiformPvc(ArrhythmiaAlgIn->multiformWindow);
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PVC_PER_MINUTE] = checkPvcPerMinute(ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_PVC], ArrhythmiaAlgIn->pvcPerMinCount);
}

void ArrhythmiaAlg::rateBasedArrhythmiaDetection(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut)
{
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_EXTREME_TACHY] = checkExtremeTachy(ArrhythmiaAlgIn->hrValue, ArrhythmiaAlgIn->extremeTachyRate);
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_EXTREME_BRADY] = checkExtremeBrady(ArrhythmiaAlgIn->hrValue, ArrhythmiaAlgIn->extremeBradyRate);
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_TACHY] = checkTachy(ArrhythmiaAlgIn->hrValue, ArrhythmiaAlgIn->tachyRate);
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_BRADY] = checkBrady(ArrhythmiaAlgIn->hrValue, ArrhythmiaAlgIn->bradyRate);
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_ASYSTOLE] = checkAsystole(ArrhythmiaAlgIn->hrValue);
}

void ArrhythmiaAlg::beatBasedArrhythmiaDetection(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut)
{
    if (ArrhythmiaAlgIn->paceDetectSetting == false)
    {
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_MISSED_BEAT] = checkMissedBeat(ArrhythmiaAlgIn->hrValue);
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PAUSE] = checkPause(ArrhythmiaAlgIn->pauseThreshold);
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PAUSE_PER_MINUTE] = checkPausePerMinute(ArrhythmiaAlgOut->arrPerMinValue[ECG_ARR_PER_MIN_VALUE_PAUSE], ArrhythmiaAlgIn->pausePerMinCount);

        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PACER_NOT_CAPTURE] = false;
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PACER_NOT_PACING] = false;
    }
    else
    {
        switch (checkPncPnp(ArrhythmiaAlgIn->hrValue))
        {
        case 0:
            ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PACER_NOT_CAPTURE] = false;
            ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PACER_NOT_PACING] = false;
            break;
        case 1:
            ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PACER_NOT_CAPTURE] = true;
            ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PACER_NOT_PACING] = false;
            break;
        case 2:
            ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PACER_NOT_CAPTURE] = false;
            ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PACER_NOT_PACING] = true;
            break;
        default:
            ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PACER_NOT_CAPTURE] = false;
            ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PACER_NOT_PACING] = false;
            break;
        }

        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_MISSED_BEAT] = false;
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PAUSE] = false;
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PAUSE_PER_MINUTE] = false;
    }
}

void ArrhythmiaAlg::aFibArrhythmiaDetection(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut)
{
    switch (checkIrregular(ArrhythmiaAlgIn->hrValue, ArrhythmiaAlgIn->aFibIrrEndTime, ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_IRREGULAR]))
    {
    case 0:
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_IRREGULAR] = false;
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_IRREGULAR_END] = false;
        break;
    case 1:
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_IRREGULAR] = true;
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_IRREGULAR_END] = false;
        break;
    case 2:
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_IRREGULAR] = false;
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_IRREGULAR_END] = true;
        break;
    default:
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_IRREGULAR] = false;
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_IRREGULAR_END] = false;
        break;
    }

    //TODO fix checkAFib()
    /*switch(checkAFib(ArrhythmiaAlgIn->hrValue, ArrhythmiaAlgIn->aFibIrrEndTime, ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_AFIB]))
    {
    case 0:
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_AFIB]       = false;
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_AFIB_END]   = false;
        break;
    case 1:
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_AFIB]       = true;
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_AFIB_END]   = false;
        break;
    case 2:
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_AFIB]       = false;
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_AFIB_END]   = true;
        break;
    default:
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_AFIB]       = false;
        ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_AFIB_END]   = false;
        break;
    }*/
    //TODO remove these lines after afib fix
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_AFIB]       = ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_IRREGULAR];
    ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_AFIB_END]   = ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_IRREGULAR_END];
}

void ArrhythmiaAlg::vFibArrhythmiaDetection(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut)
{
    ShockAlgIn.RawData = ArrhythmiaAlgIn->ecgSample * 10;  // ShockAlg: 1mV===2000
    Shock.ShockAlgMain(&ShockAlgIn, &ShockAlgOut);
    ShockAlgIn.BufferCounter++;

    if (ShockAlgIn.BufferCounter == ECG_LENGTH_SAMPLE)
    {
        for (Int i = V_FIB_BUFFER_COUNT - 1; i > 0; i--)
        {
            vFibLabelBuffer[i] = vFibLabelBuffer[i - 1];
        }

        if (ShockAlgOut.FinalLabel == SHOCK)
        {
            vFibLabelBuffer[0] = true;
        }
        else
        {
            vFibLabelBuffer[0] = false;
        }


        if (vFibLabelBuffer[0])    // if one segmant(4 sec) is vfib
        {
            ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_VFIB] = true;
        }
        else if (!vFibLabelBuffer[0] && !vFibLabelBuffer[1] && !vFibLabelBuffer[2] && !vFibLabelBuffer[3])   // if four segment(4sec) is not vfib
        {
            ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_VFIB] = false;
        }

        // Add for fix conflict of vfib with other ventricular arrhythmia
        if (ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_VTACH] || ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_VENT_BRADY] || ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_VENT_RHYTHM])
        {
            ArrhythmiaAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_VFIB] = false;
        }


        Shock.ShockAlgInit(&ShockAlgIn, &ShockAlgOut);
    }
}

bool ArrhythmiaAlg::checkBigeminy()
{
    //VN,VN,VN
    if (beatTypeBuffer[0] == NORMAL && beatTypeBuffer[1] == PVC && beatTypeBuffer[2] == NORMAL && beatTypeBuffer[3] == PVC && beatTypeBuffer[4] == NORMAL && beatTypeBuffer[5] == PVC)
    {
        return true;
    }
    //NV,NV,NV
    else if (beatTypeBuffer[0] == PVC && beatTypeBuffer[1] == NORMAL && beatTypeBuffer[2] == PVC && beatTypeBuffer[3] == NORMAL && beatTypeBuffer[4] == PVC && beatTypeBuffer[5] == NORMAL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool ArrhythmiaAlg::checkTrigeminy()
{
    //VNN,VNN,VNN
    if (beatTypeBuffer[0] == NORMAL && beatTypeBuffer[1] == NORMAL && beatTypeBuffer[2] == PVC && beatTypeBuffer[3] == NORMAL && beatTypeBuffer[4] == NORMAL && beatTypeBuffer[5] == PVC && beatTypeBuffer[6] == NORMAL && beatTypeBuffer[7] == NORMAL && beatTypeBuffer[8] == PVC)
    {
        return true;
    }
    //NVN,NVN,NVN
    else if (beatTypeBuffer[0] == NORMAL && beatTypeBuffer[1] == PVC && beatTypeBuffer[2] == NORMAL && beatTypeBuffer[3] == NORMAL && beatTypeBuffer[4] == PVC && beatTypeBuffer[5] == NORMAL && beatTypeBuffer[6] == NORMAL && beatTypeBuffer[7] == PVC && beatTypeBuffer[8] == NORMAL)
    {
        return true;
    }
    //NNV,NNV,NNV
    else if (beatTypeBuffer[0] == PVC && beatTypeBuffer[1] == NORMAL && beatTypeBuffer[2] == NORMAL && beatTypeBuffer[3] == PVC && beatTypeBuffer[4] == NORMAL && beatTypeBuffer[5] == NORMAL && beatTypeBuffer[6] == PVC && beatTypeBuffer[7] == NORMAL && beatTypeBuffer[8] == NORMAL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool ArrhythmiaAlg::checkCouplet()
{
    /* OLD Saadat Algorithm
    //NVV,NVV
    if(beatTypeBuffer[0]==NORMAL && beatTypeBuffer[1]==PVC && beatTypeBuffer[2]==PVC && beatTypeBuffer[3]==NORMAL && beatTypeBuffer[4]==PVC && beatTypeBuffer[5]==PVC)
    {
        return true;
    }
    //VVN,VVN
    else if(beatTypeBuffer[0]==PVC && beatTypeBuffer[1]==PVC && beatTypeBuffer[2]==NORMAL && beatTypeBuffer[3]==PVC && beatTypeBuffer[4]==PVC && beatTypeBuffer[5]==NORMAL)
    {
        return true;
    }
    //VNV,VNV
    else if(beatTypeBuffer[0]==PVC && beatTypeBuffer[1]==NORMAL && beatTypeBuffer[2]==PVC && beatTypeBuffer[3]==PVC && beatTypeBuffer[4]==NORMAL && beatTypeBuffer[5]==PVC)
    {
        return true;
    }
    else
    {
        return false;
    }
    */

    //New definition based on Mindray
    //NVVN
    if (beatTypeBuffer[0] == NORMAL && beatTypeBuffer[1] == PVC && beatTypeBuffer[2] == PVC && beatTypeBuffer[3] == NORMAL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool ArrhythmiaAlg::checkPvc()
{
    //NVNNN
    if (beatTypeBuffer[0] == NORMAL && beatTypeBuffer[1] == NORMAL && beatTypeBuffer[2] == NORMAL && beatTypeBuffer[3] == PVC && beatTypeBuffer[4] == NORMAL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool ArrhythmiaAlg::checkVTach(Int vTachPvcs, Int vTachRate)
{
    for (Int i = 0; i < vTachPvcs; i++)
    {
        if (beatTypeBuffer[i] != PVC)
        {
            return false;
        }
    }

    Float averageRr = 0;
    for (Int i = 0; i < vTachPvcs; i++)
    {
        if (rrBuffer[i] == RR_INVALID)
        {
            return false;
        }
        averageRr += rrBuffer[i];
    }
    averageRr /= vTachPvcs;

    Int tempRate = (Int)(60 / (averageRr / SAMPLE_RATE));

    if (tempRate >= vTachRate)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool ArrhythmiaAlg::checkNonsusVTach(Int vTachPvcs, Int vTachRate)
{
    if (beatTypeBuffer[0] == NORMAL)
    {
        Int tempPvcCounter = 0;
        for (Int i = 1; i <= vTachPvcs; i++)   //<= is important, Do NOT change it
        {
            if (beatTypeBuffer[i] == PVC)
            {
                tempPvcCounter++;
            }
            else if (beatTypeBuffer[i] == NORMAL)
            {
                break;
            }
            else
            {
                return false;
            }
        }
        if (tempPvcCounter > 2 && tempPvcCounter < vTachPvcs)    //< is important, Do NOT change it
        {
            Float averageRr = 0;
            for (Int i = 1; i < tempPvcCounter; i++)
            {
                if (rrBuffer[i] == RR_INVALID)
                {
                    return false;
                }
                averageRr += rrBuffer[i];
            }
            averageRr /= (tempPvcCounter - 1);

            Int tempRate = (Int)(60 / (averageRr / SAMPLE_RATE));

            if (tempRate >= vTachRate)
            {
                return true;
            }
            else
            {
                return false;
            }
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}

bool ArrhythmiaAlg::checkVentRhythm(Int vBradyPvcs, Int vBradyRate, Int vTachRate)
{
    for (Int i = 0; i < vBradyPvcs; i++)
    {
        if (beatTypeBuffer[i] != PVC)
        {
            return false;
        }
    }

    Float averageRr = 0;
    for (Int i = 0; i < vBradyPvcs; i++)
    {
        if (rrBuffer[i] == RR_INVALID)
        {
            return false;
        }
        averageRr += rrBuffer[i];
    }
    averageRr /= vBradyPvcs;

    Int tempRate = (Int)(60 / (averageRr / SAMPLE_RATE));

    if (tempRate < vTachRate && tempRate >= vBradyRate)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool ArrhythmiaAlg::checkVentBrady(Int vBradyPvcs, Int vBradyRate)
{
    for (Int i = 0; i < vBradyPvcs; i++)
    {
        if (beatTypeBuffer[i] != PVC)
        {
            return false;
        }
    }

    Float averageRr = 0;
    for (Int i = 0; i < vBradyPvcs; i++)
    {
        if (rrBuffer[i] == RR_INVALID)
        {
            return false;
        }
        averageRr += rrBuffer[i];
    }
    averageRr /= vBradyPvcs;

    Int tempRate = (Int)(60 / (averageRr / SAMPLE_RATE));

    if (tempRate < vBradyRate)
    {
        return true;
    }
    else
    {
        return false;
    }

}

bool ArrhythmiaAlg::checkRunPvcs(Int vBradyPvcs, Int vTachRate)
{
    if (beatTypeBuffer[0] == NORMAL)
    {
        Int tempPvcCounter = 0;
        for (Int i = 1; i <= vBradyPvcs; i++)  //<= is important, Do NOT change it
        {
            if (beatTypeBuffer[i] == PVC)
            {
                tempPvcCounter++;
            }
            else if (beatTypeBuffer[i] == NORMAL)
            {
                break;
            }
            else
            {
                return false;
            }
        }
        if (tempPvcCounter > 2 && tempPvcCounter < vBradyPvcs)   //< is important, Do NOT change it
        {
            Float averageRr = 0;
            for (Int i = 1; i < tempPvcCounter; i++)
            {
                if (rrBuffer[i] == RR_INVALID)
                {
                    return false;
                }
                averageRr += rrBuffer[i];
            }
            averageRr /= (tempPvcCounter - 1);

            Int tempRate = (Int)(60 / (averageRr / SAMPLE_RATE));

            if (tempRate < vTachRate)
            {
                return true;
            }
            else
            {
                return false;
            }
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}


bool ArrhythmiaAlg::checkExtremeTachy(Int hrValue, Int extremeTachyRate)
{
    if (hrValue == HR_INVALID || hrValue == 0)
    {
        return false;
    }
    else
    {
        if (hrValue > extremeTachyRate)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
}

bool ArrhythmiaAlg::checkExtremeBrady(Int hrValue, Int extremeBradyRate)
{
    if (hrValue == HR_INVALID || hrValue == 0)
    {
        return false;
    }
    else
    {
        if (hrValue < extremeBradyRate)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
}

bool ArrhythmiaAlg::checkTachy(Int hrValue, Int tachyRate)
{
    if (hrValue == HR_INVALID || hrValue == 0)
    {
        return false;
    }
    else
    {
        if (hrValue > tachyRate)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
}

bool ArrhythmiaAlg::checkBrady(Int hrValue, Int bradyRate)
{
    if (hrValue == HR_INVALID || hrValue == 0)
    {
        return false;
    }
    else
    {
        if (hrValue < bradyRate)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
}

bool ArrhythmiaAlg::checkAsystole(Int hrValue)
{
    if (hrValue == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool ArrhythmiaAlg::checkMissedBeat(Int hrValue)
{
    if (hrValue == HR_INVALID || hrValue == 0)
    {
        return false;
    }
    for (Int i = 0; i < 3; i++)
    {
        if (beatTypeBuffer[i] != NORMAL || rrBuffer[i] == RR_INVALID)
        {
            return false;
        }
    }
    if (rrBuffer[1] > 1.5 * rrBuffer[2] && rrBuffer[0] < 1.5 * SAMPLE_RATE * 60 / hrValue)   //rrMean
    {
        if (hrValue < 100 && rrBuffer[1]>1.75 * SAMPLE_RATE * 60 / hrValue)
        {
            return true;
        }
        else if (hrValue >= 100 && rrBuffer[1] >= SAMPLE_RATE)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}

bool ArrhythmiaAlg::checkPause(Float pauseThreshold)
{
    if (rrBuffer[0] > pauseThreshold * SAMPLE_RATE && rrBuffer[0] != RR_INVALID)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool ArrhythmiaAlg::checkRonT(Int hrValue)
{
    if (hrValue < 100 && hrValue != HR_INVALID && hrValue != 0)
    {
        //NVNNN //should be same as checkPvc() pattern
        if (beatTypeBuffer[0] == NORMAL && beatTypeBuffer[1] == NORMAL && beatTypeBuffer[2] == NORMAL && beatTypeBuffer[3] == PVC && beatTypeBuffer[4] == NORMAL)
        {
            Float rrMean = SAMPLE_RATE * 60.0f / hrValue;
            if (rrBuffer[3] < rrMean * 1 / 2 && rrBuffer[3] != RR_INVALID)  //1/3 -> 1/2
            {
                if (rrBuffer[2] > 1.25 * rrMean && rrBuffer[2] != RR_INVALID)
                {
                    return true;
                }
                else
                {
                    return false;
                }
            }
            else
            {
                return false;
            }
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}

bool ArrhythmiaAlg::checkMultiformPvc(Int multiformWindow)
{
    if (beatTypeBuffer[0] == PVC)
    {
        for (Int i = 1; i < multiformWindow; i++)
        {
            if (beatTypeBuffer[i] == PVC)
            {
                if (beatMatchBuffer[i] != beatMatchBuffer[0])
                {
                    return true;
                }
            }
        }
    }
    return false;
}

bool ArrhythmiaAlg::checkPvcPerMinute(Int pvcPerMinuteValue, Int pvcPerMinCount)
{
    if (pvcPerMinuteValue > pvcPerMinCount)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool ArrhythmiaAlg::checkPausePerMinute(Int pausePerMinuteValue, Int pausePerMinCount)
{
    if (pausePerMinuteValue > pausePerMinCount)
    {
        return true;
    }
    else
    {
        return false;
    }
}

Int ArrhythmiaAlg::checkPncPnp(Int hrValue)
{
    Int result = 0; //none

    if (hrValue != HR_INVALID && hrValue != 0 && rrBuffer[0] != RR_INVALID)
    {
        if (rrBuffer[0] > 1.4 * SAMPLE_RATE * 60 / hrValue && paceCounterCurrentBeat > paceCountPreviousBeat)
        {
            result = 1; //Pnc
        }
        else if (rrBuffer[0] > 1.75 * SAMPLE_RATE * 60 / hrValue && paceCounterCurrentBeat == paceCountPreviousBeat)
        {
            result = 2; //Pnp
        }
    }

    paceCountPreviousBeat = paceCounterCurrentBeat;
    paceCounterCurrentBeat = 0;

    return result;
}

Int ArrhythmiaAlg::checkIrregular(Int hrValue, Int aFibIrrEndTime, Int lastIrregular)
{
    Int result = 0; // none
    Int irrCounter = 0;

    if (hrValue == HR_INVALID || hrValue == 0 || rrBuffer[0] == RR_INVALID)
    {
        timeCounterIrregularEnd = 0;
        return result;
    }

    for (Int i = 0; i < 20; i++)
    {
        if (rrBuffer[i] != RR_INVALID && beatTypeBuffer[i] == NORMAL && beatTypeBuffer[i + 1] == NORMAL)
        {
            if (rrBuffer[i] > 1.125 * rrBuffer[i + 1] || rrBuffer[i] < 0.875 * rrBuffer[i + 1])
            {
                irrCounter++;
            }
        }
    }

    if (irrCounter >= 15) // 15 of last 20 beats are irregular
    {
        timeCounterIrregularEnd = 0;
        result = 1; // Irregular rhythm
    }
    else
    {
        if (lastIrregular)
        {
            timeCounterIrregularEnd += rrBuffer[0];

            if (timeCounterIrregularEnd > aFibIrrEndTime * 60 * SAMPLE_RATE && timeCounterIrregularEnd > 20 * SAMPLE_RATE) // at least 20 sec and more than aFibIrrEndTime
            {
                timeCounterIrregularEnd = 0;
                result = 2; // End of Irregular rhythm
            }
            else
            {
                result = 1; // Irregular rhythm
            }
        }
        else
        {
            result = 0; // none
        }
    }

    return result;
}

Int ArrhythmiaAlg::checkAFib(Int hrValue, Int aFibIrrEndTime, Int lastAFib)
{
    Int result = 0; // none
    Int irrCounter = 0;
    Int pWaveAbsentCounter = 0;

    if (hrValue == HR_INVALID || hrValue == 0 || rrBuffer[0] == RR_INVALID)
    {
        timeCounterAFibEnd = 0;
        return result;
    }

    for (Int i = 0; i < 20; i++)
    {
        if (rrBuffer[i] != RR_INVALID && beatTypeBuffer[i] == NORMAL && beatTypeBuffer[i + 1] == NORMAL)
        {
            if (rrBuffer[i] > 1.125 * rrBuffer[i + 1] || rrBuffer[i] < 0.875 * rrBuffer[i + 1])
            {
                irrCounter++;
            }
            if (pWaveFlagBuffer[i] == false)
            {
                pWaveAbsentCounter++;
            }
        }
    }

    if (irrCounter >= 15 && pWaveAbsentCounter >= 15) // 15 of last 20 beats are irregular and p-wave is absent
    {
        timeCounterAFibEnd = 0;
        result = 1; // AFib rhythm
    }
    else
    {
        if (lastAFib)
        {
            timeCounterAFibEnd += rrBuffer[0];

            if (timeCounterAFibEnd > aFibIrrEndTime * 60 * SAMPLE_RATE && timeCounterAFibEnd > 20 * SAMPLE_RATE) // at least 20 sec and more than aFibIrrEndTime
            {
                timeCounterAFibEnd = 0;
                result = 2; // End of AFib rhythm

            }
            else
            {
                result = 1; // AFib rhythm
            }
        }
        else
        {
            result = 0; // none
        }
    }

    return result;
}