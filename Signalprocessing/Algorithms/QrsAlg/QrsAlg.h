#ifndef _QRSALG_H_
#define _QRSALG_H_

#include "../Other/Global.h"


#define LPBUFFER_LGTH		    ((Int) (2*MS25))
#define HPBUFFER_LGTH		    MS125
#define DERIV_LENGTH		    MS10
#define WINDOW_WIDTH		    MS80	// Moving window integration width.


#define LENGTH1                 10      //5
#define LENGTH2                 16      //8

#define PRE_BLANK_Adult		    MS190   // Adult     HR = 307
#define PRE_BLANK_Neonate	    MS165   // Neonate   HR = 363

#define	FILTER_DELAY            (Int)(((Double) DERIV_LENGTH / 2) + ((Double)LPBUFFER_LGTH / 2 - 1) + (((Double) HPBUFFER_LGTH - 1) / 2) + (WINDOW_WIDTH/2))

#define ISO_LIMIT			    20

#define DER_DELAY               90      // 95
#define TH_Adult                0.34    // 0.3125
#define TH_Neonate              0.44    // 0.47

#define MEMMOVELEN				7*sizeof(Int)

#define DATUM_BUFF_LENGTH       (2*SAMPLE_RATE)

struct QrsAlgStrIn
{
    Int		ecgSample;		// sample rate should be 200 sample/sec and 1mV=200 means 5uV/LSB and pace code should be removed from signal
    Int		patientType;	// 0 means Neonate, 1 means Adult
};

struct QrsAlgStrOut
{
    bool	heartBeat;		// True if qrs detected, use this flag for heart beat sound and animation
    Int		detectDelay;	// For Standard Test
};

class QrsAlg
{
public:
    void QrsAlgInit(struct QrsAlgStrIn* QrsAlgIn, struct QrsAlgStrOut* QrsAlgOut);
    void QrsAlgMain(struct QrsAlgStrIn* QrsAlgIn, struct QrsAlgStrOut* QrsAlgOut);

private:
    bool	isInitiated=false;

    //Lowpass filter static values
    Lint y1lpfilt, y2lpfilt;
    Int datalpfilt[LPBUFFER_LGTH], ptrlpfilt;

    //Highpass filter static values
    Lint yhpfilt;
    Int datahpfilt[HPBUFFER_LGTH], ptrhpfilt;

    //Derivative#1 static values
    Int derI1;
    Int derBuff1[DERIV_LENGTH];

    //Derivative#2 static values
    Int derI2;
    Int derBuff2[DERIV_LENGTH];


    //Moving Average static values
    Lint summvwint;
    Int datamvwint[WINDOW_WIDTH], ptrmvwint;


    Int MaxPeak, TimeSinceMaxPeak, LastDatumPeak;
    Uint FlgAdult_Neonate;

    Int preBlank_Delay;
    Int qpkcnt;
    Int ampBuf[8];
    Int qrsbuf[8];
    Int noise[8];
    Int rrbuf[8];
    Int rsetBuff[8];
    Int rsetBuffAmp[8];
    Int rsetCount;
    Int nmedian;
    Int qmedian;
    Int amedian;
    Int rrmedian;
    Int count;
    Int sbpeak;
    Int sbloc;
    Int sbcount;
    Int det_thresh;
    Int DDBuffer[DER_DELAY];
    Int DDPtr;
    Int Dly;
    Int cnt_peak, cnt_search_back;
    Int maxder;
    Int lastmax;
    Int initBlank;
    Int initMax;
    Int initMaxAmp;
    Int preBlankCnt;
    Int tempPeak;

    Int QrsBuffer[145];	/* Buffer holding derivative data. */
    Int BeatPtr;
    Int tempDelay;
    Int tempQrsPeakAmp;
    Int sbNewDelay;
    Int sbNewQrsPeakAmp;

    //Functions
    Int QRSFilter(Int datum, Int init);
    Int lpfilt(Int datum, Int init);
    Int hpfilt(Int datum, Int init);
    Int deriv1(Int x0, Int init);
    Int deriv2(Int x0, Int init);
    Int mvwint(Int datum, Int init);

    Int IsoCheck(Int* data, Int isoLength);
    Int Peak(Int datum, Int* time_delay,Int* qrsPeakAmp, Int init);
    Int median(Int* array, Int datnum);
    Int thresh(Int qmedian, Int nmedian);
    Int BLSCheck(Int* dBuf, Int dbPtr, Int* maxder);

    Int QrsWideCheck(Int* QBuf, Int QPtr);
    Int QRSDet(Int datum, Uint FlgAdult_Neonate, Int init);

    Int notchFilt(Int x, Int init);
    Int xNotch[2], yNotch[2];

    void calcSigAmp(Int x, Int init);
    Int datumBuff[DATUM_BUFF_LENGTH];
    Int sigAmp;
    Int sigAmpCounter;

    Int notchFilter_Amp(Int x);
    Int xNotch_Amp[2], yNotch_Amp[2];

    Int HighPassFilter_Amp(Int x);
    Int xHighPass_Amp, yHighPass_Amp;

    Int myRound(Float x);
};

#endif