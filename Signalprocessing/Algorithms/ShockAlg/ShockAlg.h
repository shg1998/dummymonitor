#ifndef SHOCK_ALG_H
#define SHOCK_ALG_H

#include <math.h>

//Macro for IAR compiler ---------------
//#define IAR
//------------------------------------------------------------


// typedef variable type (visual/IAR)-------------------------
#ifdef IAR
typedef signed short				int16_;    //16Bit signed
typedef signed long					int32_;    //32Bit signed
typedef float						float_;    //float
typedef bool						bool_;     //boolean

#include "stm32l1xx.h"

#else
typedef short int					int16_;    //16Bit signed
typedef int							int32_;    //32Bit signed
typedef float						float_;    //float
typedef bool						bool_;     //boolean

#define TRUE true
#define FALSE false

#endif
//------------------------------------------------------------

// define constant values used in whole program---------------

#define ECG_FS				200
#define ECG_LENGTH_SEC		4
#define ECG_LENGTH_SAMPLE	ECG_LENGTH_SEC*ECG_FS

#define INVALID_VALUE		(-9999)

#define SHOCK				0
#define NO_SHOCK			2

#define VF_RHYTHM			0
#define VT_RHYTHM			1
#define NSR_RHYTHM			2
#define UNK_RHYTHM			3

#define ALG_ADULT			1
#define ALG_CHILD			2

#define PACE_CODE			(-32759)

#define SATURATION_TH		10000 //5mv
#define SATURATION_PERCENT	0.01 //1% //80ms

#define POSSIBLE_MIN	   (-32767)
#define POSSIBLE_MAX		32767
#define LPOrder				24

//TCI
#define TCI_THRESH			0.2         // TCI binarization threshold
#define TCI_CRIT            0.4//400    // TCI critical value [ms]		//Aalizadeh changed value scale

#define TCI_MU_VF           105         // Maan TCI for VF [ms]
#define TCI_SIGMA_VF        6.5         // Standard deviation for VF [ms]
#define TCI_SIGMA2_VF       (TCI_SIGMA_VF * TCI_SIGMA_VF)

#define TCI_MU_VT           220         // Maan TCI for VT [ms]
#define TCI_SIGMA_VT        16.5        // Standard deviation for VT [ms]
#define TCI_SIGMA2_VT       (TCI_SIGMA_VT * TCI_SIGMA_VT)

#define TCI_ALFA            0.01        // Alfa
#define TCI_BETA            0.01        // Beta
                                        // The next are just umeric
                                        // constants pre-calculated to ease
                                        // real-time evaluations.
#define TCI_F_VT            (2 * log((1-TCI_BETA) / TCI_ALFA))
#define TCI_F_VF            (2 * log(TCI_BETA / (1-TCI_ALFA)))
#define TCI_F_VX            (2 * log(TCI_SIGMA_VT / TCI_SIGMA_VF))


//VFf
#define VFf_CRIT			0.625		 // Critical leakage

//TCSC
#define TCSC_Ls             3           // Segment width [s]
#define TCSC_NS             (ECG_LENGTH_SEC - TCSC_Ls + 1)
                                        // Number of segments in one window
//#define TCSC_NTS            TCSC_NS		//(ECG_LENGTH_SEC + TCSC_NS)   //Aalizadeh
//										    // Total number of segments
#define TCSC_THRESH         0.2         // TCSC binarization threshold
#define TCSC_CRIT           0.48        // TCSC N critical value
                                        // 48% is high specificity setting
                                        // for more sensibility it is possible to use 25% < CRIT < 35%

// PSR
#define PSR_TAU                 0.5         // Tau [s]
#define PSR_D0                  0.3         // Critical value	//Aalizadeh changed 0.20 to 0.3 based on training data
#define PSR_GRID_N              40          // Grid divisions
#define PSR_TAU_N               (0.5 * ECG_FS)


// AsystoleCheck
#define AMPLITUDE_LENGTH_SAMPLE		(ECG_FS/2)	//parentheses() is necessary		//250/2 = 125	//0.5 second
#define AMPLITUDE_SEGMENTS			(ECG_LENGTH_SAMPLE/AMPLITUDE_LENGTH_SAMPLE)		//8*250/125=16
#define AMPLITUDE_CRIT				250	//250/2000	= 0.125 mV

//------------------------------------------------------------

struct ShockAlgStrIn
{
    int16_ RawData;
    int16_ BufferCounter;
    int16_ PatientType;
};


struct ShockAlgStrOut
{
    int16_  FilteredData[ECG_LENGTH_SAMPLE];

    int16_	FinalLabel;

    int16_	TCILabel;
    int16_	TCIRhythm;
    float_	TCIMean;
    bool_   TCIBinary[ECG_LENGTH_SAMPLE];

    int16_	VFfLabel;
    float_	VFfLeakage;

    int16_	TCSCLabel;
    float_	TCSCMean;

    int16_	PSRLabel;
    float_	PSRdvalue;

    int16_	AmplitudeAverage;

    bool_	SaturationFlag;

    //Aalizadh: harchi ezafe mikoni dar tabe init ebteda behesh meghdar bede
};

class ShockAlg
{
public:
    void ShockAlgInit(struct ShockAlgStrIn*, struct ShockAlgStrOut*);
    void ShockAlgMain(struct ShockAlgStrIn*, struct ShockAlgStrOut*);

private:
    void PreprocessData(struct ShockAlgStrIn*, struct ShockAlgStrOut*);
    int16_ PaceRemove(int16_, int16_);
    bool_  Saturation(int16_, int16_);
    int16_ NotchFilter(int16_ x);
    int16_ HighPassFilter(int16_, int16_);
    int16_ LowPassFilter(int16_);

    void TCI(struct ShockAlgStrIn*, struct ShockAlgStrOut*);
    void VFf(struct ShockAlgStrIn*, struct ShockAlgStrOut*);
    void TCSC(struct ShockAlgStrIn*, struct ShockAlgStrOut*);
    void PSR(struct ShockAlgStrIn*, struct ShockAlgStrOut*);
    void Amplitude(struct ShockAlgStrIn*, struct ShockAlgStrOut*);

    void Swap(int16_*, int16_*);
    void BubbleSort(int16_ array[], int16_ n);
    int16_ myRound(float_ x);

    void Classification(struct ShockAlgStrOut*);

    int16_ LastValidData;
    int16_ SaturationCounter;
    int16_ xNotch[2], yNotch[2];
    int16_ TempData_1;
    int16_ FilteredDataHP_1;
    int16_ TempData_last[LPOrder];
};

#endif
