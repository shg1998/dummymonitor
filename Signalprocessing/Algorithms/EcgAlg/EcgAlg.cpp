#include "EcgAlg.h"

void EcgAlg::EcgAlgInit(struct EcgAlgStrIn* EcgAlgIn, struct EcgAlgStrOut* EcgAlgOut)
{
    if (isInitiated) return;

    //---Init EcgAlgIn inputs
    //QrsAlg
    EcgAlgIn->ecgSample			= 0;
    EcgAlgIn->patientType		= 1;
    //HrAlg
    EcgAlgIn->asystoleDelay		= 6;
    //ArrhythmiaAlg
    EcgAlgIn->paceLabel			= false;
    EcgAlgIn->paceDetectSetting = false;
    for (Int i = 0; i < ECG_ARRHYTHMIA_SIZE; i++)
    {
        EcgAlgIn->arrhythmiaOnOff[i] = true;
    }

    EcgAlgIn->vTachPvcs			= 6;
    EcgAlgIn->vTachRate			= 130;
    EcgAlgIn->vBradyPvcs		= 5;
    EcgAlgIn->vBradyRate		= 40;

    EcgAlgIn->extremeTachyRate	= 160;
    EcgAlgIn->extremeBradyRate	= 35;
    EcgAlgIn->tachyRate			= 120;
    EcgAlgIn->bradyRate			= 50;

    EcgAlgIn->pvcPerMinCount	= 10;
    EcgAlgIn->pausePerMinCount	= 8;

    EcgAlgIn->pauseThreshold	= 2.0;

    EcgAlgIn->multiformWindow	= 15;

    EcgAlgIn->aFibIrrEndTime	= 0;

    //StAlg
    EcgAlgIn->stAnalyze			= true;
    EcgAlgIn->stAutoAdjust		= true;
    for (Int i = 0; i < 12; i++)
    {
        EcgAlgIn->ecgLeadOff[i]			= true;
        EcgAlgIn->ecgSample12Lead[i]	= 0;
    }
    EcgAlgIn->isoShift			= 80;
    EcgAlgIn->jShift			= 50;
    EcgAlgIn->stOffset			= ECG_ST_OFFSET_60;

    //NoiseAlg
    EcgAlgIn->noiseDetect       = false;

    //---Init EcgAlgOut outputs
    //QrsAlg
    EcgAlgOut->heartBeat		= false;
    EcgAlgOut->detectDelay		= 0;
    //HrAlg
    EcgAlgOut->hrValue			= HR_INVALID;
    EcgAlgOut->ecgLearning		= false;
    //AnnotationAlg
    EcgAlgOut->delay			= 0;
    EcgAlgOut->beatType			= UNKNOWN;
    EcgAlgOut->beatMatch		= 0;
    EcgAlgOut->pWaveFlag		= true;
    //ArrhythmiaAlg
    for (Int i = 0; i < ECG_ARRHYTHMIA_SIZE; i++)
    {
        EcgAlgOut->arrhythmiaList[i]		= false;
        EcgAlgOut->arrhythmiaListSorted[i]	= false;
    }
    for (Int i = 0; i < ECG_ARR_PER_MIN_VALUE_SIZE; i++)
    {
        EcgAlgOut->arrPerMinValue[i] = ARR_INVALID;
    }
    //StAlg
    for (Int i = 0; i < ST_ALG_NUM; i++)
    {
        EcgAlgOut->stDelay[i] = 0;
        EcgAlgOut->stValue[i] = ST_INVALID;
        EcgAlgOut->stSlope[i] = ST_INVALID;
        EcgAlgOut->filteredData[i] = ST_INVALID;

        for (Int j = 0; j < BEAT_TEMPLATE_LENGTH; j++)
        {
            EcgAlgOut->beatTemplate[i][j] = 0;
        }
    }
    EcgAlgOut->isoShift = 80;
    EcgAlgOut->jShift	= 50;
    EcgAlgOut->stShift  = 110;
    //NoiseAlg
    for (Int i = 0; i < NOISE_ALG_NUM; i++)
    {
        EcgAlgOut->noisyFlag[i] = false;
        EcgAlgOut->totalNoise[i] = NOISE_INVALID;
        EcgAlgOut->saturationFlag[i] = false;
        EcgAlgOut->lowFreqNoise[i] = NOISE_INVALID;
        EcgAlgOut->highFreqNoise[i] = NOISE_INVALID;
        EcgAlgOut->mismatchBlockValue[i] = NOISE_INVALID;
        EcgAlgOut->newBlockReady[i] = false;
    }


    //---Initialize Algorithms
    QRS.QrsAlgInit(&QrsAlgIn, &QrsAlgOut);
    HR.HrAlgInit(&HrAlgIn, &HrAlgOut);
    ANNOTATION.AnnotationAlgInit(&AnnotationAlgIn,&AnnotationAlgOut);
    ARRHYTHMIA.ArrhythmiaAlgInit(&ArrhythmiaAlgIn, &ArrhythmiaAlgOut);
    for (Int i = 0; i < ST_ALG_NUM; i++)
    {
        ST[i].StAlgInit(&StAlgIn[i], &StAlgOut[i]);
    }
    for (Int i = 0; i < NOISE_ALG_NUM; i++)
    {
        NOISE[i].NoiseAlgInit(&NoiseAlgIn[i], &NoiseAlgOut[i]);
    }

    //local variables
    isoShiftGlobal	= ST_INVALID;
    jShiftGlobal	= ST_INVALID;

    isInitiated = true;
}


void EcgAlg::EcgAlgMain(struct EcgAlgStrIn* EcgAlgIn, struct EcgAlgStrOut* EcgAlgOut)
{
    isInitiated = false;

    //Execute QrsAlg
    QrsAlgIn.ecgSample				= EcgAlgIn->ecgSample;
    QrsAlgIn.patientType			= EcgAlgIn->patientType;

    QRS.QrsAlgMain(&QrsAlgIn, &QrsAlgOut);

    EcgAlgOut->heartBeat			= QrsAlgOut.heartBeat;
    EcgAlgOut->detectDelay			= QrsAlgOut.detectDelay;


    //Execute HrAlg
    HrAlgIn.detectDelay				= QrsAlgOut.detectDelay;
    HrAlgIn.asystoleDelay			= EcgAlgIn->asystoleDelay;

    HR.HrAlgMain(&HrAlgIn, &HrAlgOut);

    EcgAlgOut->hrValue				= HrAlgOut.hrValue;
    EcgAlgOut->ecgLearning			= HrAlgOut.ecgLearning;


    //Execute AnnotationAlg
    AnnotationAlgIn.ecgSample		= EcgAlgIn->ecgSample;
    AnnotationAlgIn.detectDelay		= QrsAlgOut.detectDelay;

    ANNOTATION.AnnotationAlgMain(&AnnotationAlgIn, &AnnotationAlgOut);

    EcgAlgOut->delay				= AnnotationAlgOut.delay;
    EcgAlgOut->beatType				= AnnotationAlgOut.beatType;
    EcgAlgOut->beatMatch			= AnnotationAlgOut.beatMatch;
    EcgAlgOut->pWaveFlag			= AnnotationAlgOut.pWaveFlag;


    //ArrhythmiaAlg
    ArrhythmiaAlgIn.ecgSample			= EcgAlgIn->ecgSample;
    ArrhythmiaAlgIn.hrValue				= HrAlgOut.hrValue;
    ArrhythmiaAlgIn.paceLabel			= EcgAlgIn->paceLabel;
    ArrhythmiaAlgIn.paceDetectSetting	= EcgAlgIn->paceDetectSetting;

    ArrhythmiaAlgIn.delay				= AnnotationAlgOut.delay;
    ArrhythmiaAlgIn.beatType			= AnnotationAlgOut.beatType;
    ArrhythmiaAlgIn.beatMatch			= AnnotationAlgOut.beatMatch;
    ArrhythmiaAlgIn.pWaveFlag			= AnnotationAlgOut.pWaveFlag;


    for (Int i = 0; i < ECG_ARRHYTHMIA_SIZE; i++)
    {
        ArrhythmiaAlgIn.arrhythmiaOnOff[i] = EcgAlgIn->arrhythmiaOnOff[i];
    }

    ArrhythmiaAlgIn.vTachPvcs			= EcgAlgIn->vTachPvcs;
    ArrhythmiaAlgIn.vTachRate			= EcgAlgIn->vTachRate;
    ArrhythmiaAlgIn.vBradyPvcs			= EcgAlgIn->vBradyPvcs;
    ArrhythmiaAlgIn.vBradyRate			= EcgAlgIn->vBradyRate;

    ArrhythmiaAlgIn.extremeTachyRate	= EcgAlgIn->extremeTachyRate;
    ArrhythmiaAlgIn.extremeBradyRate	= EcgAlgIn->extremeBradyRate;
    ArrhythmiaAlgIn.tachyRate			= EcgAlgIn->tachyRate;
    ArrhythmiaAlgIn.bradyRate			= EcgAlgIn->bradyRate;

    ArrhythmiaAlgIn.pvcPerMinCount		= EcgAlgIn->pvcPerMinCount;
    ArrhythmiaAlgIn.pausePerMinCount	= EcgAlgIn->pausePerMinCount;

    ArrhythmiaAlgIn.pauseThreshold		= EcgAlgIn->pauseThreshold;

    ArrhythmiaAlgIn.multiformWindow		= EcgAlgIn->multiformWindow;

    ArrhythmiaAlgIn.aFibIrrEndTime		= EcgAlgIn->aFibIrrEndTime;

    ARRHYTHMIA.ArrhythmiaAlgMain(&ArrhythmiaAlgIn, &ArrhythmiaAlgOut);

    for (Int i = 0; i < ECG_ARRHYTHMIA_SIZE; i++)
    {
        // Not sorted arrhythmia
        EcgAlgOut->arrhythmiaList[i] = ArrhythmiaAlgOut.arrhythmiaList[i];

        // Sorted arrhythmia
        EcgAlgOut->arrhythmiaListSorted[i] = ArrhythmiaAlgOut.arrhythmiaListSorted[i];

    }
    for (Int i = 0; i < ECG_ARR_PER_MIN_VALUE_SIZE; i++)
    {
        EcgAlgOut->arrPerMinValue[i] = ArrhythmiaAlgOut.arrPerMinValue[i];
    }


    //StAlg
    for (Int i = 0; i < ST_ALG_NUM; i++)
    {
        StAlgIn[i].ecgSample			= EcgAlgIn->ecgSample12Lead[i];
        StAlgIn[i].beatType				= AnnotationAlgOut.beatType;
        StAlgIn[i].qrsDelay				= AnnotationAlgOut.delay;
        StAlgIn[i].isoShift				= EcgAlgOut->isoShift;
        StAlgIn[i].jShift				= EcgAlgOut->jShift;
        StAlgIn[i].stShift				= EcgAlgOut->stShift;


        if (EcgAlgIn->stAnalyze == true && EcgAlgIn->ecgLeadOff[i] == false && EcgAlgOut->hrValue!=0 && EcgAlgOut->hrValue!=HR_INVALID && EcgAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_VFIB]==false)
        {
            ST[i].StAlgMain(&StAlgIn[i], &StAlgOut[i]);
        }
        else
        {
            ST[i].StAlgInit(&StAlgIn[i], &StAlgOut[i]);
        }

        EcgAlgOut->stDelay[i] = StAlgOut[i].stDelay;
        EcgAlgOut->stValue[i] = StAlgOut[i].stValue;
        EcgAlgOut->stSlope[i] = StAlgOut[i].stSlope;
        EcgAlgOut->filteredData[i] = StAlgOut[i].filteredData;

        for (Int j = 0; j < BEAT_TEMPLATE_LENGTH; j++)
        {
            EcgAlgOut->beatTemplate[i][j] = StAlgOut[i].beatTemplate[j];
        }
    }

    for (Int i = 0; i < ST_ALG_NUM; i++)
    {
        if (EcgAlgOut->stDelay[i] != 0)
        {
            updateStAlgShifts();
            break;
        }
    }

    if (EcgAlgIn->stAutoAdjust)
    {
        if (isoShiftGlobal != ST_INVALID && jShiftGlobal != ST_INVALID)
        {
            EcgAlgOut->isoShift = isoShiftGlobal;
            EcgAlgOut->jShift   = jShiftGlobal;
            EcgAlgOut->stShift  = addOffset(jShiftGlobal, EcgAlgIn->stOffset, EcgAlgOut->hrValue);
        }
        else
        {
            EcgAlgOut->isoShift = 80;
            EcgAlgOut->jShift   = 50;
            EcgAlgOut->stShift  = addOffset(50, EcgAlgIn->stOffset, EcgAlgOut->hrValue);
        }
    }
    else
    {
        EcgAlgOut->isoShift = EcgAlgIn->isoShift;
        EcgAlgOut->jShift	= EcgAlgIn->jShift;
        EcgAlgOut->stShift	= addOffset(EcgAlgIn->jShift , EcgAlgIn->stOffset , EcgAlgOut->hrValue);
    }


    //NoiseAlg
    for (Int i = 0; i < NOISE_ALG_NUM; i++)
    {
        NoiseAlgIn[i].ecgSample = EcgAlgIn->ecgSample;
        NoiseAlgIn[i].detectDelay = EcgAlgOut->detectDelay;

        if (EcgAlgIn->noiseDetect)
        {
            NOISE[i].NoiseAlgMain(&NoiseAlgIn[i], &NoiseAlgOut[i]);
        }
        else
        {
            NOISE[i].NoiseAlgInit(&NoiseAlgIn[i], &NoiseAlgOut[i]);
        }

        EcgAlgOut->totalNoise[i]			= NoiseAlgOut[i].totalNoise;
        EcgAlgOut->mismatchBlockValue[i]	= NoiseAlgOut[i].mismatchBlockValue;
        EcgAlgOut->highFreqNoise[i]			= NoiseAlgOut[i].highFreqNoise;
        EcgAlgOut->lowFreqNoise[i]			= NoiseAlgOut[i].lowFreqNoise;
        EcgAlgOut->newBlockReady[i]			= NoiseAlgOut[i].newBlockReady;
        EcgAlgOut->noisyFlag[i]				= NoiseAlgOut[i].noisyFlag;
        EcgAlgOut->saturationFlag[i]		= NoiseAlgOut[i].saturationFlag;
    }

    if (EcgAlgOut->noisyFlag[0])
    {
        ignoreArrhyInNoisyEcg(EcgAlgOut);
    }
}

void EcgAlg::updateStAlgShifts()
{
    Int isoShiftAuto[ST_ALG_NUM], jShiftAuto[ST_ALG_NUM];
    Int newIsoShift = 0, newJShift = 0;
    Int validStCounter = 0;

    for (Int i = 0; i < ST_ALG_NUM; i++)
    {
        isoShiftAuto[i] = jShiftAuto[i] = 0;

        if (StAlgOut[i].isoShiftAuto != ST_INVALID && StAlgOut[i].jShiftAuto != ST_INVALID)
        {
            isoShiftAuto[i] = StAlgOut[i].isoShiftAuto;
            jShiftAuto[i]	= StAlgOut[i].jShiftAuto;

            validStCounter++;
        }
    }

    // no valid automatic calculation
    if (validStCounter == 0)	//TODO add flag to output structure for "can't analyze st"
    {
        isoShiftGlobal	= ST_INVALID;
        jShiftGlobal	= ST_INVALID;
    }
    else
    {
        newIsoShift = median(isoShiftAuto, validStCounter);
        newJShift	= median(jShiftAuto, validStCounter);

        if (isoShiftGlobal != ST_INVALID && jShiftGlobal != ST_INVALID)
        {
            isoShiftGlobal = ((Int)(0.75f * isoShiftGlobal + 0.25f * newIsoShift) / 5) * 5; //floor to nearest x5
            jShiftGlobal = ((Int)(0.75f * jShiftGlobal + 0.25f * newJShift) / 5) * 5;       //floor to nearest x5

            // Safety check
            if (isoShiftGlobal == 0)	isoShiftGlobal = 5;
            if (isoShiftGlobal > 400)	isoShiftGlobal = 400;

            if (jShiftGlobal == 0)		jShiftGlobal = 5;
            if (jShiftGlobal > 320)		jShiftGlobal = 320;	// 400 = 320 + 80 (max of ST offset)
        }
        else
        {
            isoShiftGlobal	= newIsoShift;
            jShiftGlobal	= newJShift;
        }
    }
}
Int EcgAlg::median(Int* array, Int length)
{
    for (Int j = ST_ALG_NUM - 1; j > 0; j--) //Descending
    {
        for (Int i = j - 1; i >= 0; i--)
        {
            if (array[j] > array[i])
            {
                Int dummy = array[j];
                array[j] = array[i];
                array[i] = dummy;
            }
        }
    }
    Int sum = 0;
    Int counter = 0;
    for (Int i = (Int)(0.25f * length) ; i <= (Int)(0.75f * length); i++)
    {
        sum += array[i];
        counter++;
    }

    if (counter != 0)
    {
        return (sum / counter);
    }
    else
    {
        return 0;
    }
}

Int EcgAlg::addOffset(Int start, Int offset , Int hrValue)
{
    Int result = 0;

    switch (offset)
    {
        case ECG_ST_OFFSET_40:
            result = start + 40;
            break;
        case ECG_ST_OFFSET_60:
            result = start + 60;
            break;
        case ECG_ST_OFFSET_80:
            result = start + 80;
            break;
        case ECG_ST_OFFSET_60_80:
            if (hrValue == 0 || hrValue == HR_INVALID)
            {
                result = start + 60;
            }
            else if (hrValue <= 120)
            {
                result = start + 80;
            }
            else
            {
                result = start + 60;
            }
            break;
        default:
            result = start + 60;
            break;
    }

    return result;
}


// In noisy ECG signals, arrhythmia detection algorithms may generate false alarms;
// Therefore, some less critical alarms are suppressed to reduce unnecessary alerts.
void EcgAlg::ignoreArrhyInNoisyEcg(struct EcgAlgStrOut* EcgAlgOut)
{
    //R on T
    EcgAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_RONT]						= false;
    EcgAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_RONT]				= false;

    //Run PVC
    EcgAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_RUN_PVCS]					= false;
    EcgAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_RUN_PVCS]			= false;

    //Couplet
    EcgAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_COUPLET]					= false;
    EcgAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_COUPLET]				= false;

    //Multiform PVC
    EcgAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_MULTIFORM_PVC]				= false;
    EcgAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_MULTIFORM_PVC]		= false;

    //PVC
    EcgAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PVC]						= false;
    EcgAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_PVC]					= false;

    //Bigeminy
    EcgAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_BIGEMINY]					= false;
    EcgAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_BIGEMINY]			= false;

    //Trigeminy
    EcgAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_TRIGEMINY]					= false;
    EcgAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_TRIGEMINY]			= false;

    //Non-Sustaion VTach
    EcgAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_NON_SUS_VTACH]				= false;
    EcgAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_NON_SUS_VTACH]		= false;

    //Ventricular Rhythm
    EcgAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_VENT_RHYTHM]				= false;
    EcgAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_VENT_RHYTHM]			= false;

    //Irregular Rhythm
    EcgAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_IRREGULAR]					= false;
    EcgAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_IRREGULAR]			= false;

    //Afib
    EcgAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_AFIB]						= false;
    EcgAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_AFIB]				= false;

    //PVC/min
    EcgAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_PVC_PER_MINUTE]			= false;
    EcgAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_PVC_PER_MINUTE]		= false;

    //Irregular Rhythm End
    EcgAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_IRREGULAR_END]				= false;
    EcgAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_IRREGULAR_END]		= false;

    //Afib End
    EcgAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_AFIB_END]					= false;
    EcgAlgOut->arrhythmiaListSorted[ECG_ARRHYTHMIA_AFIB_END]			= false;
}
