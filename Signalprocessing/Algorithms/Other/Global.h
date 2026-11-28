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
#define MS40				((Int) (40/MS_PER_SAMPLE + 0.5))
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
#define MS400				((Int) (400/MS_PER_SAMPLE + 0.5))
//#define MS450				((Int) (450/MS_PER_SAMPLE + 0.5))
#define MS1000				SAMPLE_RATE
#define MS1500				((Int) (1500/MS_PER_SAMPLE))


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


#define ISO_LENGTH1 BEAT_MS50
#define ISO_LENGTH2	BEAT_MS80
#define ISO_LIMIT	20
#define INF_CHK_N	BEAT_MS40


#define HR_INVALID			(-1)
#define RR_INVALID			(-1)
#define ARR_INVALID			(-1)
#define NOISE_INVALID		(-1)
#define ST_INVALID          9999


#define NORMAL				1	/* normal beat */
#define	PVC					5	/* premature ventricular contraction */
#define	UNKNOWN				13	/* unclassifiable beat */


#define BEAT_TEMPLATE_LENGTH    (Int)(0.8f * SAMPLE_RATE)

#define ST_ALG_NUM          12
#define NOISE_ALG_NUM       1       // chanage 1 to 4 for multiple-lead analysis

#define MAX_INT             32767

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

enum ECG_ST_OFFSET
{
    ECG_ST_OFFSET_40=0,
    ECG_ST_OFFSET_60,
    ECG_ST_OFFSET_80,
    ECG_ST_OFFSET_60_80,
    ECG_ST_OFFSET_SIZE
};

#endif