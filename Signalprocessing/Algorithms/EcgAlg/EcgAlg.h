#ifndef _ECGALG_H_
#define _ECGALG_H_

#include "../Other/Global.h"
#include "../QrsAlg/QrsAlg.h"
#include "../HrAlg/HrAlg.h"
#include "../AnnotationAlg/AnnotationAlg.h"
#include "../ArrhythmiaAlg/ArrhythmiaAlg.h"
#include "../StAlg/StAlg.h"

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
	Int     stShift;                // mSec before R-peak
	Int     isoShift;               // mSec after R-peak
	bool	stAnalyze;
	bool	ecgLeadOff[12];
	Int		ecgSample12Lead[12];	// sample rate should be 200 sample/sec and 1mV=200 means 5uV/LSB and pace code should be removed from signal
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
	bool	stUpdate[12];									// true when new value and template is ready to use
	Float   stValue[12];                                    // ST deviation value [mV]
	Int		beatTemplate[12][BEAT_TEMPLATE_LENGTH];         // 800 mSec signal for show in UI to set stOffset and isoOffset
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

	StAlg					ST[12];
	StAlgStrIn				StAlgIn[12];
	StAlgStrOut				StAlgOut[12];

};

#endif