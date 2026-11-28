#ifndef _NOISEALG_H_
#define _NOISEALG_H_

#include "../Other/Global.h"

// --- Saturation parameters ---
#define SATURATION_LIMIT                ((Int)(5 * 200))           // ADC clip value(value = 5mV)
#define SATURATION_PERCENT_THRESHOLD    5                           // percent of samples in a block that must be greater than threshold to make sure it's saturated
#define SATURATION_MIN_COUNT            ((Int)(BLOCK_LENGTH * SATURATION_PERCENT_THRESHOLD / 100.0))
#define SATURATION_CLEAR_CONSEC_BLOCKS  2

// --- LFN calaculation windows, parameters and thresholds ---
#define BLOCK_LENGTH       ((Int)(2.0 *   SAMPLE_RATE + 0.5))     // 400 @ 200Hz -> 2s block
#define LFN_WINDOW_LENGTH  ((Int)(0.2 * SAMPLE_RATE + 0.5))       // 40 @ 200Hz -> 200ms

#define LFN_THRESHOLD           120 //200*0.6mV //from training data
#define LFN_CONSEC_START        3  // 2 for validation report
#define LFN_CONSEC_END          4  // 2 for validation report

#define WINDOWS_PER_BLOCK       (BLOCK_LENGTH / LFN_WINDOW_LENGTH)
#define MAX_FILTER_WINDOW       3   // Only Odd numbers
#define MAX_FILTER_RADIUS       ((MAX_FILTER_WINDOW-1)/2)
#define MOVMEAN_WINDOW          3

// --- HFN calaculation windows, parameters and thresholds ---
#define PRE_SAMPLES        ((Int)(0.304 * SAMPLE_RATE + 0.5))     // 61 @ 200Hz -> 304ms
#define MID_SAMPLES        ((Int)(0.096 * SAMPLE_RATE + 0.5))     // 19 @ 200Hz -> 96ms
#define NORM_PRE_SAMPLES   ((Int)(0.070 * SAMPLE_RATE + 0.5))     // 14 @ 200Hz -> 70ms
#define NORM_POST_SAMPLES  ((Int)(0.080 * SAMPLE_RATE + 0.5))     // 16 @ 200Hz -> 80ms

#define HFN_THRESHOLD	    3   // bigger number --> less sensitivity   //from training data
#define HFN_CONSEC_START    3   // 2 for validation report
#define HFN_CONSEC_END      4   // 2 for validation report

#define BUFFER_LENGTH		(10 * SAMPLE_RATE)      //TODO: decrease buffer size to optimum value
#define QUE_LENGTH          20  

// --- Mismatch ---
#define MISMATCH_BEAT_LENGTH     MS400
#define MISMATCH_BLOCK_NUM       3  // 3 means 3 blocks with 2sec length (3 * 2 = 6s)
#define MISMATCH_VALUE_LENGTH    36 // reserve up to 360 bpm: 6 beat in one seconds --> 6*6
#define MISMATCH_MAX_SHIFT       MS40
#define MISMATCH_START           MISMATCH_MAX_SHIFT
#define MISMATCH_END             (MISMATCH_BEAT_LENGTH - MISMATCH_MAX_SHIFT)

#define MISMATCH_THRESHOLD	     (Float)3.2    //from training data 
#define MISMATCH_LFN_THRESHOLD   40     //from training data

// --- filters parameter ---
#define LPOrder				    24
#define NOISE_FILTER_DELAY      (LPOrder/2)


struct NoiseAlgStrIn
{
	Int	ecgSample;              // sample rate shoule be 200 sample/sec and 1mV=200 means 5uV/LSB and pace code should be removed from signal
	Int detectDelay;
};

struct NoiseAlgStrOut
{
    bool    noisyFlag;
	Int     totalNoise;
    bool    saturationFlag;
    bool    lfnFlag;
    bool    hfnFlag;
    bool    mismatchFlag;
    Int     lowFreqNoise;
    Float   highFreqNoise;
    Float   mismatchBlockValue;
	bool    newBlockReady;    // pulses true once every 2s block   
};

class NoiseAlg
{
public:
	void    NoiseAlgInit(struct NoiseAlgStrIn* NoiseAlgIn, struct NoiseAlgStrOut* NoiseAlgOut);
	void    NoiseAlgMain(struct NoiseAlgStrIn* NoiseAlgIn, struct NoiseAlgStrOut* NoiseAlgOut);

private:
	bool    isInitiated;

    // ECG history
    Int     hfnBuffer[BUFFER_LENGTH];
    Int     hfnBufferIndex;


    // pending R-positions
    Int     beatDelayQue[QUE_LENGTH];
    Int     beatQueCounter;

    // 2s block accumulation ---
    Int     blockSampleCounter;
    Float   hfnBlockSum;
    Int     blockBeatCount;
    Float   hfnBlockValue;
    Int     lfnBlockValue;
    //Int     filteredLfnBlockValue;
    //Int     lastLfnBlockValue[MOVMEAN_WINDOW-1];
    
   

    // Saturation 
    Int     satSampleCounter;
    Int     satClearBlockCount;
    bool    saturationFlag;

    // LFN
    Int     windowSampleCounter;
    Int     windowAbsMin;
    Int     lfnWindowBuffer[WINDOWS_PER_BLOCK];
    Int     lfnWindowBufferCounter;

    Int     lfnCountAbove;
    Int     lfnCountBelow;
    bool    lfnFlag;

    // HFN
    Int     hfnCountAbove;
    Int     hfnCountBelow;
    bool    hfnFlag;

    // Mismatch
    Int mismatchBeatBuffer[3][MISMATCH_BEAT_LENGTH];
    Int mismatchBlockBeatCount;
    Int mismatchBlockCounter;
    Float mismatchValueBuffer[MISMATCH_VALUE_LENGTH];
    Float mismatchBlockValue;
    Int   mismatchLfnCountAbove;
    Int   mismatchLfnCountBelow;
    bool  mismatchLfnFlag;
    bool  mismatchFlag;
    

    // Notch filter 
    Int     xNotch[2];
    Int     yNotch[2];

    // Low-Pass filter
    Int     TempData_last[LPOrder];

    // High_Pass filter
    Int     FilteredDataHP_1;
    Int     TempData_1;


    // --- Functions ---
    Int     sampleAt(Int samplesAgo);
    Int     hfnFilterAt(Int samplesAgo);
    Int     computePeak2Peak(Int delay);
    Float   computeHfnBeat(Int delay);
    Float   computeMismatchBeat(Int* newMismatchBeat);
    Float   misMatchCalc(Int* x, Int* y);

    void    processSaturation();
    void    processLfn();
    void    processHfn();
    void    processMismatch();

    Int     NotchFilter(Int x);
    Int     LowPassFilter(Int TempData);
    Int     HighPassFilter(Int TempData);

    Int     myRound(Float x);
 
};

#endif