#ifndef _GLOBAL_H_
#define _GLOBAL_H_

// Includes
#include <cstring>
#include <math.h>


// Type Definitions
typedef char				Char;
typedef unsigned char		Uchar;
typedef short int			Int;
typedef short unsigned int	Uint;
typedef int					Word;
typedef unsigned int		Uword;
typedef float				Float;
typedef double				Double;
typedef unsigned long int	Lword;
typedef long int			Lint;


// defines
#define SAMPLE_RATE			200		/* Sample rate in Hz. */
#define MS_PER_SAMPLE		((Double) 1000/ (Double) SAMPLE_RATE)
#define MS10				((Int) (10/ MS_PER_SAMPLE + 0.5))
#define MS25				((Int) (25/MS_PER_SAMPLE + 0.5))
//#define MS30				((Int) (30/MS_PER_SAMPLE + 0.5))
#define MS80				((Int) (80/MS_PER_SAMPLE + 0.5))
#define MS95				((Int) (95/MS_PER_SAMPLE + 0.5))
//#define MS100				((Int) (100/MS_PER_SAMPLE + 0.5))
#define MS125				((Int) (125/MS_PER_SAMPLE + 0.5))
#define MS150				((Int) (150/MS_PER_SAMPLE + 0.5))
//#define MS160				((Int) (160/MS_PER_SAMPLE + 0.5))
#define MS165				((Int) (165/MS_PER_SAMPLE + 0.5))
//#define MS175				((Int) (175/MS_PER_SAMPLE + 0.5))
#define MS190				((Int) (190/MS_PER_SAMPLE + 0.5))
//#define MS195				((Int) (195/MS_PER_SAMPLE + 0.5))
//#define MS200				((Int) (200/MS_PER_SAMPLE + 0.5))
#define MS220				((Int) (220/MS_PER_SAMPLE + 0.5))
#define MS250				((Int) (250/MS_PER_SAMPLE + 0.5))
#define MS300				((Int) (300/MS_PER_SAMPLE + 0.5))
#define MS360				((Int) (360/MS_PER_SAMPLE + 0.5))
//#define MS450				((Int) (450/MS_PER_SAMPLE + 0.5))
#define MS1000				SAMPLE_RATE
#define MS1500				((Int) (1500/MS_PER_SAMPLE))


#define HR_INVALID			(-1)
#define RR_INVALID			(-1)
#define ARR_INVALID			(-1)


#define NORMAL				1	/* normal beat */
#define	PVC					5	/* premature ventricular contraction */
#define	UNKNOWN				13	/* unclassifiable beat */


#define ST_INVALID              9999
#define BEAT_TEMPLATE_LENGTH    (Int)(0.8f * SAMPLE_RATE)


enum ECG_ARRHYTHMIA
{
    ECG_ARRHYTHMIA_ASYSTOLE = 0,
    ECG_ARRHYTHMIA_VFIB,
    ECG_ARRHYTHMIA_VTACH,
    ECG_ARRHYTHMIA_VENT_BRADY,
    ECG_ARRHYTHMIA_NON_SUS_VTACH,
    ECG_ARRHYTHMIA_VENT_RHYTHM,
    ECG_ARRHYTHMIA_RUN_PVCS,
    ECG_ARRHYTHMIA_RONT,
    ECG_ARRHYTHMIA_COUPLET,
    ECG_ARRHYTHMIA_MULTIFORM_PVC,
    ECG_ARRHYTHMIA_BIGEMINY,
    ECG_ARRHYTHMIA_TRIGEMINY,
    ECG_ARRHYTHMIA_PVC,
    ECG_ARRHYTHMIA_PVC_PER_MINUTE,
    ECG_ARRHYTHMIA_PAUSE,
    ECG_ARRHYTHMIA_MISSED_BEAT,
    ECG_ARRHYTHMIA_PAUSE_PER_MINUTE,
    ECG_ARRHYTHMIA_IRREGULAR,
    ECG_ARRHYTHMIA_AFIB,
    ECG_ARRHYTHMIA_IRREGULAR_END,
    ECG_ARRHYTHMIA_AFIB_END,
    ECG_ARRHYTHMIA_EXTREME_TACHY,
    ECG_ARRHYTHMIA_EXTREME_BRADY,
    ECG_ARRHYTHMIA_TACHY,
    ECG_ARRHYTHMIA_BRADY,
    ECG_ARRHYTHMIA_PACER_NOT_CAPTURE,
    ECG_ARRHYTHMIA_PACER_NOT_PACING,
    ECG_ARRHYTHMIA_SIZE
};


enum ECG_ARR_PER_MIN_VALUE
{
    ECG_ARR_PER_MIN_VALUE_PVC = 0,
    ECG_ARR_PER_MIN_VALUE_VPB,
    ECG_ARR_PER_MIN_VALUE_MISSED_BEAT,
    ECG_ARR_PER_MIN_VALUE_PAUSE,
    ECG_ARR_PER_MIN_VALUE_COUPLET,
    ECG_ARR_PER_MIN_VALUE_RONT,
    ECG_ARR_PER_MIN_VALUE_PNC,
    ECG_ARR_PER_MIN_VALUE_PNP,
    ECG_ARR_PER_MIN_VALUE_SIZE
};

#endif