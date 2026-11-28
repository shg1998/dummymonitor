#include "NoiseAlg.h"

void NoiseAlg::NoiseAlgInit(struct NoiseAlgStrIn* NoiseAlgIn, struct NoiseAlgStrOut* NoiseAlgOut)
{
    if (isInitiated) return;
    ///-----
    
    //Init NoiseAlg inputs
    NoiseAlgIn->ecgSample = 0;
    NoiseAlgIn->detectDelay = 0;


    //Init NoiseAlg outputs
    NoiseAlgOut->noisyFlag = false;
    NoiseAlgOut->totalNoise = NOISE_INVALID;
    NoiseAlgOut->saturationFlag = false;
    NoiseAlgOut->lfnFlag = false;
    NoiseAlgOut->hfnFlag = false;
    NoiseAlgOut->mismatchFlag = false;
    NoiseAlgOut->lowFreqNoise = NOISE_INVALID;
    NoiseAlgOut->highFreqNoise = NOISE_INVALID;
    NoiseAlgOut->mismatchBlockValue = NOISE_INVALID;
    NoiseAlgOut->newBlockReady = false;


    //Init private variables
    for (Int i = 0; i < BUFFER_LENGTH; i++)
    {
        hfnBuffer[i] = 0;
    }
    hfnBufferIndex = 0;

    for (Int i = 0; i < QUE_LENGTH; i++)
    {
        beatDelayQue[i] = 0;
    }
    beatQueCounter = 0;

    blockSampleCounter = 0;
    hfnBlockSum = 0;
    blockBeatCount = 0;
    hfnBlockValue = 0;
    lfnBlockValue = 0;
    /*
    filteredLfnBlockValue = 0;
    for (Int i = 0; i < MOVMEAN_WINDOW - 1; i++)
    {
        lastLfnBlockValue[i] = 0;
    }*/

    satSampleCounter = 0;
    satClearBlockCount = 0;
    saturationFlag = false;

    windowSampleCounter = 0;
    windowAbsMin = MAX_INT;     // don't change to 0 or other numbers
    for (Int i = 0; i < WINDOWS_PER_BLOCK; i++)
    {
        lfnWindowBuffer[i] = 0;
    }
    lfnWindowBufferCounter = 0;
    
    lfnCountAbove = 0;
    lfnCountBelow = 0;
    lfnFlag = false;

    hfnCountAbove = 0;
    hfnCountBelow = 0;
    hfnFlag = false;

    for (Int i = 0; i < MISMATCH_BEAT_LENGTH; i++)
    {
        mismatchBeatBuffer[2][i] = 0;
        mismatchBeatBuffer[1][i] = 0;
        mismatchBeatBuffer[0][i] = 0;
    }
    for (Int i = 0; i < MISMATCH_VALUE_LENGTH; i++)
    {
        mismatchValueBuffer[i] = 0;
    }
    mismatchBlockBeatCount = 0;
    mismatchBlockCounter = 0;
    mismatchBlockValue = 0;
    mismatchLfnCountAbove = 0;
    mismatchLfnCountBelow = 0;
    mismatchLfnFlag = false;
    mismatchFlag = false;

    //Init filters buffers
    xNotch[0] = xNotch[1] = yNotch[0] = yNotch[1] = 0;

    for (Int i = 0; i < LPOrder; i++)
    {
        TempData_last[i] = 0;
    }

    FilteredDataHP_1 = 0;
    TempData_1 = 0;  

    ///-----
    isInitiated = true;
}

void NoiseAlg::NoiseAlgMain(struct NoiseAlgStrIn* NoiseAlgIn, struct NoiseAlgStrOut* NoiseAlgOut)
{
    isInitiated = false;

    NoiseAlgOut->newBlockReady = false;

    // filter signal
    Int filteredData = NoiseAlgIn->ecgSample;
    filteredData = NotchFilter(filteredData);
    filteredData = LowPassFilter(filteredData);
    

    Int absSample = abs(filteredData);              //absolute data for low frequency noise detection
    
    filteredData = HighPassFilter(filteredData);

    hfnBuffer[hfnBufferIndex] = filteredData;       //store filtered sample for high frequency noise detection


    // 1. saturation detection 
    // check signal is saturated or not on raw signal
    if (abs(NoiseAlgIn->ecgSample) >= SATURATION_LIMIT)
    {
        satSampleCounter++;
    }

    // 2. Low Frequency noise
    // find minimum value in 200 mSec window for LFN
    if (absSample < windowAbsMin)
    {
        windowAbsMin = absSample;
    }

    windowSampleCounter++;
    if (windowSampleCounter >= LFN_WINDOW_LENGTH)
    {
        windowSampleCounter = 0;

        lfnWindowBuffer[lfnWindowBufferCounter] = windowAbsMin;

        lfnWindowBufferCounter++;
        if (lfnWindowBufferCounter >= WINDOWS_PER_BLOCK)
        {
            lfnWindowBufferCounter = 0;
        }

        windowAbsMin = MAX_INT;
    }
    
    // 3. High Frequency noise & 4. Mismatch
    // age the pending-beat queue, then enqueue a new detection
    for (Int i = 0; i < beatQueCounter; i++)
    {
        beatDelayQue[i]++;
    }
    if (NoiseAlgIn->detectDelay != 0 && beatQueCounter < QUE_LENGTH)
    {
        beatDelayQue[beatQueCounter] = NoiseAlgIn->detectDelay;
        beatQueCounter++;
    }

    // --- process any pending beat once their post-R window is fully buffered ---
    if (beatQueCounter > 0 && beatDelayQue[0] >= PRE_SAMPLES + NOISE_FILTER_DELAY)
    {
        // HFN
        Float hfnBeat = computeHfnBeat(beatDelayQue[0] - NOISE_FILTER_DELAY);

        hfnBlockSum += hfnBeat;
        blockBeatCount++;
        
        // Mismatch
        Int newMismatchBeat[MISMATCH_BEAT_LENGTH];
        Int delay = (beatDelayQue[0] - NOISE_FILTER_DELAY) + (MISMATCH_BEAT_LENGTH / 2);

        for (Int i = 0; i < MISMATCH_BEAT_LENGTH; i++)
        {
            newMismatchBeat[i] = sampleAt(delay-i);
        }

        Float mismatchBeat = computeMismatchBeat(newMismatchBeat);
        if (mismatchBlockBeatCount < MISMATCH_VALUE_LENGTH)
        {
            mismatchValueBuffer[mismatchBlockBeatCount] = mismatchBeat;
            mismatchBlockBeatCount++;
        }

        // pop the head of the queue
        for (Int i = 0; i < beatQueCounter - 1; i++)
        {
            beatDelayQue[i] = beatDelayQue[i + 1];
        }
        beatQueCounter--;
    }

    // reset HFN circular buffer
    hfnBufferIndex++;
    if (hfnBufferIndex >= BUFFER_LENGTH)
    {
        hfnBufferIndex = 0;
    }



    // Every 2 sec block(final decision)
    blockSampleCounter++;
    if (blockSampleCounter >= BLOCK_LENGTH)
    {
        blockSampleCounter = 0;

        processSaturation();
        processLfn();
        processHfn();
        processMismatch();

        NoiseAlgOut->saturationFlag = saturationFlag;
        NoiseAlgOut->lfnFlag        = lfnFlag;
        NoiseAlgOut->hfnFlag        = hfnFlag;
        NoiseAlgOut->mismatchFlag   = mismatchFlag;
        NoiseAlgOut->mismatchBlockValue = mismatchBlockValue;


        NoiseAlgOut->lowFreqNoise   = lfnBlockValue;
        NoiseAlgOut->highFreqNoise  = hfnBlockValue;

        if (saturationFlag || lfnFlag || hfnFlag || mismatchFlag)
        {
            NoiseAlgOut->noisyFlag = true;
        }
        else
        {
            NoiseAlgOut->noisyFlag = false;
        }

        NoiseAlgOut->newBlockReady = true;
    }
}

// Raw ecg value 'samplesAgo' samples before the most recently stored sample.
// samplesAgo = 0 -> the sample just written.
Int NoiseAlg::sampleAt(Int samplesAgo)
{
    Int idx = hfnBufferIndex - samplesAgo;
    idx %= BUFFER_LENGTH;
    if (idx < 0)
    {
        idx += BUFFER_LENGTH;

    }
   
    return hfnBuffer[idx];
}

// y[n] = x[n] - 2*x[n-5ms] + x[n-10ms]   (b = [1 -2 1], a = 1)
Int NoiseAlg::hfnFilterAt(Int samplesAgo) 
{
    return sampleAt(samplesAgo) - 2 * sampleAt(samplesAgo + 1) + sampleAt(samplesAgo + 2);
}


Int NoiseAlg::computePeak2Peak(Int delay)
{
    // Peak-to-peak amplitude over R-70ms .. R+80ms
    Int windowStartAgo = delay + NORM_PRE_SAMPLES;    // R-70ms  (further in the past -> larger samplesAgo)
    Int windowEndAgo = delay - NORM_POST_SAMPLES;   // R+80ms  (closer to now     -> smaller samplesAgo)

    Int maxV = sampleAt(windowEndAgo);
    Int minV = maxV;
    for (Int k = windowEndAgo; k <= windowStartAgo; k++)
    {
        Int v = sampleAt(k);
        if (v > maxV)
        {
            maxV = v;
        }
        if (v < minV)
        {
            minV = v;
        }
    }

    return (maxV - minV);
}

Float NoiseAlg::computeHfnBeat(Int delay)
{
    Int amp = computePeak2Peak(delay);

    if (amp == 0)
    {
        return 0;
    }

    Float hfnBeat = 0;

    // Past segment:   R-304ms .. R-96ms   -> samplesAgo = delay+MID_SAMPLES .. delay+PRE_SAMPLES
    for (Int k = delay + MID_SAMPLES; k <= delay + PRE_SAMPLES; k++)
    {
        Int d = hfnFilterAt(k);
        hfnBeat += abs(d);
    }

    // Future segment: R+96ms  .. R+304ms  -> samplesAgo = delay-PRE_SAMPLES .. delay-MID_SAMPLES
    for (Int k = delay - PRE_SAMPLES; k <= delay - MID_SAMPLES; k++)
    {
        Int d = hfnFilterAt(k);
        hfnBeat += abs(d);
    } 

    hfnBeat /= amp;

    return hfnBeat;
}

Float NoiseAlg::computeMismatchBeat(Int* newMismatchBeat)
{
    Float m1 = 0;
    Float m2 = 0;
    Float m3 = 0;

    m1 = misMatchCalc(newMismatchBeat, mismatchBeatBuffer[0]);
    m2 = misMatchCalc(newMismatchBeat, mismatchBeatBuffer[1]);
    m3 = misMatchCalc(newMismatchBeat, mismatchBeatBuffer[2]);

    for (Int i = 0; i < MISMATCH_BEAT_LENGTH; i++)
    {
        mismatchBeatBuffer[2][i] = mismatchBeatBuffer[1][i];
        mismatchBeatBuffer[1][i] = mismatchBeatBuffer[0][i];
        mismatchBeatBuffer[0][i] = newMismatchBeat[i];
    }

    Float minMismatch = m1;
    if (m2 < minMismatch)
    {
        minMismatch = m2;
    }

    if (m3 < minMismatch)
    {
        minMismatch = m3;
    }
    return minMismatch;
}

Float NoiseAlg::misMatchCalc(Int* x, Int* y)
{
    // Calculate the magnitude of each beat.
    Int max = x[0];
    Int min = x[0];
    for (Int i = 1; i < MISMATCH_BEAT_LENGTH; i++)
    {
        if (x[i] > max)
        {
            max = x[i];
        }
        else if (x[i] < min)
        {
            min = x[i];
        }
    }
    Int magSumX = max - min;

    max = min = y[0];
    for (Int i = 1; i < MISMATCH_BEAT_LENGTH; i++)
    {
        if (y[i] > max)
        {
            max = y[i];
        }
        else if (y[i] < min)
        {
            min = y[i];
        }
    }
    Int magSumY = max - min;

    if (magSumX == 0 || magSumY == 0)
    {
        return 0;
    }

    Float scaleFactor = (Float)magSumX/magSumY;

    Float tempD = 0;
    Lint minDiff = 0;

    // Calculate the sum of the point-by-point
    // absolute differences for 17 possible shifts.

    for (Int shift = -MISMATCH_MAX_SHIFT; shift <= MISMATCH_MAX_SHIFT; shift++)
    {
        Lint meanDiff = 0;
        for (Int i = MISMATCH_START; i < MISMATCH_END; i++)
        {
            tempD = y[i + shift];
            tempD *= scaleFactor;
            meanDiff += Lint(x[i] - tempD);
        }
        meanDiff /= (MISMATCH_END-MISMATCH_START);

        Lint beatDiff = 0;
        for (Int i = MISMATCH_START ;i < MISMATCH_END; i++)
        {
            tempD = y[i + shift];
            tempD *= scaleFactor;
            beatDiff += (Lint)fabs(x[i] - meanDiff - tempD);
        }

        if (shift == -MISMATCH_MAX_SHIFT)
        {
            minDiff = beatDiff;
        }
        else if (beatDiff < minDiff)
        {
            minDiff = beatDiff;
        }
    }

    Float metric = (Float)minDiff/magSumX;

    return (metric);
}

void NoiseAlg::processSaturation()
{
    // fast onset but for offset needs SATURATION_CLEAR_CONSEC_BLOCKS clean blocks in a row
    if (satSampleCounter >= SATURATION_MIN_COUNT)
    {
        saturationFlag = true;
        satClearBlockCount = 0;
    }
    else
    {
        if (saturationFlag)
        {
            satClearBlockCount++;
        }
        if (satClearBlockCount >= SATURATION_CLEAR_CONSEC_BLOCKS)
        {
            saturationFlag = false;
            satClearBlockCount = 0;
        }
    }
    satSampleCounter = 0;
}

void NoiseAlg::processLfn()
{
    Int max;
    Int lfnWindowBuffer2[WINDOWS_PER_BLOCK];    // 3-point max filter

    for (Int w = 0; w < WINDOWS_PER_BLOCK; w++)
    {
        max = 0;
        for (Int i = w - MAX_FILTER_RADIUS; i <= w + MAX_FILTER_RADIUS; i++)
        {
            if (i >= 0 && i < WINDOWS_PER_BLOCK)
            {
                if (max < lfnWindowBuffer[i])
                {
                    max = lfnWindowBuffer[i];
                }
            }  
        }

        lfnWindowBuffer2[w] = max;
    }

    Int   minBlock = lfnWindowBuffer2[0];
    Int   maxBlock = lfnWindowBuffer2[0];

    for (Int i = 1; i < WINDOWS_PER_BLOCK; i++)
    {
        if (lfnWindowBuffer2[i] > maxBlock)
        {
            maxBlock = lfnWindowBuffer2[i];
        }
        if (lfnWindowBuffer2[i] < minBlock)
        {
            minBlock = lfnWindowBuffer2[i];
        }
    }

    lfnBlockValue = maxBlock - minBlock;

    // Method movmean()
    /*
    Word acc = lfnBlockValue;
    for (Int i = 0; i < MOVMEAN_WINDOW - 1; i++)
    {
        acc += lastLfnBlockValue[i];
    }
    filteredLfnBlockValue = acc / MOVMEAN_WINDOW;

    
    for (Int i = 0; i < MOVMEAN_WINDOW - 2; i++)
    {
        lastLfnBlockValue[i] = lastLfnBlockValue[i + 1];    //shift values to left side of array
    }
    lastLfnBlockValue[MOVMEAN_WINDOW - 2] = lfnBlockValue;*/


    // consecutive check
    if (lfnBlockValue >= LFN_THRESHOLD)
    {
        if (lfnCountAbove < LFN_CONSEC_START)
        {
            lfnCountAbove++;
        }

        lfnCountBelow = 0;
    }
    else
    {
        if (lfnCountBelow < LFN_CONSEC_END)
        {
            lfnCountBelow++;
        }

        lfnCountAbove = 0;
    }

    if (!lfnFlag && lfnCountAbove >= LFN_CONSEC_START) //&& filteredLfnBlockValue >= LFN_THRESHOLD)
    {
        lfnFlag = true;
        lfnCountAbove = 0;
        lfnCountBelow = 0;
    }
    else if (lfnFlag && lfnCountBelow >= LFN_CONSEC_END) //&& filteredLfnBlockValue < LFN_THRESHOLD)
    {
        lfnFlag = false;
        lfnCountAbove = 0;
        lfnCountBelow = 0;
    }

}

void NoiseAlg::processHfn()
{
    if (blockBeatCount > 0)
    {
        hfnBlockValue = hfnBlockSum / blockBeatCount;
    }
    else
    {
        hfnBlockValue = 0;
    }

    hfnBlockSum = 0;
    blockBeatCount = 0;

    // consecutive check
    if (hfnBlockValue >= HFN_THRESHOLD)
    {
        if (hfnCountAbove < HFN_CONSEC_START)
        {
            hfnCountAbove++;
        }

        hfnCountBelow = 0;
    }
    else
    {
        if (hfnCountBelow < HFN_CONSEC_END)
        {
            hfnCountBelow++;
        }

        hfnCountAbove = 0;
    }

    if (!hfnFlag && hfnCountAbove >= HFN_CONSEC_START)
    {
        hfnFlag = true;
        hfnCountAbove = 0;
        hfnCountBelow = 0;
    }
    else if (hfnFlag && hfnCountBelow >= HFN_CONSEC_END)
    {
        hfnFlag = false;
        hfnCountAbove = 0;
        hfnCountBelow = 0;
    }
}

void NoiseAlg::processMismatch()
{
    //update mismatch value after 6 sec (3 block(2 sec) in a row)
    mismatchBlockCounter++;
    if (mismatchBlockCounter >= MISMATCH_BLOCK_NUM)
    {
        mismatchBlockCounter = 0;

        if (mismatchBlockBeatCount == 0)
        {
            mismatchBlockValue = 0;
        }

        if (mismatchBlockBeatCount == 1)
        {
            mismatchBlockValue = mismatchValueBuffer[0];
        }

        if (mismatchBlockBeatCount == 2)
        {
            mismatchBlockValue = (mismatchValueBuffer[0] + mismatchValueBuffer[1]) / 2;
        }

        if (mismatchBlockBeatCount > 2)
        {
            for (Int j = mismatchBlockBeatCount - 1; j > 0; j--) //Descending
            {
                for (Int i = j - 1; i >= 0; i--)
                {
                    if (mismatchValueBuffer[j] > mismatchValueBuffer[i])
                    {
                        Float dummy = mismatchValueBuffer[j];
                        mismatchValueBuffer[j] = mismatchValueBuffer[i];
                        mismatchValueBuffer[i] = dummy;
                    }
                }
            }

            // mean Excluding the Two Largest Values
            Float sum = 0;
            for (Int i = 2; i < mismatchBlockBeatCount; i++)
            {
                sum += mismatchValueBuffer[i];
            }

            mismatchBlockValue = sum / (mismatchBlockBeatCount - 2);
        }

        mismatchBlockBeatCount = 0;
    }
    
    //calculate 2nd rule for mismatch from lfn, every 2 seconds
    if (lfnBlockValue >= MISMATCH_LFN_THRESHOLD)
    {
        if (mismatchLfnCountAbove < LFN_CONSEC_START)
        {
            mismatchLfnCountAbove++;
        }

        mismatchLfnCountBelow = 0;
    }
    else
    {
        if (mismatchLfnCountBelow < LFN_CONSEC_END)
        {
            mismatchLfnCountBelow++;
        }

        mismatchLfnCountAbove = 0;
    }

    if (!mismatchLfnFlag && mismatchLfnCountAbove >= LFN_CONSEC_START)
    {
        mismatchLfnFlag = true;
        mismatchLfnCountAbove = 0;
        mismatchLfnCountBelow = 0;
    }
    else if (mismatchLfnFlag && mismatchLfnCountBelow >= LFN_CONSEC_END)
    {
        mismatchLfnFlag = false;
        mismatchLfnCountAbove = 0;
        mismatchLfnCountBelow = 0;
    }

    // Final decision for mismatch 
    if (mismatchBlockValue > MISMATCH_THRESHOLD && mismatchLfnFlag)
    {
        mismatchFlag = true;
    }
    else
    {
        mismatchFlag = false;
    }
}


Int NoiseAlg::NotchFilter(Int x)
{
    const Int num[3] = { 9270 , 0 , 9270 };
    const Int den[3] = { 9999 , 0 , 8541 };

    Float y = 0;

    y = (Float)x * num[0];
    y += xNotch[0] * num[1];
    y += xNotch[1] * num[2];

    y -= yNotch[0] * den[1];
    y -= yNotch[1] * den[2];

    y = (Int)myRound(y / den[0]);

    //update xNotch, yNotch
    xNotch[1] = xNotch[0];
    xNotch[0] = x;
    yNotch[1] = yNotch[0];
    yNotch[0] = (Int)y;

    return (Int)y;
}

Int NoiseAlg::LowPassFilter(Int TempData)
{
    /*Matlab:
          b = fir1(24,65/(200/2)) ; % 65 Hz --> (-6 dB) => (-3 dB) --> 61.7 Hz
          Num = round(b*10000); I change center value( 6514->6512 ) to sum(Num)=10000
    */

    const Int Num[LPOrder + 1] = { -12, -13 , 45 , -35 , -73 , 189 , -89 , -297, 584 , -144 , -1211 , 2798 , 6512, 2798 , -1211 , -144 , 584, -297 ,-89 , 189 , -73 , -35 , 45 ,-13 , -12 };

    Int FilteredDataLP = 0;

    //convolve filter coefficient and data
    Word TempAcc = 0;
    TempAcc = (Word)TempData * Num[0];
    for (Int j = 1; j <= LPOrder; j++)
    {
        TempAcc += (Word)TempData_last[j - 1] * Num[j];
    }
    FilteredDataLP = (Int)(TempAcc / 10000);

    //Update TempData_last
    for (Int i = (LPOrder - 1); i > 0; i--)
    {
        TempData_last[i] = TempData_last[i - 1];
    }
    TempData_last[0] = TempData;

    return FilteredDataLP;
}

Int NoiseAlg::HighPassFilter(Int TempData)
{
    const Int Num[2] = { 9845,-9845 };
    const Int Den[2] = { 10000,-9690 };

    Int  FilteredDataHP = 0;
    Word TempAcc = ((Word)TempData_1 * Num[1] + (Word)TempData * Num[0] - (Word)FilteredDataHP_1 * Den[1]);
    FilteredDataHP = (Int)(TempAcc / Den[0]);

    TempData_1 = TempData;
    FilteredDataHP_1 = FilteredDataHP;

    return FilteredDataHP;
}

Int NoiseAlg::myRound(Float x)
{
    Int y = 0;

    if (x > 0)
    {
        y = (Int)(x + 0.5);
    }
    else if (x < 0)
    {
        y = (Int)(x - 0.5);
    }

    return(y);
}
