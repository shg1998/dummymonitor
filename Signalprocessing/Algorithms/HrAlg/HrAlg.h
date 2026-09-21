#ifndef _HRALG_H_
#define _HRALG_H_

#include "../Other/Global.h"

#define RR_BUFFER_LENGTH    12


struct HrAlgStrIn
{
    Int		detectDelay;
    Int		asystoleDelay;	// 3~10 seconds to asystole alarm
};

struct HrAlgStrOut
{
    Int		hrValue;		// HR will be shown in UI (bpm), use dashes(--) if hrValue == -1 (HR_INVALID)
    bool    ecgLearning;    // True when algorithm is in learning ECG state, False in all other situations
};


class HrAlg
{
public:
    void HrAlgInit(struct HrAlgStrIn* HrAlgIn, struct HrAlgStrOut* HrAlgOut);
    void HrAlgMain(struct HrAlgStrIn* HrAlgIn, struct HrAlgStrOut* HrAlgOut);

private:
    bool	isInitiated = false;

    Int rrCounter, asystoleCounter, timeCounter, exitFromAsystoleCounter;
    bool firstQrs, firstRr, firstLearning, asystoleFlag;
    Int newRr;
    Int rrBuffer[RR_BUFFER_LENGTH];

    Int hrMeasure(bool hrAverage);
};

#endif
