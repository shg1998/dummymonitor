#ifndef _STALG_H_
#define _STALG_H_

#include "../Other/Global.h"

#define ST_FILTER_DELAY			169	//sample
#define ST_ECG_BUFFER_LENGTH	(10 * SAMPLE_RATE)
#define ST_BEAT_LENGTH			BEAT_TEMPLATE_LENGTH
#define BEAT_TYPE_BUFFER_LENGTH	20
#define BEAT_AVERAGE_FACTOR		4
#define ST_VALUE_BUFFER_LENGTH	8		//set 1 for realtime stValue for database check
#define ISO_ST_ADJACENT_POINTS	5		//should be odd number (fard)
#define BEAT_QUE_LENGTH			20

//notch filter
#define ATTENUATION				100
#define LIMIT					10
#define SLOPE					0.6f
#define COS_THETA				0.0f		// 2*pi*(Fc/Fs)  /// Fc = 50 , Fs = 200 => COS_THETA = 0.0

//drift filter
#define IIR_SCALE_FACTOR		11
#define IIR_MASK				2047
#define IIR_ORDER				2
#define DECIMATION_FACTOR		8
#define DRIFT_DELAY				169
#define MAX_INT					32767
#define MIN_INT					-32767
#define FIR_ORDER				40


struct StAlgStrIn
{
    Int		ecgSample;              // sample rate shoule be 200 sample/sec and 1mV=200 means 5uV/LSB and pace code should be removed from signal
    Int     stShift;                // mSec before R-peak
    Int     isoShift;               // mSec after R-peak
    Int     qrsDelay;               // sample of R-wave detection delay from BDAC
    Int     beatType;               // from BDAC
};

struct StAlgStrOut
{
    bool	stUpdate;									// true when new value and template is ready to use
    Float   stValue;                                    // ST deviation value [mV]
    Int		beatTemplate[BEAT_TEMPLATE_LENGTH];         // 800 mSec signal for show in UI to set stOffset and isoOffset
};


class StAlg
{
public:
    void StAlgInit(struct StAlgStrIn* StAlgIn, struct StAlgStrOut* StAlgOut);
    void StAlgMain(struct StAlgStrIn* StAlgIn, struct StAlgStrOut* StAlgOut);

private:
    bool        isInitiated;

    Int stEcgBuffer[ST_ECG_BUFFER_LENGTH];
    Int stEcgBufferIndex;

    Int beatTypeBuffer[BEAT_TYPE_BUFFER_LENGTH];
    Int beatTypeBufferIndex;

    Int beatDelayQue[BEAT_QUE_LENGTH];
    Int beatTypeQue[BEAT_QUE_LENGTH];
    Int beatQueCounter;

    bool firstBeat;
    bool forceDelay;

    Int templateBeat[ST_BEAT_LENGTH];

    Float stValueBuffer[ST_VALUE_BUFFER_LENGTH];
    Int	stValueBufferIndex;

    Int rrCounter;
    Int rrAverage;

    // Drift Filter
    Uchar DecimationFactorCnt;
    Word InterpBuff[2];
    Uchar InterpCounter;
    Int NewSampCounter;
    Int DriftEcgBuffCnt;
    Word DriftECGBuff[DRIFT_DELAY];
    Word IIRFilterBuffer[2 * IIR_ORDER];
    Int FIRFilterBuffer[FIR_ORDER + 1];

    // Notch Filter
    Float ErrorNotch[2];
    Float NotchOut[3];
    Float ImpulsNotch;
    Float SignNotch;

    Int		NotchFilter(Int NewSample);
    Int		DriftFilter(Int NewSample);
    Int		calcRpeakShift();
    void	updateOutputs(struct StAlgStrOut* StAlgOut);
    Float   myRound_2pointFloat(Float x);
};
#endif
