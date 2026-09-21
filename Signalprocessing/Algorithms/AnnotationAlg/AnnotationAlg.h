#ifndef _ANNOTATIONALG_H_
#define _ANNOTATIONALG_H_

#include "../Other/Global.h"

#define BEAT_SAMPLE_RATE	100
#define BEAT_MS_PER_SAMPLE	( (Double) 1000/ (Double) BEAT_SAMPLE_RATE)

#define BEAT_MS10		((Int) (10/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS20		((Int) (20/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS40		((Int) (40/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS50		((Int) (50/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS60		((Int) (60/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS70		((Int) (70/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS80		((Int) (80/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS90		((Int) (90/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS100	((Int) (100/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS110	((Int) (110/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS130	((Int) (130/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS140	((Int) (140/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS150	((Int) (150/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS250	((Int) (250/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS280	((Int) (280/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS300	((Int) (300/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS350	((Int) (350/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS400	((Int) (400/BEAT_MS_PER_SAMPLE + 0.5))
#define BEAT_MS1000	BEAT_SAMPLE_RATE

#define BEATLGTH	BEAT_MS1000
#define MAXTYPES 8
#define FIDMARK BEAT_MS400

#define ISO_LENGTH1 BEAT_MS50
#define ISO_LENGTH2	BEAT_MS80
#define ISO_LIMIT	20

#define INF_CHK_N	BEAT_MS40


// Define RR interval types.

#define QQ	0	// Unknown-Unknown interval.
#define NN	1	// Normal-Normal interval.
#define NV	2	// Normal-PVC interval.
#define VN	3	// PVC-Normal interval.
#define VV	4	// PVC-PVC interval.

#define RBB_LENGTH	8
#define LEARNING	0
#define READY	1

#define BRADY_LIMIT	MS1500


#define MATCH_LENGTH	BEAT_MS300	// Number of points used for beat matching.
#define MATCH_LIMIT	1.2			// Match limit used testing whether two
                                            // beat types might be combined.
#define COMBINE_LIMIT	0.8		// Limit used for deciding whether two types
                                            // can be combined.

#define MATCH_START	(FIDMARK-(MATCH_LENGTH/2))	// Starting point for beat matching
#define MATCH_END	(FIDMARK+(MATCH_LENGTH/2))		// End point for beat matching.
#define MAXPREV	8	// Number of preceeding beats used as beat features.
#define MAX_SHIFT	BEAT_MS40


#define MATCH_START	(FIDMARK-(MATCH_LENGTH/2))
#define MATCH_END	(FIDMARK+(MATCH_LENGTH/2))

#define WIDE_VAR_LIMIT				0.50


#define NB_LENGTH	MS1500
#define NS_LENGTH	MS50


// Detection Rule Parameters.

#define MATCH_LIMIT2 1.3					// Threshold for template matching				//Aalizadeh change MATCH_LIMIT to MATCH_LIMIT2 because we have another MATCH_LIMIT in MATCH.CPP
                                                // without amplitude sensitivity.
#define MATCH_WITH_AMP_LIMIT	2.5	// Threshold for matching index that
                                                // is amplitude sensitive.
#define PVC_MATCH_WITH_AMP_LIMIT 0.9 // Amplitude sensitive limit for
                                                 //matching premature beats
#define BL_SHIFT_LIMIT	100			// Threshold for assuming a baseline shift.
#define NEW_TYPE_NOISE_THRESHOLD	18	// Above this noise level, do not create
                                                // new beat types.
#define NEW_TYPE_HF_NOISE_LIMIT 75	// Above this noise level, do not crate
                                                // new beat types.

#define MATCH_NOISE_THRESHOLD	0.7	// Match threshold below which noise
                                                // indications are ignored.

// TempClass classification rule parameters.

#define R2_DI_THRESHOLD 1.0		// Rule 2 dominant similarity index threshold
#define R3_WIDTH_THRESHOLD	BEAT_MS90		// Rule 3 width threshold.
#define R7_DI_THRESHOLD	1.2		// Rule 7 dominant similarity index threshold
#define R8_DI_THRESHOLD 1.5		// Rule 8 dominant similarity index threshold
#define R9_DI_THRESHOLD	2.0		// Rule 9 dominant similarity index threshold
#define R10_BC_LIM	3				// Rule 10 beat count limit.
#define R10_DI_THRESHOLD	2.5	// Rule 10 dominant similarity index threshold
#define R11_MIN_WIDTH BEAT_MS110			// Rule 11 minimum width threshold.
#define R11_WIDTH_BREAK	BEAT_MS140			// Rule 11 width break.
#define R11_WIDTH_DIFF1	BEAT_MS40			// Rule 11 width difference threshold 1
#define R11_WIDTH_DIFF2	BEAT_MS60			// Rule 11 width difference threshold 2
#define R11_HF_THRESHOLD	45		// Rule 11 high frequency noise threshold.
#define R11_MA_THRESHOLD	14		// Rule 11 motion artifact threshold.
#define R11_BC_LIM	1				// Rule 11 beat count limit.
#define R15_DI_THRESHOLD	3.5	// Rule 15 dominant similarity index threshold
#define R15_WIDTH_THRESHOLD BEAT_MS100	// Rule 15 width threshold.
#define R16_WIDTH_THRESHOLD BEAT_MS100	// Rule 16 width threshold.
#define R17_WIDTH_DELTA	BEAT_MS20			// Rule 17 difference threshold.
#define R18_DI_THRESHOLD	1.5	// Rule 18 dominant similarity index threshold.
#define R19_HF_THRESHOLD	75		// Rule 19 high frequency noise threshold.

// Dominant monitor constants.

#define DM_BUFFER_LENGTH	180
#define IRREG_RR_LIMIT	60

#define AVELENGTH	BEAT_MS50


#define ECG_BUFFER_LENGTH	1000	// Should be long enough for a beat
                                            // plus extra space to accommodate
                                            // the maximum detection delay.
#define BEAT_QUE_LENGTH	10			// Length of que for beats awaiting
                                            // classification.  Because of
                                            // detection delays, Multiple beats
                                            // can occur before there is enough data
                                            // to classify the first beat in the que.


struct AnnotationAlgStrIn
{
    Int		ecgSample;              // sample rate should be 200 sample/sec and 1mV=200 means 5uV/LSB and pace code should be removed from signal
    Int     detectDelay;            // From QrsAlg(QRSDet)
};

struct AnnotationAlgStrOut
{
    Int		delay;
    Int		beatType;		// beatType: A beat classification of NORMAL(1), PVC(5), or UNKNOWN(13)
    Int		beatMatch;
    bool    pWaveFlag;
};



class AnnotationAlg
{
public:
    void AnnotationAlgInit(struct AnnotationAlgStrIn* AnnotationAlgIn, struct AnnotationAlgStrOut* AnnotationAlgOut);
    void AnnotationAlgMain(struct AnnotationAlgStrIn* AnnotationAlgIn, struct AnnotationAlgStrOut* AnnotationAlgOut);

private:
    bool	isInitiated = false;
    
    Int RRBuffer[RBB_LENGTH];
    Int RRTypes[RBB_LENGTH];
    Int BeatCount;
    Int ClassifyState;
    Int BigeminyFlag;


    Int BeatTemplates[MAXTYPES][BEATLGTH];
    Int BeatCounts[MAXTYPES];
    Int BeatWidths[MAXTYPES];
    Int BeatClassifications[MAXTYPES];
    Int BeatBegins[MAXTYPES];
    Int BeatEnds[MAXTYPES];
    Int BeatsSinceLastMatch[MAXTYPES];
    Int BeatAmps[MAXTYPES];
    Int BeatCenters[MAXTYPES];
    Double MIs[MAXTYPES][8];

    Int TypeCount;


    Int NoiseBuffer[NB_LENGTH];
    Int NBPtr;
    Int NoiseEstimate;


    Int DomType;
    Int RecentRRs[8], RecentTypes[8];

    Int ClasifyMorphType, ClasifyRunCount;
    Int ClasifyLastIsoLevel, ClasifyLastRhythmClass, ClasifyLastBeatWasNew;

    Int NewDom;
    Int DomRhythm;
    Int DMBeatTypes[DM_BUFFER_LENGTH];
    Int DMBeatClasses[DM_BUFFER_LENGTH];
    Int DMBeatRhythms[DM_BUFFER_LENGTH];
    Int DMNormCounts[8];
    Int DMBeatCounts[8];
    Int DMIrregCount;

    Int DomMonBrIndex;


    Int PostClass[MAXTYPES][8];
    Int PCInitCount;
    Int PCRhythm[MAXTYPES][8];

    Int PostClasifyLastRC, PostClasifyLastWidth;
    Double PostClasifyLastMI2;


    Int ECGBuffer[ECG_BUFFER_LENGTH];	//Circular data buffer.
    Int ECGBufferIndex;
    Int BeatBuffer[BEATLGTH];
    Int BeatQue[BEAT_QUE_LENGTH];		// Buffer of detection delays.
    Int BeatQueCount;					// Buffer of detection delays.
    Int RRCount;
    Int InitBeatFlag;

    //Functions

    Int IsoCheck(Int* data, Int isoLength);
    void AnalyzeBeat(Int* beat, Int* onset, Int* offset, Int* isoLevel, Int* beatBegin, Int* beatEnd, Int* amp);
    bool pWaveDetection(Int* beat, Int* onset, Int* beatBegin, Int* amp);   //Aalizadeh

    void ResetRhythmChk(void);
    Int RhythmChk(Int rr);
    Int RRMatch(Int rr0, Int rr1);
    Int RRShort(Int rr0, Int rr1);
    Int IsBigeminy(void);
    Int RRShort2(Int* rrIntervals, Int* rrTypes);
    Int RRMatch2(Int rr0, Int rr1);

    void ResetMatch(void);
    Double CompareBeats(Int* beat1, Int* beat2, Int* shiftAdj);
    Double CompareBeats2(Int* beat1, Int* beat2, Int* shiftAdj);
    void UpdateBeat(Int* aveBeat, Int* newBeat, Int shift);
    Int GetTypesCount(void);
    Int GetBeatTypeCount(Int type);
    Int GetBeatWidth(Int type);
    Int GetBeatCenter(Int type);
    Int GetBeatClass(Int type);
    void SetBeatClass(Int type, Int beatClass);
    Int NewBeatType(Int* newBeat);
    void BestMorphMatch(Int* newBeat, Int* matchType, Double* matchIndex, Double* mi2, Int* shiftAdj);
    void UpdateBeatType(Int matchType, Int* newBeat, Double mi2, Int shiftAdj);
    Int GetDominantType(void);
    void ClearLastNewType(void);
    Int GetBeatBegin(Int type);
    Int GetBeatEnd(Int type);
    Int GetBeatAmp(Int type);
    Double DomCompare2(Int* newBeat, Int domType);
    Double DomCompare(Int newType, Int domType);
    void BeatCopy(Int srcBeat, Int destBeat);
    Int MinimumBeatVariation(Int type);
    Int WideBeatVariation(Int type);

    Int GetNoiseEstimate();
    Int NoiseCheck(Int datum, Int delay, Int RR, Int beatBegin, Int beatEnd);

    Int Classify(Int* newBeat, Int rr, Int noiseLevel, Int* beatMatch, Int* fidAdj, Int init, bool *pWaveFlag);
    Int HFNoiseCheck(Int* beat);
    Int TempClass(Int rhythmClass, Int morphType, Int beatWidth, Int domWidth, Int domType, Int hfNoise, Int noiseLevel, Int blShift, Double domIndex);
    Int DomMonitor(Int morphType, Int rhythmClass, Int beatWidth, Int rr, Int reset);
    Int GetNewDominantType(void);
    Int GetDomRhythm(void);
    void AdjustDomData(Int oldType, Int newType);
    void CombineDomData(Int oldType, Int newType);
    Int GetRunCount(void);

    void ResetPostClassify();
    void PostClassify(Int* recentTypes, Int domType, Int* recentRRs, Int width, Double mi2, Int rhythmClass);
    Int CheckPostClass(Int type);
    Int CheckPCRhythm(Int type);

    void ResetBDAC(void);
    Int BeatDetectAndClassify(Int ecgSample, Int* beatType, Int* beatMatch, Int detectDelay2, bool *pWaveFlag);
    void DownSampleBeat(Int* beatOut, Int* beatIn);


    //Fix 50Hz noise
    Int notchFiltBdac(Int x, Int init);
    Int xNotchBdac[2],yNotchBdac[2];

};

#endif
