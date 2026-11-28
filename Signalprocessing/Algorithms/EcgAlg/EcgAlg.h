#ifndef _ECGALG_H_
#define _ECGALG_H_

#include "../Other/Global.h"
#include "../QrsAlg/QrsAlg.h"
#include "../HrAlg/HrAlg.h"
#include "../AnnotationAlg/AnnotationAlg.h"
#include "../ArrhythmiaAlg/ArrhythmiaAlg.h"
#include "../StAlg/StAlg.h"
#include "../NoiseAlg/NoiseAlg.h"

struct EcgAlgStrIn
{
    //QrsAlg
    Int		ecgSample;		// sample rate should be 200 sample/sec and 1mV=200 means 5uV/LSB and pace code should be removed from signal
    Int		patientType;	// 0 means Neonate, 1 means Adult

    //HrAlg
    Int		asystoleDelay;	// 3~10 seconds to asystole alarm

    //ArrhythmiaAlg
    bool	paceLabel;
    bool	paceDetectSetting;

    bool	arrhythmiaOnOff[ECG_ARRHYTHMIA_SIZE];

    Int     vTachPvcs, vTachRate, vBradyPvcs, vBradyRate, multiformWindow, pvcPerMinCount;		//pvcBasedArrhythmia settings
    Int     extremeTachyRate, extremeBradyRate, tachyRate, bradyRate;							//rateBasedArrhythmia settings
    Int     pausePerMinCount;																	//beatBasedArrhythmia settings
    Float   pauseThreshold;																		//beatBasedArrhythmia settings
    Int     aFibIrrEndTime;																		//aFibArrhythmia settings

    //StAlg
    bool	stAnalyze;
    bool	stAutoAdjust;
    bool	ecgLeadOff[12];
    Int		ecgSample12Lead[12];	// sample rate should be 200 sample/sec and 1mV=200 means 5uV/LSB and pace code should be removed from signal
    Int     isoShift;               // mSec before R-peak
    Int		jShift;					// mSec after R-peak
    Int     stOffset;				// mSec after J-point based on enum:ECG_ST_OFFSET

    bool    noiseDetect;
};

struct EcgAlgStrOut
{
    //QrsAlg
    bool	heartBeat;		// True if qrs detected, use this flag for heart beat sound and animation
    Int		detectDelay;	// For Standard Test

    //HrAlg
    Int		hrValue;		// HR will be shown in UI (bpm), use dashes(--) if hrValue == -1 (HR_INVALID)
    bool    ecgLearning;    // True when algorithm is in learning ECG state, False in all other situations

    //AnnotationAlg
    Int		delay;
    Int		beatType;		// beatType: A beat classification of NORMAL(1), PVC(5), or UNKNOWN(13)
    Int		beatMatch;
    bool    pWaveFlag;

    //ArrhythmiaAlg
    bool	arrhythmiaList[ECG_ARRHYTHMIA_SIZE];
    bool	arrhythmiaListSorted[ECG_ARRHYTHMIA_SIZE];
    Int		arrPerMinValue[ECG_ARR_PER_MIN_VALUE_SIZE];

    //StAlg
    Int		stDelay[ST_ALG_NUM];									// Time delay to calculate stValue from real R-peak
    Float   stValue[ST_ALG_NUM];                                    // ST deviation value [mV]
    Float   stSlope[ST_ALG_NUM];                                    // ST slope [mV/sec]
    Int		beatTemplate[ST_ALG_NUM][BEAT_TEMPLATE_LENGTH];         // 800 mSec signal for show in UI to set stOffset and isoOffset
    Int		filteredData[ST_ALG_NUM];
    Int		isoShift;
    Int		jShift;
    Int		stShift;

    //NoiseAlg
    bool	noisyFlag[NOISE_ALG_NUM];
    Int		totalNoise[NOISE_ALG_NUM];
    bool	saturationFlag[NOISE_ALG_NUM];
    Int		lowFreqNoise[NOISE_ALG_NUM];
    Float	highFreqNoise[NOISE_ALG_NUM];
    Float	mismatchBlockValue[NOISE_ALG_NUM];
    bool	newBlockReady[NOISE_ALG_NUM];
};


class EcgAlg
{
public:
    void EcgAlgInit(struct EcgAlgStrIn* EcgAlgIn, struct EcgAlgStrOut* EcgAlgOut);
    void EcgAlgMain(struct EcgAlgStrIn* EcgAlgIn, struct EcgAlgStrOut* EcgAlgOut);

private:
    bool	isInitiated = false;

    //Define class and structs
    QrsAlg					QRS;
    QrsAlgStrIn				QrsAlgIn;
    QrsAlgStrOut			QrsAlgOut;

    HrAlg					HR;
    HrAlgStrIn				HrAlgIn;
    HrAlgStrOut				HrAlgOut;

    AnnotationAlg			ANNOTATION;
    AnnotationAlgStrIn		AnnotationAlgIn;
    AnnotationAlgStrOut		AnnotationAlgOut;

    ArrhythmiaAlg			ARRHYTHMIA;
    ArrhythmiaAlgStrIn		ArrhythmiaAlgIn;
    ArrhythmiaAlgStrOut		ArrhythmiaAlgOut;

    StAlg					ST[ST_ALG_NUM];
    StAlgStrIn				StAlgIn[ST_ALG_NUM];
    StAlgStrOut				StAlgOut[ST_ALG_NUM];


    NoiseAlg				NOISE[NOISE_ALG_NUM];
    NoiseAlgStrIn			NoiseAlgIn[NOISE_ALG_NUM];
    NoiseAlgStrOut			NoiseAlgOut[NOISE_ALG_NUM];


    //local
    Int	 jShiftGlobal;
    Int	 isoShiftGlobal;

    void updateStAlgShifts();
    Int  median(Int* arr, Int length);
    Int  addOffset(Int start, Int offset , Int hrValue);

    void ignoreArrhyInNoisyEcg(struct EcgAlgStrOut* EcgAlgOut);
};

#endif
