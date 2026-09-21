#include "StAlg.h"

void StAlg::StAlgInit(StAlgStrIn* StAlgIn, StAlgStrOut* StAlgOut)
{
    if (isInitiated) return;

    StAlgIn->ecgSample = 0;
    StAlgIn->stShift = 110;
    StAlgIn->isoShift = 80;
    StAlgIn->qrsDelay = 0;
    StAlgIn->beatType = 0;

    StAlgOut->stUpdate = false;

    StAlgOut->stValue = ST_INVALID;

    for (Int i = 0; i < BEAT_TEMPLATE_LENGTH; i++)
    {
        StAlgOut->beatTemplate[i] = 0;
    }

    for (Int i = 0; i < ST_ECG_BUFFER_LENGTH; i++)
    {
        stEcgBuffer[i] = 0;
    }
    stEcgBufferIndex = 0;

    for (Int i = 0; i < BEAT_TYPE_BUFFER_LENGTH; i++)
    {
        beatTypeBuffer[i] = 0;
    }
    beatTypeBufferIndex = 0;

    for (Int i = 0; i < BEAT_QUE_LENGTH; i++)
    {
        beatDelayQue[i] = 0;
        beatTypeQue[i] = 0;
    }
    beatQueCounter = 0;

    firstBeat = true;
    forceDelay = true;

    for (Int i = 0; i < ST_BEAT_LENGTH; i++)
    {
        templateBeat[i] = 0;
    }

    for (Int i = 0; i < ST_VALUE_BUFFER_LENGTH; i++)
    {
        stValueBuffer[i] = ST_INVALID;
    }
    stValueBufferIndex = 0;

    rrCounter = 0;
    rrAverage = SAMPLE_RATE;

    // Init drift filter buffers and properties
    for (Int i = 0; i < 2 * IIR_ORDER; i++)
    {
        IIRFilterBuffer[i] = 0;
    }
    for (Int i = 0; i <= FIR_ORDER; i++)
    {
        FIRFilterBuffer[i] = 0;
    }
    InterpBuff[0] = InterpBuff[1] = 0;
    NewSampCounter = 0;
    DriftEcgBuffCnt = 0;
    DecimationFactorCnt = 0;
    // end of drift filter initialization

    //Init notch filter buffers
    for (Int i = 0; i < 2; i++)
    {
        ErrorNotch[i] = 0;
    }
    for (Int i = 0; i < 3; i++)
    {
        NotchOut[i] = 0;
    }
    ImpulsNotch = 0;
    // end of notch filter initialization

    //
    isInitiated = true;
}

void StAlg::StAlgMain(StAlgStrIn* StAlgIn, StAlgStrOut* StAlgOut)
{
    isInitiated = false;

    StAlgOut->stUpdate = false;

    // Filtering new data sample
    Int sample = StAlgIn->ecgSample;
    sample = NotchFilter(sample);
    sample = DriftFilter(sample);

    // 10 seconds ecg buffer
    stEcgBuffer[stEcgBufferIndex++] = sample;

    // reset circular buffer
    if (stEcgBufferIndex >= ST_ECG_BUFFER_LENGTH)
    {
        stEcgBufferIndex = 0;
    }

    // I add forceDelay flag to ensure initial filter noises passed, just for begining of algorithm
    if (stEcgBufferIndex > 3 * SAMPLE_RATE)
    {
        forceDelay = false;
    }

    // counter for calculate RR
    rrCounter++;

    // increase every detected beat delay
    for (Int i = 0; i < BEAT_QUE_LENGTH; i++)
    {
        if (beatDelayQue[i] != 0)
        {
            beatDelayQue[i]++;
        }
    }

    // store detected beats for further analyze & calculate RR inteval
    if (StAlgIn->qrsDelay != 0 && !forceDelay)
    {
        // fill Que with new beat's data (non circular)
        beatDelayQue[beatQueCounter] = StAlgIn->qrsDelay;
        beatTypeQue[beatQueCounter] = StAlgIn->beatType;
        beatQueCounter++;

        // 20 beattype buffer for check arrhythmia (circular)
        beatTypeBuffer[beatTypeBufferIndex++] = StAlgIn->beatType;

        if (beatTypeBufferIndex >= BEAT_TYPE_BUFFER_LENGTH)
        {
            beatTypeBufferIndex = 0;
        }

        // calculate average of RR interval
        if (!firstBeat)
        {
            Int newRr = rrCounter - StAlgIn->qrsDelay;
            rrAverage = ((BEAT_AVERAGE_FACTOR - 1) * rrAverage + newRr) / BEAT_AVERAGE_FACTOR;	//0.75*avg + 0.25*new
        }

        rrCounter = StAlgIn->qrsDelay;
    }

    // check oldest beat after intended delay to ensure beat samples are completed to create a template
    if (beatDelayQue[0] >= 2 * SAMPLE_RATE)
    {
        if (beatTypeQue[0] == NORMAL)	//only when normal beat is detected we calculate values and templates
        {
            Int newBeat[ST_BEAT_LENGTH] = { 0 };

            Int RpeakShift = calcRpeakShift();	// find index of exact R peak location. R peak may be sligthly alter because of filtering

            for (Int i = 0; i < ST_BEAT_LENGTH; i++)
            {
                Int dummyIndex = stEcgBufferIndex - beatDelayQue[0] + ST_FILTER_DELAY - (ST_BEAT_LENGTH / 2) + RpeakShift + i;

                if (dummyIndex < 0)
                {
                    dummyIndex = dummyIndex + ST_ECG_BUFFER_LENGTH;
                }
                else if (dummyIndex >= ST_ECG_BUFFER_LENGTH)
                {
                    dummyIndex = dummyIndex - ST_ECG_BUFFER_LENGTH;
                }

                newBeat[i] = stEcgBuffer[dummyIndex];
            }

            // remove other beats from template
            if ((rrAverage < (ST_BEAT_LENGTH / 2) + (SAMPLE_RATE / 5)) && rrAverage >= (SAMPLE_RATE / 5)) // 1.half of template + 200 ms && 2.max acceptable HR = 300 bpm
            {
                Int leftMargin = ST_BEAT_LENGTH / 2 - 0.4f * rrAverage;

                for (Int i = 0; i < leftMargin; i++)
                {
                    newBeat[i] = newBeat[leftMargin];
                }

                Int rightMargin = ST_BEAT_LENGTH / 2 + 0.6f * rrAverage;

                for (Int i = rightMargin + 1; i < ST_BEAT_LENGTH; i++)
                {
                    newBeat[i] = newBeat[rightMargin];
                }
            }

            // calculate ISO & ST point values
            Int isoPoints[ISO_ST_ADJACENT_POINTS], stPoints[ISO_ST_ADJACENT_POINTS];

            for (Int i = 0; i < ISO_ST_ADJACENT_POINTS; i++)
            {
                // Middle point of beat (R peak location) - user shift (from UI) - middle of adjacent point (symmetric) + i (loop index)
                isoPoints[i] = newBeat[(ST_BEAT_LENGTH / 2) - (StAlgIn->isoShift * SAMPLE_RATE / 1000) - ((ISO_ST_ADJACENT_POINTS - 1) / 2) + i];
                stPoints[i] = newBeat[(ST_BEAT_LENGTH / 2) + (StAlgIn->stShift * SAMPLE_RATE / 1000) - ((ISO_ST_ADJACENT_POINTS - 1) / 2) + i];
            }

            // sort isoPoints
            for (Int j = ISO_ST_ADJACENT_POINTS - 1; j > 0; j--)
            {
                for (Int i = j - 1; i >= 0; i--)
                {
                    if (isoPoints[j] > isoPoints[i])
                    {
                        Int dummy = isoPoints[j];
                        isoPoints[j] = isoPoints[i];
                        isoPoints[i] = dummy;
                    }
                }
            }

            // sort stPoints
            for (Int j = ISO_ST_ADJACENT_POINTS - 1; j > 0; j--)
            {
                for (Int i = j - 1; i >= 0; i--)
                {
                    if (stPoints[j] > stPoints[i])
                    {
                        Int dummy = stPoints[j];
                        stPoints[j] = stPoints[i];
                        stPoints[i] = dummy;
                    }
                }
            }

            // calculate st value
            Float newStValue = ((Float)stPoints[2] - isoPoints[2]) / 200; //1mV===200

            // check for first beat
            if (firstBeat)
            {
                firstBeat = false;

                // Fill buffer with new st value
                for (Int i = 0; i < ST_VALUE_BUFFER_LENGTH; i++)
                {
                    stValueBuffer[i] = newStValue;
                }

                // Fill template with new beat
                for (Int i = 0; i < ST_BEAT_LENGTH; i++)
                {
                    templateBeat[i] = newBeat[i];
                }
            }
            else
            {
                // Fill new value in buffer
                stValueBuffer[stValueBufferIndex++] = newStValue;

                // reset circular buffer
                if (stValueBufferIndex >= ST_VALUE_BUFFER_LENGTH)
                {
                    stValueBufferIndex = 0;
                }

                // update template
                for (Int i = 0; i < ST_BEAT_LENGTH; i++)
                {
                    templateBeat[i] = (Int)(((BEAT_AVERAGE_FACTOR - 1) * templateBeat[i] + newBeat[i]) / BEAT_AVERAGE_FACTOR);
                }
            }

            updateOutputs(StAlgOut);
        }

        //check for arrhythmia
        Int dummyBeatTypeCounter = 0;

        for (Int i = 0; i < BEAT_TYPE_BUFFER_LENGTH; i++)
        {
            if (beatTypeBuffer[i] != NORMAL && beatTypeBuffer[i] != 0)
            {
                dummyBeatTypeCounter++;
            }
        }

        if (dummyBeatTypeCounter > (0.75f * BEAT_TYPE_BUFFER_LENGTH))
        {
            // Update output structure
            StAlgOut->stUpdate = true;
            StAlgOut->stValue = ST_INVALID;	//TODO add flag to output structure for "can't analyze st"

            for (Int i = 0; i < BEAT_TEMPLATE_LENGTH; i++)
            {
                StAlgOut->beatTemplate[i] = 0;
            }

            // Reset local buffers and variables
            firstBeat = true;
            rrAverage = SAMPLE_RATE;

            for (Int i = 0; i < ST_VALUE_BUFFER_LENGTH; i++)
            {
                stValueBuffer[i] = ST_INVALID;
            }

            for (Int i = 0; i < ST_BEAT_LENGTH; i++)
            {
                templateBeat[i] = 0;
            }
        }

        //update Que
        for (Int i = 0; i < BEAT_QUE_LENGTH - 1; i++)
        {
            beatDelayQue[i] = beatDelayQue[i + 1];
            beatTypeQue[i] = beatTypeQue[i + 1];
        }

        beatQueCounter--;
    }
}

void StAlg::updateOutputs(struct StAlgStrOut* StAlgOut)
{
    StAlgOut->stUpdate = true;

    //// Calculate stValue from stValueBuffer

    // duplicate stValueBuffer for sorting
    Float stValueBuffer2[ST_VALUE_BUFFER_LENGTH];

    for (Int i = 0; i < ST_VALUE_BUFFER_LENGTH; i++)
    {
        stValueBuffer2[i] = stValueBuffer[i];
    }

    // sort dummyStValueBuffer
    for (Int j = ST_VALUE_BUFFER_LENGTH - 1; j > 0; j--)
    {
        for (Int i = j - 1; i >= 0; i--)
        {
            if (stValueBuffer2[j] > stValueBuffer2[i])
            {
                Float dummy = stValueBuffer2[j];
                stValueBuffer2[j] = stValueBuffer2[i];
                stValueBuffer2[i] = dummy;
            }
        }
    }

    if (ST_VALUE_BUFFER_LENGTH == 1) // For databese test: realtime stValue
    {
        StAlgOut->stValue = myRound_2pointFloat(stValueBuffer2[0]);
    }
    else
    {
        Int cnt = 0;
        Float stSum = 0;

        for (Int i = (Int)(0.25f * ST_VALUE_BUFFER_LENGTH); i < (Int)(0.75f * ST_VALUE_BUFFER_LENGTH); i++)
        {
            if (stValueBuffer2[i] != ST_INVALID)
            {
                stSum += stValueBuffer2[i];
                cnt++;
            }
        }

        if (cnt != 0)
        {
            StAlgOut->stValue = myRound_2pointFloat(stSum / cnt);
        }
        else
        {
            StAlgOut->stValue = ST_INVALID;
        }
    }


    //// Normalize template beat to (-100 ~ +100) range for UI
    Int max = templateBeat[0];
    Int min = templateBeat[0];

    for (Int i = 0; i < ST_BEAT_LENGTH; i++)
    {
        if (templateBeat[i] > max)
        {
            max = templateBeat[i];
        }

        if (templateBeat[i] < min)
        {
            min = templateBeat[i];
        }
    }

    Float ratio;

    if (abs(max) > abs(min) && max>30)  //30: 0.15 mV to avoid magnify small noises
    {
        ratio = 100.0 / abs(max);
    }
    else if (abs(max) < abs(min) && min<-30)
    {
        ratio = 100.0 / abs(min);
    }
    else
    {
        ratio = 1.0;
    }

    for (Int i = 0; i < BEAT_TEMPLATE_LENGTH; i++)
    {
        StAlgOut->beatTemplate[i] = templateBeat[i] * ratio;
    }
}

Int StAlg::calcRpeakShift()
{
    Int RpeakShift = 0;
    Int max = MIN_INT;

    for (Int i = -2; i <= 2; i++)
    {
        Int index = stEcgBufferIndex - beatDelayQue[0] + ST_FILTER_DELAY + i;

        if (index < 0)
        {
            index = index + ST_ECG_BUFFER_LENGTH;
        }
        else if (index >= ST_ECG_BUFFER_LENGTH)
        {
            index = index - ST_ECG_BUFFER_LENGTH;
        }

        if (abs(stEcgBuffer[index]) > max)
        {
            max = abs(stEcgBuffer[index]);
            RpeakShift = i;
        }
    }
    return RpeakShift;
}

Int StAlg::NotchFilter(Int NewSample)
{
    ErrorNotch[1] = (Float)(NewSample - NotchOut[1]);
    SignNotch = ErrorNotch[1] - ErrorNotch[0];
    SignNotch = (Float)SignNotch / ATTENUATION;
    if (SignNotch > -1 && SignNotch < 1)
    {
        if (SignNotch > 0)
        {
            ImpulsNotch = 1;
        }
        else if (SignNotch < 0)
        {
            ImpulsNotch = -1;
        }
        else
        {
            ImpulsNotch = 0;
        }
    }
    else if (SignNotch >= (-1 * LIMIT) && SignNotch <= LIMIT)
    {
        ImpulsNotch = SLOPE * SignNotch;
    }
    else
    {
        if (SignNotch > 0)
        {
            ImpulsNotch = SLOPE * LIMIT;
        }
        else if (SignNotch < 0)
        {
            ImpulsNotch = -1 * SLOPE * LIMIT;
        }
        else
        {
            ImpulsNotch = 0;
        }
    }

    NotchOut[2] = ((Float)(2 * COS_THETA * NotchOut[1] - NotchOut[0] + ImpulsNotch));
    NotchOut[0] = NotchOut[1];
    NotchOut[1] = NotchOut[2];


    ErrorNotch[0] = ErrorNotch[1];
    return ((Int)ErrorNotch[1]);
}

/********************************************************************
for removing baseline , it is not suitable to use FIR or IIR filter direectly
because of needing of high order, that cause complicated calculation and low speed,
and nonlinear phase response respectively.then instead of using highpass frequency
filter to remove baseline, at first we derivate baseline and after that minus from
original signal. because baseline is low frequency signal then we don't need high ferguency
then at first we apply lowpass frq after taht we use downsampling then we use FIR filter on
low sampling rate frequency, after that we
use upsampling and minus derived signal from delayed original signal.
********************************************************************/
Int StAlg::DriftFilter(Int NewSample)
{
    const Int IIRFilterCofNum[2 * IIR_ORDER + 1] = { 41, 82, 41, -3197, 1313 };
    const Int FIRFilterCofNum[FIR_ORDER + 1] = { 220, 156, 208, 267, 333, 406, 485, 569, 656, 745, 836, 925, 1010, 1092, 1166, 1233, 1289, 1335, 1368, 1388, 1395, 1388, 1368, 1335, 1289, 1233, 1166, 1092, 1010, 925, 836, 745, 656, 569, 485, 406, 333, 267, 208, 156, 220 };


    Int IIR_Output = 0;
    Int FIR_Output = 0;
    Word Drift_Output = 0;
    Word Baseline = 0;
    Int a1; /* coeff for output delayed one sample*/
    Int a2; /* coeff for output delayed two samples*/
    Int b0; /* coeff for current sample input */
    Int b1; /* coeff for input delayed one sample */
    Int b2; /* coeff for input delayed two samples */
    Word x_n;
    Word x_n1; /* input delayed one sample */
    Word x_n2; /* input delayed two samples */
    Word y_n1; /* output delayed one sample */
    Word y_n2; /* output delated two samples */

    Word acc; /* 32-bit accumulator */
    Word lsw; /* least significant word */
    Word msw; /* most significant word */
    Word p;   /* product */

    Word Yt = 0;

    Uchar i = 0;

    /**************************************************/
    x_n = NewSample;
    x_n1 = IIRFilterBuffer[0];
    x_n2 = IIRFilterBuffer[1];
    y_n1 = IIRFilterBuffer[2];
    y_n2 = IIRFilterBuffer[3];

    b0 = IIRFilterCofNum[0];
    b1 = IIRFilterCofNum[1];
    b2 = IIRFilterCofNum[2];
    a1 = IIRFilterCofNum[3];
    a2 = IIRFilterCofNum[4];

    IIRFilterBuffer[1] = IIRFilterBuffer[0];
    IIRFilterBuffer[0] = NewSample;
    /********************************************************************
    acc = x(n-2)*b2
    x(n-2) = x(n-1)
    ********************************************************************/
    acc = (Word)b2 * x_n2;
    x_n2 = x_n1;

    /********************************************************************
    acc = acc +	x(n-1)*b1
    x(n-1) = x(n)
    ********************************************************************/
    acc += (Word)b1 * x_n1;
    x_n1 = x_n;

    /********************************************************************
    acc = acc +	x(n)*b0
    ********************************************************************/
    acc += (Word)b0 * x_n;

    /********************************************************************
    acc = acc -	y(n-2)*a2
    y(n-2) = y(n-1)
    ********************************************************************/
    lsw = ((Word)y_n2 & IIR_MASK);
    msw = ((Word)y_n2 >> IIR_SCALE_FACTOR);
    y_n2 = y_n1;
    IIRFilterBuffer[3] = y_n1;
    p = lsw * a2;
    p = (Word)((Int)((Word)p >> IIR_SCALE_FACTOR)) + (Word)msw * a2;
    acc -= p;

    /********************************************************************
    acc = acc -	y(n-1)*a1
    ********************************************************************/
    lsw = ((Word)y_n1 & IIR_MASK);
    msw = ((Word)y_n1 >> IIR_SCALE_FACTOR);
    p = lsw * a1;
    p = (Word)((Int)((Word)p >> IIR_SCALE_FACTOR)) + (Word)msw * a1;
    acc -= p;

    /********************************************************************
    y(n-1) = y(n)
    ********************************************************************/
    y_n1 = acc;
    IIRFilterBuffer[2] = (acc);

    Yt = ((Word)acc >> IIR_SCALE_FACTOR);

    if (Yt > MAX_INT)
    {
        Yt = MAX_INT;
    }
    else if (Yt < MIN_INT)
    {
        Yt = MIN_INT;
    }
    IIR_Output = (Int)Yt;
    if (DecimationFactorCnt == DECIMATION_FACTOR)
    {
        DecimationFactorCnt = 0;
    }

    if (DecimationFactorCnt == 0)
    {

        memmove((Int*)&FIRFilterBuffer[1], (Int*)FIRFilterBuffer, FIR_ORDER * sizeof(FIRFilterBuffer[0]));
        FIRFilterBuffer[0] = IIR_Output;

        for (i = 0; i <= FIR_ORDER; ++i)
        {
            Yt += ((Word)FIRFilterBuffer[i] * FIRFilterCofNum[i]);
        }
        Yt = Yt >> 15; /*/=32768;*/ // all of coeficient should increase by factor 2^15 before apply in filter

        if (Yt > 32767)
        {
            Yt = 32767;
        }
        else if (Yt < -32767)
        {
            Yt = -32767;
        }

        FIR_Output = (Int)Yt;

        InterpBuff[0] = InterpBuff[1];
        InterpBuff[1] = FIR_Output;
        InterpCounter = 0;
    }
    DecimationFactorCnt++;

    if ((NewSampCounter) >= (DRIFT_DELAY))
    {
        if (DriftEcgBuffCnt == DRIFT_DELAY)
        {
            DriftEcgBuffCnt = 0;
        }

        Baseline = ((Word)(float)(((InterpBuff[1] - InterpBuff[0]) / DECIMATION_FACTOR) * InterpCounter)) + InterpBuff[0];
        InterpCounter++;

        Drift_Output = DriftECGBuff[DriftEcgBuffCnt] - Baseline;
    }
    else
    {
        Drift_Output = 0;
    }

    DriftECGBuff[DriftEcgBuffCnt] = (Word)NewSample;

    if (NewSampCounter < (DRIFT_DELAY + 5))
    {
        NewSampCounter++;
    }

    DriftEcgBuffCnt++;

    if (Drift_Output > MAX_INT)
    {
        Drift_Output = MAX_INT;
    }
    else if (Drift_Output < MIN_INT)
    {
        Drift_Output = MIN_INT;
    }

    return (Int)Drift_Output;
}

Float StAlg::myRound_2pointFloat(Float x)
{
    Int y = 0;

    Float x2 = x * 100;

    if (x2 > 0)
    {
        y = x2 + 0.5f;
    }
    else if (x2 < 0)
    {
        y = x2 - 0.5f;
    }

    Float ret = (Float)y / 100;
    return(ret);
}
