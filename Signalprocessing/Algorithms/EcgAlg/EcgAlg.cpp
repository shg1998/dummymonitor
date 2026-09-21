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
    EcgAlgIn->stShift			= 110;
    EcgAlgIn->isoShift			= 80;
    EcgAlgIn->stAnalyze			= true;
    for (Int i = 0; i < 12; i++)
    {
        EcgAlgIn->ecgLeadOff[i]			= true;
        EcgAlgIn->ecgSample12Lead[i]	= 0;
    }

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
    for (Int i = 0; i < 12; i++)
    {
        EcgAlgOut->stUpdate[i] = false;

        EcgAlgOut->stValue[i] = ST_INVALID;

        for (Int j = 0; j < BEAT_TEMPLATE_LENGTH; j++)
        {
            EcgAlgOut->beatTemplate[i][j] = 0;
        }
    }

    //---Initialize Algorithms
    QRS.QrsAlgInit(&QrsAlgIn, &QrsAlgOut);
    HR.HrAlgInit(&HrAlgIn, &HrAlgOut);
    ANNOTATION.AnnotationAlgInit(&AnnotationAlgIn,&AnnotationAlgOut);
    ARRHYTHMIA.ArrhythmiaAlgInit(&ArrhythmiaAlgIn, &ArrhythmiaAlgOut);
    for (Int i = 0; i < 12; i++)
    {
        ST[i].StAlgInit(&StAlgIn[i], &StAlgOut[i]);
    }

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
    for (Int i = 0; i < 12; i++)
    {
        StAlgIn[i].ecgSample			= EcgAlgIn->ecgSample12Lead[i];
        StAlgIn[i].beatType				= AnnotationAlgOut.beatType;
        StAlgIn[i].qrsDelay				= AnnotationAlgOut.delay;
        StAlgIn[i].isoShift				= EcgAlgIn->isoShift;
        StAlgIn[i].stShift				= EcgAlgIn->stShift;

        if (EcgAlgIn->stAnalyze == true && EcgAlgIn->ecgLeadOff[i] == false && EcgAlgOut->hrValue!=0 && EcgAlgOut->hrValue!=HR_INVALID && EcgAlgOut->arrhythmiaList[ECG_ARRHYTHMIA_VFIB]==false)
        {
            ST[i].StAlgMain(&StAlgIn[i], &StAlgOut[i]);
        }
        else
        {
            ST[i].StAlgInit(&StAlgIn[i], &StAlgOut[i]);
        }

        EcgAlgOut->stUpdate[i] = StAlgOut[i].stUpdate;

        EcgAlgOut->stValue[i] = StAlgOut[i].stValue;

        for (Int j = 0; j < BEAT_TEMPLATE_LENGTH; j++)
        {
            EcgAlgOut->beatTemplate[i][j] = StAlgOut[i].beatTemplate[j];
        }
    }
}
