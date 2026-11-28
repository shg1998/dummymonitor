#include "AnnotationAlg.h"

void AnnotationAlg::AnnotationAlgInit(struct AnnotationAlgStrIn* AnnotationAlgIn, struct AnnotationAlgStrOut* AnnotationAlgOut)
{
    if (isInitiated) return;

    //Init AnnotationAlg inputs
    AnnotationAlgIn->ecgSample          = 0;
    AnnotationAlgIn->detectDelay        = 0;

    //Init AnnotationAlg outputs
    AnnotationAlgOut->delay             = 0;
    AnnotationAlgOut->beatType          = 0;
    AnnotationAlgOut->beatMatch         = 0;
    AnnotationAlgOut->pWaveFlag         = false;

    //Init Hamilton
    ResetBDAC();

    isInitiated = true;
}

void AnnotationAlg::AnnotationAlgMain(struct AnnotationAlgStrIn* AnnotationAlgIn, struct AnnotationAlgStrOut* AnnotationAlgOut)
{
    isInitiated = false;

    Int  delay       = 0;
    Int  beatType    = UNKNOWN;
    Int  beatMatch   = 0;
    bool pWaveFlag   = true;

    delay = BeatDetectAndClassify(AnnotationAlgIn->ecgSample, &beatType, &beatMatch, AnnotationAlgIn->detectDelay, &pWaveFlag);

    AnnotationAlgOut->delay     = delay;
    AnnotationAlgOut->beatType  = beatType;
    AnnotationAlgOut->beatMatch = beatMatch;
    AnnotationAlgOut->pWaveFlag = pWaveFlag;
}


/*****************************************************************************
FILE:  ANALBEAT.CPP
*******************************************************************************/

/****************************************************************
    IsoCheck determines whether the amplitudes of a run
    of data fall within a sufficiently small amplitude that
    the run can be considered isoelectric.
*****************************************************************/

Int AnnotationAlg::IsoCheck(Int* data, Int isoLength)
{
    Int i, max, min;

    for (i = 1, max = min = data[0]; i < isoLength; ++i)
    {
        if (data[i] > max)
        {
            max = data[i];
        }
        else if (data[i] < min)
        {
            min = data[i];
        }
    }
    if (max - min < ISO_LIMIT)
    {
        return(1);
    }
    return(0);
}


/**********************************************************************
    AnalyzeBeat takes a beat buffer as input and returns (via pointers)
    estimates of the QRS onset, QRS offset, polarity, isoelectric level
    beat beginning (P-wave onset), and beat ending (T-wave offset).
    Analyze Beat assumes that the beat has been sampled at 100 Hz, is
    BEATLGTH long, and has an R-wave location of roughly FIDMARK.

    Note that beatBegin is the number of samples before FIDMARK that
    the beat begins and beatEnd is the number of samples after the
    FIDMARK that the beat ends.
************************************************************************/

void AnnotationAlg::AnalyzeBeat(Int* beat, Int* onset, Int* offset, Int* isoLevel, Int* beatBegin, Int* beatEnd, Int* amp)
{
    Int maxSlope = 0, maxSlopeI, minSlope = 0, minSlopeI;
    Int maxV, minV;
    Int isoStart, isoEnd;
    Int slope, i;
    // Search back from the fiducial mark to find the isoelectric region preceeding the QRS complex.
    for (i = FIDMARK - ISO_LENGTH2; (i > 0) && (IsoCheck(&beat[i], ISO_LENGTH2) == 0); --i);
    // If the first search didn't turn up any isoelectric region, look for a shorter isoelectric region.
    if (i == 0)
    {
        for (i = FIDMARK - ISO_LENGTH1; (i > 0) && (IsoCheck(&beat[i], ISO_LENGTH1) == 0); --i);
        isoStart = i + (ISO_LENGTH1 - 1);
    }
    else
    {
        isoStart = i + (ISO_LENGTH2 - 1);
    }
    // Search forward from the R-wave to find an isoelectric region following the QRS complex.
    for (i = FIDMARK; (i < BEATLGTH) && (IsoCheck(&beat[i], ISO_LENGTH1) == 0); ++i);
    isoEnd = i;
    // Find the maximum and minimum slopes on the QRS complex.
    i = FIDMARK - BEAT_MS150;
    maxSlope = minSlope = beat[i] - beat[i - 1];//Aalizadeh changed 2nd maxSlope to minSlope
    maxSlopeI = minSlopeI = i;
    for (; i < FIDMARK + BEAT_MS150; ++i)
    {
        slope = beat[i] - beat[i - 1];
        if (slope > maxSlope)
        {
            maxSlope = slope;
            maxSlopeI = i;
        }
        else if (slope < minSlope)
        {
            minSlope = slope;
            minSlopeI = i;
        }
    }
    // Use the smallest of max or min slope for search parameters.
    if (maxSlope > -minSlope)
    {
        maxSlope = -minSlope;
    }
    else
    {
        minSlope = -maxSlope;
    }
    if (maxSlopeI < minSlopeI)
    {
        // Search back from the maximum slope point for the QRS onset.
        for (i = maxSlopeI; (i > 0) && ((beat[i] - beat[i - 1]) > (maxSlope >> 2)); --i);
        *onset = i - 1;
        // Check to see if this was just a brief inflection.
        for (; (i > *onset - INF_CHK_N) && ((beat[i] - beat[i - 1]) <= (maxSlope >> 2)); --i);
        if (i > *onset - INF_CHK_N)
        {
            for (; (i > 0) && ((beat[i] - beat[i - 1]) > (maxSlope >> 2)); --i);
            *onset = i - 1;
        }
        i = *onset + 1;
        // Check to see if a large negative slope follows an inflection. If so, extend the onset a little more.
        for (; (i > *onset - INF_CHK_N) && ((beat[i - 1] - beat[i]) < (maxSlope >> 2)); --i);
        if (i > *onset - INF_CHK_N)
        {
            for (; (i > 0) && ((beat[i - 1] - beat[i]) > (maxSlope >> 2)); --i);
            *onset = i - 1;
        }
        // Search forward from minimum slope point for QRS offset.
        for (i = minSlopeI; (i < BEATLGTH) && ((beat[i] - beat[i - 1]) < (minSlope >> 2)); ++i);
        *offset = i;
        // Make sure this wasn't just an inflection.
        for (; (i < *offset + INF_CHK_N) && ((beat[i] - beat[i - 1]) >= (minSlope >> 2)); ++i);
        if (i < *offset + INF_CHK_N)
        {
            for (; (i < BEATLGTH) && ((beat[i] - beat[i - 1]) < (minSlope >> 2)); ++i);
            *offset = i;
        }
        i = *offset;
        // Check to see if there is a significant upslope following the end of the down slope.
        for (; (i < *offset + BEAT_MS40) && ((beat[i - 1] - beat[i]) > (minSlope >> 2)); ++i);
        if (i < *offset + BEAT_MS40)
        {
            for (; (i < BEATLGTH) && ((beat[i - 1] - beat[i]) < (minSlope >> 2)); ++i);
            *offset = i;
            // One more search motivated by PVC shape in 123.
            for (; (i < *offset + BEAT_MS60) && (beat[i] - beat[i - 1] > (minSlope >> 2)); ++i);
            if (i < *offset + BEAT_MS60)
            {
                for (; (i < BEATLGTH) && (beat[i] - beat[i - 1] < (minSlope >> 2)); ++i);
                *offset = i;
            }
        }
    }
    else
    {
        // Search back from the minimum slope point for the QRS onset.
        for (i = minSlopeI; (i > 0) && ((beat[i] - beat[i - 1]) < (minSlope >> 2)); --i);
        *onset = i - 1;
        // Check to see if this was just a brief inflection.
        for (; (i > *onset - INF_CHK_N) && ((beat[i] - beat[i - 1]) >= (minSlope >> 2)); --i);
        if (i > *onset - INF_CHK_N)
        {
            for (; (i > 0) && ((beat[i] - beat[i - 1]) < (minSlope >> 2)); --i);
            *onset = i - 1;
        }
        i = *onset + 1;
        // Check for significant positive slope after a turning point.
        for (; (i > *onset - INF_CHK_N) && ((beat[i - 1] - beat[i]) > (minSlope >> 2)); --i);
        if (i > *onset - INF_CHK_N)
        {
            for (; (i > 0) && ((beat[i - 1] - beat[i]) < (minSlope >> 2)); --i);
            *onset = i - 1;
        }
        // Search forward from maximum slope point for QRS offset.
        for (i = maxSlopeI; (i < BEATLGTH) && ((beat[i] - beat[i - 1]) > (maxSlope >> 2)); ++i);
        *offset = i;
        // Check to see if this was just a brief inflection.
        for (; (i < *offset + INF_CHK_N) && ((beat[i] - beat[i - 1]) <= (maxSlope >> 2)); ++i);
        if (i < *offset + INF_CHK_N)
        {
            for (; (i < BEATLGTH) && ((beat[i] - beat[i - 1]) > (maxSlope >> 2)); ++i);
            *offset = i;
        }
        i = *offset;
        // Check to see if there is a significant downslope following the end of the up slope.
        for (; (i < *offset + BEAT_MS40) && ((beat[i - 1] - beat[i]) < (maxSlope >> 2)); ++i);
        if (i < *offset + BEAT_MS40)
        {
            for (; (i < BEATLGTH) && ((beat[i - 1] - beat[i]) > (maxSlope >> 2)); ++i);
            *offset = i;
        }
    }
    // If the estimate of the beginning of the isoelectric level was at the beginning of the beat,use the slope based QRS onset point
        //as the iso electric point.
    if ((isoStart == ISO_LENGTH1 - 1) && (*onset > isoStart)) // ** 4/19 **
    {
        isoStart = *onset;
    }
    // Otherwise, if the isoelectric start and the slope based points are close, use the isoelectric start point.
    else if (*onset - isoStart < BEAT_MS50)
    {
        *onset = isoStart;
    }
    // If the isoelectric end and the slope based QRS offset are close use the isoelectic based point.
    if (isoEnd - *offset < BEAT_MS50)
    {
        *offset = isoEnd;
    }
    *isoLevel = beat[isoStart];
    // Find the maximum and minimum values in the QRS.
    for (i = *onset, maxV = minV = beat[*onset]; i < *offset; ++i)
    {
        if (beat[i] > maxV)
        {
            maxV = beat[i];
        }
        else if (beat[i] < minV)
        {
            minV = beat[i];
        }
    }
    // If the offset is significantly below the onset and the offset is on a negative slope, add the next up slope to the width.
    if ((beat[*onset] - beat[*offset] > ((maxV - minV) >> 2) + ((maxV - minV) >> 3)))
    {
        // Find the maximum slope between the finish and the end of the buffer.
        for (i = maxSlopeI = *offset, maxSlope = beat[*offset] - beat[*offset - 1]; (i < *offset + BEAT_MS100) && (i < BEATLGTH); ++i)
        {
            slope = beat[i] - beat[i - 1];
            if (slope > maxSlope)
            {
                maxSlope = slope;
                maxSlopeI = i;
            }
        }
        // Find the new offset.
        if (maxSlope > 0)
        {
            for (i = maxSlopeI; (i < BEATLGTH) && (beat[i] - beat[i - 1] > (maxSlope >> 1)); ++i);
            *offset = i;
        }
    }
    // Determine beginning and ending of the beat.Search for an isoelectric region that precedes the R-wave.by at least 250 ms.
    for (i = FIDMARK - BEAT_MS250; (i >= BEAT_MS80) && (IsoCheck(&beat[i - BEAT_MS80], BEAT_MS80) == 0); --i);
    *beatBegin = i;
    // If there was an isoelectric section at 250 ms before the R-wave, search forward for the isoelectric region closest
    // to the R-wave.  But leave at least 50 ms between beat begin and onset, or else normal beat onset is within PVC QRS complexes.
    // that screws up noise estimation.
    if (*beatBegin == FIDMARK - BEAT_MS250)
    {
        for (; (i < *onset - BEAT_MS50) && (IsoCheck(&beat[i - BEAT_MS80], BEAT_MS80) == 1); ++i);
        *beatBegin = i - 1;
    }
    // Rev 1.1
    else if (*beatBegin == BEAT_MS80 - 1)
    {
        for (; (i < *onset) && (IsoCheck(&beat[i - BEAT_MS80], BEAT_MS80) == 0); ++i);
        if (i < *onset)
        {
            for (; (i < *onset) && (IsoCheck(&beat[i - BEAT_MS80], BEAT_MS80) == 1); ++i);
            if (i < *onset)
            {
                *beatBegin = i - 1;
            }
        }
    }
    // Search for the end of the beat as the first isoelectric segment that follows the beat by at least 300 ms.
    for (i = FIDMARK + BEAT_MS300; (i < BEATLGTH) && (IsoCheck(&beat[i], BEAT_MS80) == 0); ++i);
    *beatEnd = i;
    // If the signal was isoelectric at 300 ms. search backwards.
    /*	           if(*beatEnd == FIDMARK+30)
    {
    for(; (i > *offset) && (IsoCheck(&beat[i],8) != 0); --i);
    *beatEnd = i;
    }
    */
    // Calculate beat amplitude.
    maxV = minV = beat[*onset];
    for (i = *onset; i < *offset; ++i)
    {
        if (beat[i] > maxV)
        {
            maxV = beat[i];
        }
        else if (beat[i] < minV)
        {
            minV = beat[i];
        }
    }
    *amp = maxV - minV;
}

/*****************************************************************************
FILE:  RYTHMCHK.CPP
*******************************************************************************/

/***************************************************************************
    ResetRhythmChk() resets static variables used for rhythm classification.
****************************************************************************/

void AnnotationAlg::ResetRhythmChk(void)
{
    BeatCount = 0;
    ClassifyState = LEARNING;
}

/*****************************************************************************
    RhythmChk() takes an R-to-R interval as input and, based on previous R-to-R
    intervals, classifys the interval as NORMAL, PVC, or UNKNOWN.
******************************************************************************/

Int AnnotationAlg::RhythmChk(Int rr)
{
    Int i, regular = 1;
    Int NNEst, NVEst;

    BigeminyFlag = 0;

    // Wait for at least 4 beats before classifying anything.
    if (BeatCount < 4)
    {
        if (++BeatCount == 4)
        {
            ClassifyState = READY;
        }
    }
    // Stick the new RR interval into the RR interval Buffer.

    for (i = RBB_LENGTH - 1; i > 0; --i)
    {
        RRBuffer[i] = RRBuffer[i - 1];
        RRTypes[i] = RRTypes[i - 1];
    }

    RRBuffer[0] = rr;

    if (ClassifyState == LEARNING)
    {
        RRTypes[0] = QQ;
        return(UNKNOWN);
    }

    // If we couldn't tell what the last interval was...

    if (RRTypes[1] == QQ)
    {
        for (i = 0, regular = 1; i < 3; ++i)
        {
            if (RRMatch(RRBuffer[i], RRBuffer[i + 1]) == 0)
            {
                regular = 0;
            }
        }

        // If this, and the last three intervals matched, classify
        // it as Normal-Normal.

        if (regular == 1)
        {
            RRTypes[0] = NN;
            return(NORMAL);
        }

        // Check for bigeminy.
        // Call bigeminy if every other RR matches and
        // consecutive beats do not match.

        for (i = 0, regular = 1; i < 6; ++i)
        {
            if (RRMatch(RRBuffer[i], RRBuffer[i + 2]) == 0)
            {
                regular = 0;
            }
        }
        for (i = 0; i < 6; ++i)
        {
            if (RRMatch(RRBuffer[i], RRBuffer[i + 1]) != 0)
            {
                regular = 0;
            }
        }
        if (regular == 1)
        {
            BigeminyFlag = 1;
            if (RRBuffer[0] < RRBuffer[1])
            {
                RRTypes[0] = NV;
                RRTypes[1] = VN;
                return(PVC);
            }
            else
            {
                RRTypes[0] = VN;
                RRTypes[1] = NV;
                return(NORMAL);
            }
        }
        // Check for NNVNNNV pattern.
        if (RRShort(RRBuffer[0], RRBuffer[1]) && RRMatch(RRBuffer[1], RRBuffer[2])
            && RRMatch(RRBuffer[2] * 2, RRBuffer[3] + RRBuffer[4]) &&
            RRMatch(RRBuffer[4], RRBuffer[0]) && RRMatch(RRBuffer[5], RRBuffer[2]))
        {
            RRTypes[0] = NV;
            RRTypes[1] = NN;
            return(PVC);
        }
        // If the interval is not part of a bigeminal or regular pattern, give up.
        else
        {
            RRTypes[0] = QQ;
            return(UNKNOWN);
        }
    }

    // If the previous two beats were normal...
    else if (RRTypes[1] == NN)
    {
        if (RRShort2(RRBuffer, RRTypes))
        {
            if (RRBuffer[1] < BRADY_LIMIT)
            {
                RRTypes[0] = NV;
                return(PVC);
            }
            else
            {
                RRTypes[0] = QQ;
            }
            return(UNKNOWN);
        }


        // If this interval matches the previous interval, then it
        // is regular.

        else if (RRMatch(RRBuffer[0], RRBuffer[1]))
        {
            RRTypes[0] = NN;
            return(NORMAL);
        }

        // If this interval is short..

        else if (RRShort(RRBuffer[0], RRBuffer[1]))
        {

            // But matches the one before last and the one before
            // last was NN, this is a normal interval.

            if (RRMatch(RRBuffer[0], RRBuffer[2]) && (RRTypes[2] == NN))
            {
                RRTypes[0] = NN;
                return(NORMAL);
            }

            // If the rhythm wasn't bradycardia, call it a PVC.

            else if (RRBuffer[1] < BRADY_LIMIT)
            {
                RRTypes[0] = NV;
                return(PVC);
            }

            // If the regular rhythm was bradycardia, don't assume that it was a PVC.


            else
            {
                RRTypes[0] = QQ;
                return(UNKNOWN);
            }
        }

        // If the interval isn't normal or short, then classify
        // it as normal but don't assume normal for future
        // rhythm classification.

        else
        {
            RRTypes[0] = QQ;
            return(NORMAL);
        }
    }

    // If the previous beat was a PVC...

    else if (RRTypes[1] == NV)
    {

        if (RRShort2(&RRBuffer[1], &RRTypes[1]))
        {
            /*		if(RRMatch2(RRBuffer[0],RRBuffer[1]))
                        {
                        RRTypes[0] = VV;
                        return(PVC);
                        } */

            if (RRMatch(RRBuffer[0], RRBuffer[1]))
            {
                RRTypes[0] = NN;
                RRTypes[1] = NN;
                return(NORMAL);
            }
            else if (RRBuffer[0] > RRBuffer[1])
            {
                RRTypes[0] = VN;
                return(NORMAL);
            }
            else
            {
                RRTypes[0] = QQ;
                return(UNKNOWN);
            }
        }

        // If this interval matches the previous premature
        // interval assume a ventricular couplet.

        else if (RRMatch(RRBuffer[0], RRBuffer[1]))
        {
            RRTypes[0] = VV;
            return(PVC);
        }

        // If this interval is larger than the previous
        // interval, assume that it is NORMAL.

        else if (RRBuffer[0] > RRBuffer[1])
        {
            RRTypes[0] = VN;
            return(NORMAL);
        }

        // Otherwise don't make any assumputions about
        // what this interval represents.

        else
        {
            RRTypes[0] = QQ;
            return(UNKNOWN);
        }
    }

    // If the previous beat followed a PVC or couplet etc...

    else if (RRTypes[1] == VN)
    {
        // Find the last NN interval.
        for (i = 2; (RRTypes[i] != NN) && (i < RBB_LENGTH); ++i);
        // If there was an NN interval in the interval buffer...
        if (i != RBB_LENGTH)
        {
            NNEst = RRBuffer[i];
            // and it matches, classify this interval as NORMAL.
            if (RRMatch(RRBuffer[0], NNEst))
            {
                RRTypes[0] = NN;
                return(NORMAL);
            }
        }
        else
        {
            NNEst = 0;
        }

        for (i = 2; (RRTypes[i] != NV) && (i < RBB_LENGTH); ++i);
        if (i != RBB_LENGTH)
        {
            NVEst = RRBuffer[i];
        }
        else
        {
            NVEst = 0;
        }
        if ((NNEst == 0) && (NVEst != 0))
        {
            NNEst = (RRBuffer[1] + NVEst) >> 1;
        }

        // NNEst is either the last NN interval or the average
        // of the most recent NV and VN intervals.

        // If the interval is closer to NN than NV, try
        // matching to NN.

        if((NVEst != 0) &&
            (abs(NNEst - RRBuffer[0]) < abs(NVEst - RRBuffer[0])) &&
            RRMatch(NNEst,RRBuffer[0]))
        {
            RRTypes[0] = NN;
            return(NORMAL);
        }

        // If this interval is closer to NV than NN, try
        // matching to NV.

        else if((NVEst != 0) &&
            (abs(NNEst - RRBuffer[0]) > abs(NVEst - RRBuffer[0])) &&
            RRMatch(NVEst,RRBuffer[0]))
        {
            RRTypes[0] = NV;
            return(PVC);
        }

        // If equally close, or we don't have an NN or NV in the buffer,
        // who knows what it is.
        else
        {
            RRTypes[0] = QQ;
            return(UNKNOWN);
        }
    }

    // Otherwise the previous interval must have been a VV

    else
    {

        // Does this match previous VV.

        if (RRMatch(RRBuffer[0], RRBuffer[1]))
        {
            RRTypes[0] = VV;
            return(PVC);
        }

        // If this doesn't match a previous VV interval, assume
        // any new interval is recovery to Normal beat.

        else
        {
            if (RRShort(RRBuffer[0], RRBuffer[1]))
            {
                RRTypes[0] = QQ;
                return(UNKNOWN);
            }
            else
            {
                RRTypes[0] = VN;
                return(NORMAL);
            }
        }
    }
}

/***********************************************************************
    RRMatch() test whether two intervals are within 12.5% of their mean.
************************************************************************/

Int AnnotationAlg::RRMatch(Int rr0, Int rr1)
{
    if (abs(rr0 - rr1) < ((rr0 + rr1) >> 3))
    {
        return(1);
    }
    else
    {
        return(0);
    }
}

/************************************************************************
    RRShort() tests whether an interval is less than 75% of the previous
    interval.
*************************************************************************/

Int AnnotationAlg::RRShort(Int rr0, Int rr1)
{
    if (rr0 < rr1 - (rr1 >> 2))
    {
        return(1);
    }
    else
    {
        return(0);
    }
}

/*************************************************************************
    IsBigeminy() allows external access to the bigeminy flag to check whether
    a bigeminal rhythm is in progress.
**************************************************************************/

Int AnnotationAlg::IsBigeminy(void)
{
    return(BigeminyFlag);
}

/**************************************************************************
 Check for short interval in very regular rhythm.
**************************************************************************/

Int AnnotationAlg::RRShort2(Int* rrIntervals, Int* rrTypes)
{
    Int rrMean = 0, i, nnCount;

    for (i = 1, nnCount = 0; (i < 7) && (nnCount < 4); ++i)
    {
        if (rrTypes[i] == NN)
        {
            ++nnCount;
            rrMean += rrIntervals[i];
        }
    }

    // Return if there aren't at least 4 normal intervals.

    if (nnCount != 4)
    {
        return(0);
    }
    rrMean >>= 2;

    for (i = 1, nnCount = 0; (i < 7) && (nnCount < 4); ++i)
    {
        if (rrTypes[i] == NN)
        {
            if (abs(rrMean - rrIntervals[i]) > (rrMean >> 4))
            {
                i = 10;
            }
        }
    }

    if ((i < 9) && (rrIntervals[0] < (rrMean - (rrMean >> 3))))
    {
        return(1);
    }
    else
    {
        return(0);
    }
}

Int AnnotationAlg::RRMatch2(Int rr0, Int rr1)
{
    if (abs(rr0 - rr1) < ((rr0 + rr1) >> 4))
    {
        return(1);
    }
    else
    {
        return(0);
    }
}


/*****************************************************************************
FILE:  MATCH.CPP
*******************************************************************************/

/***************************************************************************
ResetMatch() resets static variables involved with template matching.
****************************************************************************/

void AnnotationAlg::ResetMatch(void)
{
    Int i, j;
    TypeCount = 0;
    for (i = 0; i < MAXTYPES; ++i)
    {
        BeatCounts[i] = 0;
        BeatClassifications[i] = UNKNOWN;
        for (j = 0; j < 8; ++j)
        {
            MIs[i][j] = 0;
        }
    }
}

/**************************************************************************
    CompareBeats() takes two beat buffers and compares how well they match
    point-by-point.  Beat2 is shifted and scaled to produce the closest
    possible match.  The metric returned is the sum of the absolute
    differences between beats divided by the amplitude of the beats.  The
    shift used for the match is returned via the pointer *shiftAdj.
***************************************************************************/

Double AnnotationAlg::CompareBeats(Int* beat1, Int* beat2, Int* shiftAdj)
{
    Int i, max, min, magSum, shift;
    Lint beatDiff, meanDiff, minDiff, minShift;
    Double  metric, scaleFactor, tempD;

    // Calculate the magnitude of each beat.

    max = min = beat1[MATCH_START];
    for (i = MATCH_START + 1; i < MATCH_END; ++i)
    {
        if (beat1[i] > max)
        {
            max = beat1[i];
        }
        else if (beat1[i] < min)
        {
            min = beat1[i];
        }
    }
    magSum = max - min;

    i = MATCH_START;
    max = min = beat2[i];
    for (i = MATCH_START + 1; i < MATCH_END; ++i)
    {
        if (beat2[i] > max)
        {
            max = beat2[i];
        }
        else if (beat2[i] < min)
        {
            min = beat2[i];
        }
    }
    // magSum += max - min ;
    scaleFactor = magSum;
    scaleFactor /= max - min;
    magSum *= 2;

    // Calculate the sum of the point-by-point
    // absolute differences for five possible shifts.

    for (shift = -MAX_SHIFT; shift <= MAX_SHIFT; ++shift)
    {
        for (i = FIDMARK - (MATCH_LENGTH >> 1), meanDiff = 0;
            i < FIDMARK + (MATCH_LENGTH >> 1); ++i)
        {
            tempD = beat2[i + shift];
            tempD *= scaleFactor;
            meanDiff += Lint(beat1[i] - tempD); // beat2[i+shift] ;
        }
        meanDiff /= MATCH_LENGTH;

        for (i = FIDMARK - (MATCH_LENGTH >> 1), beatDiff = 0;
            i < FIDMARK + (MATCH_LENGTH >> 1); ++i)
        {
            tempD = beat2[i + shift];
            tempD *= scaleFactor;
            beatDiff += (Lint)fabs(beat1[i] - meanDiff - tempD); // beat2[i+shift]  ) ;  //Aalizadeh change abs() to fabs()
        }


        if (shift == -MAX_SHIFT)
        {
            minDiff = beatDiff;
            minShift = -MAX_SHIFT;
        }
        else if (beatDiff < minDiff)
        {
            minDiff = beatDiff;
            minShift = shift;
        }
    }

    metric = minDiff;
    *shiftAdj = (Int)minShift;
    metric /= magSum;

    // Metric scales inversely with match length.
    // algorithm was originally tuned with a match
    // length of 30.

    metric *= 30;
    metric /= MATCH_LENGTH;
    return(metric);
}

/***************************************************************************
    CompareBeats2 is nearly the same as CompareBeats above, but beat2 is
    not scaled before calculating the match metric.  The match metric is
    then the sum of the absolute differences divided by the average amplitude
    of the two beats.
****************************************************************************/

Double AnnotationAlg::CompareBeats2(Int* beat1, Int* beat2, Int* shiftAdj)
{
    Int i, max, min, shift;
    Int mag1, mag2;
    Lint beatDiff, meanDiff, minDiff, minShift;
    Double metric;

    // Calculate the magnitude of each beat.
    max = min = beat1[MATCH_START];
    for (i = MATCH_START + 1; i < MATCH_END; ++i)
    {
        if (beat1[i] > max)
        {
            max = beat1[i];
        }
        else if (beat1[i] < min)
        {
            min = beat1[i];
        }
    }
    mag1 = max - min;
    i = MATCH_START;
    max = min = beat2[i];
    for (i = MATCH_START + 1; i < MATCH_END; ++i)
    {
        if (beat2[i] > max)
        {
            max = beat2[i];
        }
        else if (beat2[i] < min)
        {
            min = beat2[i];
        }
    }
    mag2 = max - min;

    // Calculate the sum of the point-by-point
    // absolute differences for five possible shifts.

    for (shift = -MAX_SHIFT; shift <= MAX_SHIFT; ++shift)
    {
        for (i = FIDMARK - (MATCH_LENGTH >> 1), meanDiff = 0; i < FIDMARK + (MATCH_LENGTH >> 1); ++i)
        {
            meanDiff += beat1[i] - beat2[i + shift];
        }
        meanDiff /= MATCH_LENGTH;
        for (i = FIDMARK - (MATCH_LENGTH >> 1), beatDiff = 0; i < FIDMARK + (MATCH_LENGTH >> 1); ++i)
        {
            beatDiff += abs(beat1[i] - meanDiff- beat2[i+shift]);
        }

        if (shift == -MAX_SHIFT)
        {
            minDiff = beatDiff;
            minShift = -MAX_SHIFT;
        }
        else if (beatDiff < minDiff)
        {
            minDiff = beatDiff;
            minShift = shift;
        }
    }
    metric = minDiff;
    *shiftAdj = (Int)minShift;
    metric /= (mag1 + mag2);

    // Metric scales inversely with match length.
    // algorithm was originally tuned with a match
    // length of 30.

    metric *= 30;
    metric /= MATCH_LENGTH;

    return(metric);
}

/************************************************************************
UpdateBeat() averages a new beat into an average beat template by adding
1/8th of the new beat to 7/8ths of the average beat.
*************************************************************************/

void AnnotationAlg::UpdateBeat(Int* aveBeat, Int* newBeat, Int shift)
{
    Int i;
    Lint tempLong;

    for (i = 0; i < BEATLGTH; ++i)
    {
        if ((i + shift >= 0) && (i + shift < BEATLGTH))
        {
            tempLong = aveBeat[i];
            tempLong *= 7;
            tempLong += newBeat[i + shift];
            tempLong >>= 3;
            aveBeat[i] = (Int)tempLong;
        }
    }
}

/*******************************************************
    GetTypesCount returns the number of types that have
    been detected.
*******************************************************/

Int AnnotationAlg::GetTypesCount(void)
{
    return(TypeCount);
}

/********************************************************
    GetBeatTypeCount returns the number of beats of a
    a particular type have been detected.
********************************************************/

Int AnnotationAlg::GetBeatTypeCount(Int type)
{
    return(BeatCounts[type]);
}

/*******************************************************
    GetBeatWidth returns the QRS width estimate for
    a given type of beat.
*******************************************************/

Int AnnotationAlg::GetBeatWidth(Int type)
{
    return(BeatWidths[type]);
}

/*******************************************************
    GetBeatCenter returns the point between the onset and
    offset of a beat.
********************************************************/

Int AnnotationAlg::GetBeatCenter(Int type)
{
    return(BeatCenters[type]);
}

/*******************************************************
    GetBeatClass returns the present classification for
    a given beat type (NORMAL, PVC, or UNKNOWN).
********************************************************/

Int AnnotationAlg::GetBeatClass(Int type)
{
    if (type == MAXTYPES)
    {
        return(UNKNOWN);
    }
    return(BeatClassifications[type]);
}

/******************************************************
    SetBeatClass sets up a beat classifation for a
    given type.
******************************************************/

void AnnotationAlg::SetBeatClass(Int type, Int beatClass)
{
    BeatClassifications[type] = beatClass;
}

/******************************************************************************
    NewBeatType starts a new beat type by storing the new beat and its
    features as the next available beat type.
******************************************************************************/

Int AnnotationAlg::NewBeatType(Int* newBeat)
{
    Int i, onset, offset, isoLevel, beatBegin, beatEnd;
    Int mcType, amp;
    // Update count of beats since each template was matched.

    for (i = 0; i < TypeCount; ++i)
    {
        ++BeatsSinceLastMatch[i];
    }

    if (TypeCount < MAXTYPES)
    {
        for (i = 0; i < BEATLGTH; ++i)
        {
            BeatTemplates[TypeCount][i] = newBeat[i];
        }
        BeatCounts[TypeCount] = 1;
        BeatClassifications[TypeCount] = UNKNOWN;
        AnalyzeBeat(&BeatTemplates[TypeCount][0], &onset, &offset, &isoLevel,
            &beatBegin, &beatEnd, &amp);
        BeatWidths[TypeCount] = offset - onset;
        BeatCenters[TypeCount] = (offset + onset) / 2;
        BeatBegins[TypeCount] = beatBegin;
        BeatEnds[TypeCount] = beatEnd;
        BeatAmps[TypeCount] = amp;
        BeatsSinceLastMatch[TypeCount] = 0;
        ++TypeCount;
        return(TypeCount - 1);
    }

    // If we have used all the template space, replace the beat
    // that has occurred the fewest number of times.

    else
    {
        // Find the template with the fewest occurances,
        // that hasn't been matched in at least 500 beats.

        mcType = -1;
        if (mcType == -1)
        {
            mcType = 0;
            for (i = 1; i < MAXTYPES; ++i)
            {
                if (BeatCounts[i] < BeatCounts[mcType])
                {
                    mcType = i;
                }
                else if (BeatCounts[i] == BeatCounts[mcType])
                {
                    if (BeatsSinceLastMatch[i] > BeatsSinceLastMatch[mcType])
                    {
                        mcType = i;
                    }
                }
            }
        }
        // Adjust dominant beat monitor data.

        AdjustDomData(mcType, MAXTYPES);

        // Substitute this beat.

        for (i = 0; i < BEATLGTH; ++i)
        {
            BeatTemplates[mcType][i] = newBeat[i];
        }
        BeatCounts[mcType] = 1;
        BeatClassifications[mcType] = UNKNOWN;
        AnalyzeBeat(&BeatTemplates[mcType][0], &onset, &offset, &isoLevel,
            &beatBegin, &beatEnd, &amp);
        BeatWidths[mcType] = offset - onset;
        BeatCenters[mcType] = (offset + onset) / 2;
        BeatBegins[mcType] = beatBegin;
        BeatEnds[mcType] = beatEnd;
        BeatsSinceLastMatch[mcType] = 0;
        BeatAmps[mcType] = amp;
        return(mcType);
    }
}

/***************************************************************************
    BestMorphMatch tests a new beat against all available beat types and
    returns (via pointers) the existing type that best matches, the match
    metric for that type, and the shift used for that match.
***************************************************************************/

void AnnotationAlg::BestMorphMatch(Int* newBeat, Int* matchType, Double* matchIndex, Double* mi2, Int* shiftAdj)
{
    Int type, i, bestMatch, nextBest, minShift = 0, shift, temp;  //Aalizadeh added initialization
    Int bestShift2, nextShift2;
    Double bestDiff2, nextDiff2;
    Double beatDiff, minDiff = 0 , nextDiff = 10000;	//Aalizadeh added initialization
    if (TypeCount == 0)
    {
        *matchType = 0;
        *matchIndex = 1000;		// Make sure there is no match so a new beat is
        *shiftAdj = 0;			// created.
        return;
    }

    // Compare the new beat to all type beat
    // types that have been saved.

    for (type = 0; type < TypeCount; ++type)
    {
        beatDiff = CompareBeats(&BeatTemplates[type][0], newBeat, &shift);
        if (type == 0)
        {
            bestMatch = 0;
            minDiff = beatDiff;
            minShift = shift;
        }
        else if (beatDiff < minDiff)
        {
            nextBest = bestMatch;
            nextDiff = minDiff;
            bestMatch = type;
            minDiff = beatDiff;
            minShift = shift;
        }
        else if ((TypeCount > 1) && (type == 1))
        {
            nextBest = type;
            nextDiff = beatDiff;
        }
        else if (beatDiff < nextDiff)
        {
            nextBest = type;
            nextDiff = beatDiff;
        }
    }

    // If this beat was close to two different
    // templates, see if the templates which template
    // is the best match when no scaling is used.
    // Then check whether the two close types can be combined.

    if ((minDiff < MATCH_LIMIT) && (nextDiff < MATCH_LIMIT) && (TypeCount > 1))
    {
        // Compare without scaling.

        bestDiff2 = CompareBeats2(&BeatTemplates[bestMatch][0], newBeat, &bestShift2);
        nextDiff2 = CompareBeats2(&BeatTemplates[nextBest][0], newBeat, &nextShift2);
        if (nextDiff2 < bestDiff2)
        {
            temp = bestMatch;
            bestMatch = nextBest;
            nextBest = temp;
            temp = (Int)minDiff;
            minDiff = nextDiff;
            nextDiff = temp;
            minShift = nextShift2;
            *mi2 = bestDiff2;
        }
        else
        {
            *mi2 = nextDiff2;
        }
        beatDiff = CompareBeats(&BeatTemplates[bestMatch][0], &BeatTemplates[nextBest][0], &shift);
        if ((beatDiff < COMBINE_LIMIT) &&
             ((*mi2 < 1.0) || (!MinimumBeatVariation(nextBest))))
        {

            // Combine beats into bestMatch

            if (bestMatch < nextBest)
            {
                for (i = 0; i < BEATLGTH; ++i)
                {
                    if ((i + shift > 0) && (i + shift < BEATLGTH))
                    {
                        BeatTemplates[bestMatch][i] += BeatTemplates[nextBest][i + shift];
                        BeatTemplates[bestMatch][i] >>= 1;
                    }
                }

                if ((BeatClassifications[bestMatch] == NORMAL) || (BeatClassifications[nextBest] == NORMAL))
                {
                    BeatClassifications[bestMatch] = NORMAL;
                }
                else if ((BeatClassifications[bestMatch] == PVC) || (BeatClassifications[nextBest] == PVC))
                {
                    BeatClassifications[bestMatch] = PVC;
                }
                BeatCounts[bestMatch] += BeatCounts[nextBest];

                CombineDomData(nextBest, bestMatch);

                // Shift other templates over.

                for (type = nextBest; type < TypeCount - 1; ++type)
                {
                    BeatCopy(type + 1, type);
                }
            }
            // Otherwise combine beats it nextBest.

            else
            {
                for (i = 0; i < BEATLGTH; ++i)
                {
                    BeatTemplates[nextBest][i] += BeatTemplates[bestMatch][i];
                    BeatTemplates[nextBest][i] >>= 1;
                }

                if ((BeatClassifications[bestMatch] == NORMAL) || (BeatClassifications[nextBest] == NORMAL))
                {
                    BeatClassifications[nextBest] = NORMAL;
                }
                else if ((BeatClassifications[bestMatch] == PVC) || (BeatClassifications[nextBest] == PVC))
                {
                    BeatClassifications[nextBest] = PVC;
                }
                BeatCounts[nextBest] += BeatCounts[bestMatch];

                CombineDomData(bestMatch, nextBest);

                // Shift other templates over.

                for (type = bestMatch; type < TypeCount - 1; ++type)
                {
                    BeatCopy(type + 1, type);
                }

                bestMatch = nextBest;
            }
            --TypeCount;
            BeatClassifications[TypeCount] = UNKNOWN;
        }
    }
    *mi2 = CompareBeats2(&BeatTemplates[bestMatch][0], newBeat, &bestShift2);
    *matchType = bestMatch;
    *matchIndex = minDiff;
    *shiftAdj = minShift;
}

/***************************************************************************
    UpdateBeatType updates the beat template and features of a given beat type
    using a new beat.
***************************************************************************/

void AnnotationAlg::UpdateBeatType(Int matchType, Int* newBeat, Double mi2, Int shiftAdj)
{
    Int i, onset, offset, isoLevel, beatBegin, beatEnd;
    Int amp;

    // Update beats since templates were matched.

    for (i = 0; i < TypeCount; ++i)
    {
        if (i != matchType)
        {
            ++BeatsSinceLastMatch[i];
        }
        else
        {
            BeatsSinceLastMatch[i] = 0;
        }
    }

    // If this is only the second beat, average it with the existing
    // template.

    if (BeatCounts[matchType] == 1)
    {
        for (i = 0; i < BEATLGTH; ++i)
        {
            if ((i + shiftAdj >= 0) && (i + shiftAdj < BEATLGTH))
            {
                BeatTemplates[matchType][i] = (BeatTemplates[matchType][i] + newBeat[i + shiftAdj]) >> 1;
            }
        }
    }
    // Otherwise do a normal update.

    else
    {
        UpdateBeat(&BeatTemplates[matchType][0], newBeat, shiftAdj);
    }
    // Determine beat features for the new average beat.

    AnalyzeBeat(&BeatTemplates[matchType][0], &onset, &offset, &isoLevel, &beatBegin, &beatEnd, &amp);
    BeatWidths[matchType] = offset - onset;
    BeatCenters[matchType] = (offset + onset) / 2;
    BeatBegins[matchType] = beatBegin;
    BeatEnds[matchType] = beatEnd;
    BeatAmps[matchType] = amp;
    ++BeatCounts[matchType];

    for (i = MAXPREV - 1; i > 0; --i)
    {
        MIs[matchType][i] = MIs[matchType][i - 1];
    }
    MIs[matchType][0] = mi2;
}

/****************************************************************************
    GetDominantType returns the NORMAL beat type that has occurred most
    frequently.
****************************************************************************/

Int AnnotationAlg::GetDominantType(void)
{
    Int maxCount = 0, maxType = -1;
    Int type, totalCount;

    for (type = 0; type < MAXTYPES; ++type)
    {
        if ((BeatClassifications[type] == NORMAL) && (BeatCounts[type] > maxCount))
        {
            maxType = type;
            maxCount = BeatCounts[type];
        }
    }

    // If no normals are found and at least 300 beats have occurred, just use
    // the most frequently occurring beat.

    if (maxType == -1)
    {
        for (type = 0, totalCount = 0; type < TypeCount; ++type)
        {
            totalCount += BeatCounts[type];
        }
        if (totalCount > 300)
        {
            for (type = 0; type < TypeCount; ++type)
            {
                if (BeatCounts[type] > maxCount)
                {
                    maxType = type;
                    maxCount = BeatCounts[type];
                }
            }
        }
    }
    return(maxType);
}

/***********************************************************************
    ClearLastNewType removes the last new type that was initiated
************************************************************************/

void AnnotationAlg::ClearLastNewType(void)
{
    if (TypeCount != 0)
        --TypeCount;
}

/****************************************************************
    GetBeatBegin returns the offset from the R-wave for the
    beginning of the beat (P-wave onset if a P-wave is found).
*****************************************************************/

Int AnnotationAlg::GetBeatBegin(Int type)
{
    return(BeatBegins[type]);
}

/****************************************************************
    GetBeatEnd returns the offset from the R-wave for the end of
    a beat (T-wave offset).
*****************************************************************/

Int AnnotationAlg::GetBeatEnd(Int type)
{
    return(BeatEnds[type]);
}

Int AnnotationAlg::GetBeatAmp(Int type)
{
    return(BeatAmps[type]);
}

/************************************************************************
    DomCompare2 and DomCompare return similarity indexes between a given
    beat and the dominant normal type or a given type and the dominant
    normal type.
************************************************************************/

Double AnnotationAlg::DomCompare2(Int* newBeat, Int domType)
{
    Int shift;
    return(CompareBeats2(&BeatTemplates[domType][0], newBeat, &shift));
}

Double AnnotationAlg::DomCompare(Int newType, Int domType)
{
    Int shift;
    return(CompareBeats2(&BeatTemplates[domType][0], &BeatTemplates[newType][0], &shift));
}

/*************************************************************************
BeatCopy copies beat data from a source beat to a destination beat.
*************************************************************************/

void AnnotationAlg::BeatCopy(Int srcBeat, Int destBeat)
{
    Int i;

    // Copy template.

    for (i = 0; i < BEATLGTH; ++i)
    {
        BeatTemplates[destBeat][i] = BeatTemplates[srcBeat][i];
    }

    // Move feature information.

    BeatCounts[destBeat] = BeatCounts[srcBeat];
    BeatWidths[destBeat] = BeatWidths[srcBeat];
    BeatCenters[destBeat] = BeatCenters[srcBeat];
    for (i = 0; i < MAXPREV; ++i)
    {
        PostClass[destBeat][i] = PostClass[srcBeat][i];
        PCRhythm[destBeat][i] = PCRhythm[srcBeat][i];
    }

    BeatClassifications[destBeat] = BeatClassifications[srcBeat];
    BeatBegins[destBeat] = BeatBegins[srcBeat];
    BeatEnds[destBeat] = BeatBegins[srcBeat];
    BeatsSinceLastMatch[destBeat] = BeatsSinceLastMatch[srcBeat];
    BeatAmps[destBeat] = BeatAmps[srcBeat];

    // Adjust data in dominant beat monitor.

    AdjustDomData(srcBeat, destBeat);
}

/********************************************************************
    Minimum beat variation returns a 1 if the previous eight beats
    have all had similarity indexes less than 0.5.
*********************************************************************/

Int AnnotationAlg::MinimumBeatVariation(Int type)
{
    Int i;
    for (i = 0; i < MAXTYPES; ++i)
    {
        if (MIs[type][i] > 0.5)
        {
            i = MAXTYPES + 2;
        }
    }
    if (i == MAXTYPES)
    {
        return(1);
    }
    else
    {
        return(0);
    }
}

/**********************************************************************
    WideBeatVariation returns true if the average similarity index
    for a given beat type to its template is greater than WIDE_VAR_LIMIT.
***********************************************************************/

Int AnnotationAlg::WideBeatVariation(Int type)
{
    Int i, n;
    Double aveMI;

    n = BeatCounts[type];
    if (n > 8)
    {
        n = 8;
    }
    for (i = 0, aveMI = 0; i < n; ++i)
    {
        aveMI += MIs[type][i];
    }

    aveMI /= n;
    if (aveMI > WIDE_VAR_LIMIT)
    {
        return(1);
    }
    else
    {
        return(0);
    }
}

/*****************************************************************************
FILE:  NOISECHK.CPP
*******************************************************************************/

/************************************************************************
    GetNoiseEstimate() allows external access the present noise estimate.
    this function is only used for debugging.
*************************************************************************/

Int AnnotationAlg::GetNoiseEstimate()
{
    return(NoiseEstimate);
}

/***********************************************************************
    NoiseCheck() must be called for every sample of data.  The data is
    stored in a circular buffer to facilitate noise analysis.  When a
    beat is detected NoiseCheck() is passed the sample delay since the
    R-wave of the beat occurred (delay), the RR interval between this
    beat and the next most recent beat, the estimated offset from the
    R-wave to the beginning of the beat (beatBegin), and the estimated
    offset from the R-wave to the end of the beat.

    NoiseCheck() estimates the noise in the beat by the maximum and
    minimum signal values in either a window from the end of the
    previous beat to the beginning of the present beat, or a 250 ms
    window preceding the present beat, which ever is shorter.

    NoiseCheck() returns ratio of the signal variation in the window
    between beats to the length of the window between the beats.  If
    the heart rate is too high and the beat durations are too long,
    NoiseCheck() returns 0.

***********************************************************************/

Int AnnotationAlg::NoiseCheck(Int datum, Int delay, Int RR, Int beatBegin, Int beatEnd)
{
    Int ptr, i;
    Int ncStart, ncEnd, ncMax, ncMin;
    Double noiseIndex;

    NoiseBuffer[NBPtr] = datum;
    if (++NBPtr == NB_LENGTH)
    {
        NBPtr = 0;
    }

    // Check for noise in region that is 300 ms following
    // last R-wave and 250 ms preceding present R-wave.

    ncStart = delay + RR - beatEnd;	// Calculate offset to end of previous beat.
    ncEnd = delay + beatBegin;		// Calculate offset to beginning of this beat.
    if (ncStart > ncEnd + MS250)
    {
        ncStart = ncEnd + MS250;
    }

    // Estimate noise if delay indicates a beat has been detected,
    // the delay is not to long for the data buffer, and there is
    // some space between the end of the last beat and the beginning
    // of this beat.

    if ((delay != 0) && (ncStart < NB_LENGTH) && (ncStart > ncEnd))
    {
        ptr = NBPtr - ncStart;	// Find index to end of last beat in
        if (ptr < 0)					// the circular buffer.
        {
            ptr += NB_LENGTH;
        }

        // Find the maximum and minimum values in the
        // isoelectric region between beats

        ncMax = ncMin = NoiseBuffer[ptr];
        for (i = 0; i < ncStart - ncEnd; ++i)
        {
            if (NoiseBuffer[ptr] > ncMax)
            {
                ncMax = NoiseBuffer[ptr];
            }
            else if (NoiseBuffer[ptr] < ncMin)
            {
                ncMin = NoiseBuffer[ptr];
            }
            if (++ptr == NB_LENGTH)
            {
                ptr = 0;
            }
        }
        // The noise index is the ratio of the signal variation
        // over the isoelectric window length, scaled by 10.

        noiseIndex = (ncMax - ncMin);
        noiseIndex /= (ncStart - ncEnd);

        NoiseEstimate = (Int)(noiseIndex * 10);
    }
    else
    {
        NoiseEstimate = 0;
    }
    return(NoiseEstimate);
}


/*****************************************************************************
FILE:  CLASSIFY.CPP
*******************************************************************************/

/***************************************************************************
*  Classify() takes a beat buffer, the previous rr interval, and the present
*  noise level estimate and returns a beat classification of NORMAL, PVC, or
*  UNKNOWN.  The UNKNOWN classification is only returned.  The beat template
*  type that the beat has been matched to is returned through the pointer
*  *beatMatch for debugging display.  Passing anything other than 0 in init
*  resets the static variables used by Classify.
****************************************************************************/

Int AnnotationAlg::Classify(Int* newBeat, Int rr, Int noiseLevel, Int* beatMatch, Int* fidAdj, Int init, bool* pWaveFlag)
{
    Int rhythmClass, beatClass, i, beatWidth, blShift;
    //static Int morphType,runCount = 0;
    Double matchIndex, domIndex, mi2;
    Int shiftAdj;
    Int domType, domWidth, onset, offset, amp;
    Int beatBegin, beatEnd, tempClass;
    Int hfNoise, isoLevel;
    //static Int lastIsoLevel=0,lastRhythmClass = UNKNOWN, lastBeatWasNew = 0;

// If initializing...
    if (init)
    {
        ResetRhythmChk();
        ResetMatch();
        ResetPostClassify();
        ClasifyRunCount = 0;
        DomMonitor(0, 0, 0, 0, 1);
        return(0);
    }
    hfNoise = HFNoiseCheck(newBeat);	// Check for muscle noise.
    rhythmClass = RhythmChk(rr);			// Check the rhythm.

    // Estimate beat features.
    AnalyzeBeat(newBeat, &onset, &offset, &isoLevel, &beatBegin, &beatEnd, &amp);

    *pWaveFlag = pWaveDetection(newBeat, &onset, &beatBegin, &amp);

    blShift = abs(ClasifyLastIsoLevel - isoLevel);

    ClasifyLastIsoLevel = isoLevel;

    // Make isoelectric level 0.

    for (i = 0; i < BEATLGTH; ++i)
    {
        newBeat[i] -= isoLevel;
    }

    // If there was a significant baseline shift since
    // the last beat and the last beat was a new type,
    // delete the new type because it might have resulted
    // from a baseline shift.

    if ((blShift > BL_SHIFT_LIMIT) && (ClasifyLastBeatWasNew == 1) && (ClasifyLastRhythmClass == NORMAL) && (rhythmClass == NORMAL))
    {
        ClearLastNewType();
    }

    ClasifyLastBeatWasNew = 0;

    // Find the template that best matches this beat.

    BestMorphMatch(newBeat, &ClasifyMorphType, &matchIndex, &mi2, &shiftAdj);

    // Disregard noise if the match is good. (New)

    if (matchIndex < MATCH_NOISE_THRESHOLD)
    {
        hfNoise = noiseLevel = blShift = 0;
    }

    // Apply a stricter match limit to premature beats.

    if ((matchIndex < MATCH_LIMIT2) && (rhythmClass == PVC) &&
     MinimumBeatVariation(ClasifyMorphType) && (mi2 > PVC_MATCH_WITH_AMP_LIMIT))
    {
        ClasifyMorphType = NewBeatType(newBeat);
        ClasifyLastBeatWasNew = 1;
    }

    // Match if within standard match limits.

    else if ((matchIndex < MATCH_LIMIT2) && (mi2 <= MATCH_WITH_AMP_LIMIT))
    {
        UpdateBeatType(ClasifyMorphType, newBeat, mi2, shiftAdj);
    }
    // If the beat isn't noisy but doesn't match, start a new beat.

    else if ((blShift < BL_SHIFT_LIMIT) && (noiseLevel < NEW_TYPE_NOISE_THRESHOLD)
        && (hfNoise < NEW_TYPE_HF_NOISE_LIMIT))
    {
        ClasifyMorphType = NewBeatType(newBeat);
        ClasifyLastBeatWasNew = 1;
    }

    // Even if it is a noisy, start new beat if it was an irregular beat.

    else if ((ClasifyLastRhythmClass != NORMAL) || (rhythmClass != NORMAL))
    {
        ClasifyMorphType = NewBeatType(newBeat);
        ClasifyLastBeatWasNew = 1;
    }

    // If its noisy and regular, don't waste space starting a new beat.

    else
    {
        ClasifyMorphType = MAXTYPES;
    }

    // Update recent rr and type arrays.

    for (i = 7; i > 0; --i)
    {
        RecentRRs[i] = RecentRRs[i - 1];
        RecentTypes[i] = RecentTypes[i - 1];
    }
    RecentRRs[0] = rr;
    RecentTypes[0] = ClasifyMorphType;

    ClasifyLastRhythmClass = rhythmClass;
    ClasifyLastIsoLevel = isoLevel;

    // Fetch beat features needed for classification.
    // Get features from average beat if it matched.

    if (ClasifyMorphType != MAXTYPES)
    {
        beatClass = GetBeatClass(ClasifyMorphType);
        beatWidth = GetBeatWidth(ClasifyMorphType);
        *fidAdj = GetBeatCenter(ClasifyMorphType) - FIDMARK;

        // If the width seems large and there have only been a few
        // beats of this type, use the actual beat for width
        // estimate.

        if ((beatWidth > offset - onset) && (GetBeatTypeCount(ClasifyMorphType) <= 4))
        {
            beatWidth = offset - onset;
            *fidAdj = ((offset + onset) / 2) - FIDMARK;
        }
    }

    // If this beat didn't match get beat features directly
    // from this beat.

    else
    {
        beatWidth = offset - onset;
        beatClass = UNKNOWN;
        *fidAdj = ((offset + onset) / 2) - FIDMARK;
    }

    // Fetch dominant type beat features.

    DomType = domType = DomMonitor(ClasifyMorphType, rhythmClass, beatWidth, rr, 0);
    domWidth = GetBeatWidth(domType);

    // Compare the beat type, or actual beat to the dominant beat.

    if ((ClasifyMorphType != domType) && (ClasifyMorphType != 8))
    {
        domIndex = DomCompare(ClasifyMorphType, domType);
    }
    else if (ClasifyMorphType == 8)
    {
        domIndex = DomCompare2(newBeat, domType);
    }
    else
    {
        domIndex = matchIndex;
    }

    // Update post classificaton of the previous beat.

    PostClassify(RecentTypes, domType, RecentRRs, beatWidth, domIndex, rhythmClass);

    // Classify regardless of how the morphology
    // was previously classified.

    tempClass = TempClass(rhythmClass, ClasifyMorphType, beatWidth, domWidth,
        domType, hfNoise, noiseLevel, blShift, domIndex);

    // If this morphology has not been classified yet, attempt to classify
    // it.

    if ((beatClass == UNKNOWN) && (ClasifyMorphType < MAXTYPES))
    {

        // Classify as normal if there are 6 in a row
        // or at least two in a row that meet rhythm
        // rules for normal.

        ClasifyRunCount = GetRunCount();

        // Classify a morphology as NORMAL if it is not too wide, and there
        // are three in a row.  The width criterion prevents ventricular beats
        // from being classified as normal during VTACH (MIT/BIH 205).

        if ((ClasifyRunCount >= 3) && (domType != -1) && (beatWidth < domWidth + BEAT_MS20))
        {
            SetBeatClass(ClasifyMorphType, NORMAL);
        }

        // If there is no dominant type established yet, classify any type
        // with six in a row as NORMAL.

        else if ((ClasifyRunCount >= 6) && (domType == -1))
        {
            SetBeatClass(ClasifyMorphType, NORMAL);
        }

        // During bigeminy, classify the premature beats as ventricular if
        // they are not too narrow.

        else if (IsBigeminy() == 1)
        {
            if ((rhythmClass == PVC) && (beatWidth > BEAT_MS100))
            {
                SetBeatClass(ClasifyMorphType, PVC);
            }
            else if (rhythmClass == NORMAL)
            {
                SetBeatClass(ClasifyMorphType, NORMAL);
            }
        }
    }

    // Save morphology type of this beat for next classification.

    *beatMatch = ClasifyMorphType;

    beatClass = GetBeatClass(ClasifyMorphType);

    // If the morphology has been previously classified.
    // use that classification.
    //	return(rhythmClass) ;

    if (beatClass != UNKNOWN)
    {
        return(beatClass);
    }
    if (CheckPostClass(ClasifyMorphType) == PVC)
    {
        return(PVC);
    }


    // Otherwise use the temporary classification.

    return(tempClass);
}

/**************************************************************************
*  HFNoiseCheck() gauges the high frequency (muscle noise) present in the
*  beat template.  The high frequency noise level is estimated by highpass
*  filtering the beat (y[n] = x[n] - 2*x[n-1] + x[n-2]), averaging the
*  highpass filtered signal over five samples, and finding the maximum of
*  this averaged highpass filtered signal.  The high frequency noise metric
*  is then taken to be the ratio of the maximum averaged highpassed signal
*  to the QRS amplitude.
**************************************************************************/

Int AnnotationAlg::HFNoiseCheck(Int* beat)
{
    Int maxNoiseAve = 0, i;
    Int sum = 0, aveBuff[AVELENGTH], avePtr = 0;
    Int qrsMax = 0, qrsMin = 0;

    // Determine the QRS amplitude.

    for (i = FIDMARK - BEAT_MS70; i < FIDMARK + BEAT_MS80; ++i)
    {
        if (beat[i] > qrsMax)
        {
            qrsMax = beat[i];
        }
        else if (beat[i] < qrsMin)
        {
            qrsMin = beat[i];
        }
    }
    for (i = 0; i < AVELENGTH; ++i)
    {
        aveBuff[i] = 0;
    }
    for (i = FIDMARK - BEAT_MS280; i < FIDMARK + BEAT_MS280; ++i)
    {
        sum -= aveBuff[avePtr];
        aveBuff[avePtr] = abs(beat[i] - (beat[i - BEAT_MS10] << 1) + beat[i - 2 * BEAT_MS10]);
        sum += aveBuff[avePtr];
        if (++avePtr == AVELENGTH)
        {
            avePtr = 0;
        }
        if ((i < (FIDMARK - BEAT_MS50)) || (i > (FIDMARK + BEAT_MS110)))
        {
            if (sum > maxNoiseAve)
            {
                maxNoiseAve = sum;
            }
        }
    }
    if ((qrsMax - qrsMin) >= 4)
    {
        return((maxNoiseAve * (50 / AVELENGTH)) / ((qrsMax - qrsMin) >> 2));
    }
    else
    {
        return(0);
    }
}

/************************************************************************
*  TempClass() classifies beats based on their beat features, relative
*  to the features of the dominant beat and the present noise level.
*************************************************************************/

Int AnnotationAlg::TempClass(Int rhythmClass, Int morphType, Int beatWidth, Int domWidth, Int domType, Int hfNoise, Int noiseLevel, Int blShift, Double domIndex)
{
    // Rule 1:  If no dominant type has been detected classify all
    // beats as UNKNOWN.

    if (domType < 0)
    {
        return(UNKNOWN);
    }
    // Rule 2:  If the dominant rhythm is normal, the dominant
    // beat type doesn't vary much, this beat is premature
    // and looks sufficiently different than the dominant beat
    // classify as PVC.

    if (MinimumBeatVariation(domType) && (rhythmClass == PVC) && (domIndex > R2_DI_THRESHOLD) && (GetDomRhythm() == 1))
    {
        return(PVC);
    }
    // Rule 3:  If the beat is sufficiently narrow, classify as normal.

    if (beatWidth < R3_WIDTH_THRESHOLD)
    {
        return(NORMAL);
    }
    // Rule 5:  If the beat cannot be matched to any previously
    // detected morphology and it is not premature, consider it normal
    // (probably noisy).

    if ((morphType == MAXTYPES) && (rhythmClass != PVC)) // == UNKNOWN
    {
        return(NORMAL);
    }
    // Rule 6:  If the maximum number of beat types have been stored,
    // this beat is not regular or premature and only one
    // beat of this morphology has been seen, call it normal (probably
    // noisy).

    if ((GetTypesCount() == MAXTYPES) && (GetBeatTypeCount(morphType) == 1) && (rhythmClass == UNKNOWN))
    {
        return(NORMAL);
    }
    // Rule 7:  If this beat looks like the dominant beat and the
    // rhythm is regular, call it normal.

    if ((domIndex < R7_DI_THRESHOLD) && (rhythmClass == NORMAL))
    {
        return(NORMAL);
    }
    // Rule 8:  If post classification rhythm is normal for this
    // type and its shape is close to the dominant shape, classify
    // as normal.

    if ((domIndex < R8_DI_THRESHOLD) && (CheckPCRhythm(morphType) == NORMAL))
    {
        return(NORMAL);
    }
    // Rule 9:  If the beat is not premature, it looks similar to the dominant
    // beat type, and the dominant beat type is variable (noisy), classify as
    // normal.

    if ((domIndex < R9_DI_THRESHOLD) && (rhythmClass != PVC) && WideBeatVariation(domType))
    {
        return(NORMAL);
    }
    // Rule 10:  If this beat is significantly different from the dominant beat
    // there have previously been matching beats, the post rhythm classification
    // of this type is PVC, and the dominant rhythm is regular, classify as PVC.

    if ((domIndex > R10_DI_THRESHOLD)
        && (GetBeatTypeCount(morphType) >= R10_BC_LIM) &&
        (CheckPCRhythm(morphType) == PVC) && (GetDomRhythm() == 1))
    {
        return(PVC);
    }
    // Rule 11: if the beat is wide, wider than the dominant beat, doesn't
    // appear to be noisy, and matches a previous type, classify it as
    // a PVC.

    if ((beatWidth >= R11_MIN_WIDTH) &&
        (((beatWidth - domWidth >= R11_WIDTH_DIFF1) &&(domWidth < R11_WIDTH_BREAK)) ||
        (beatWidth - domWidth >= R11_WIDTH_DIFF2)) &&
        (hfNoise < R11_HF_THRESHOLD) && (noiseLevel < R11_MA_THRESHOLD) && (blShift < BL_SHIFT_LIMIT) &&
        (morphType < MAXTYPES) && (GetBeatTypeCount(morphType) > R11_BC_LIM))	// Rev 1.1
    {
        return(PVC);
    }
    // Rule 12:  If the dominant rhythm is regular and this beat is premature
    // then classify as PVC.

    if ((rhythmClass == PVC) && (GetDomRhythm() == 1))
    {
        return(PVC);
    }
    // Rule 14:  If the beat is regular and the dominant rhythm is regular
    // call the beat normal.

    if ((rhythmClass == NORMAL) && (GetDomRhythm() == 1))
    {
        return(NORMAL);
    }
    // By this point, we know that rhythm will not help us, so we
    // have to classify based on width and similarity to the dominant
    // beat type.

    // Rule 15: If the beat is wider than normal, wide on an
    // absolute scale, and significantly different from the
    // dominant beat, call it a PVC.

    if ((beatWidth > domWidth) && (domIndex > R15_DI_THRESHOLD) &&
        (beatWidth >= R15_WIDTH_THRESHOLD))
    {
        return(PVC);
    }
    // Rule 16:  If the beat is sufficiently narrow, call it normal.

    if (beatWidth < R16_WIDTH_THRESHOLD)
    {
        return(NORMAL);
    }
    // Rule 17:  If the beat isn't much wider than the dominant beat
    // call it normal.

    if (beatWidth < domWidth + R17_WIDTH_DELTA)
    {
        return(NORMAL);
    }
    // If the beat is noisy but reasonably close to dominant,
    // call it normal.

    // Rule 18:  If the beat is similar to the dominant beat, call it normal.

    if (domIndex < R18_DI_THRESHOLD)
    {
        return(NORMAL);
    }
    // If it's noisy don't trust the width.

    // Rule 19:  If the beat is noisy, we can't trust our width estimate
    // and we have no useful rhythm information, so guess normal.
    if (hfNoise > R19_HF_THRESHOLD)
    {
        return(NORMAL);
    }
    // Rule 20:  By this point, we have no rhythm information, the beat
    // isn't particularly narrow, the beat isn't particulary similar to
    // the dominant beat, so guess a PVC.

    return(PVC);

}

/****************************************************************************
*  DomMonitor, monitors which beat morphology is considered to be dominant.
*  The dominant morphology is the beat morphology that has been most frequently
*  classified as normal over the course of the last 120 beats.  The dominant
*  beat rhythm is classified as regular if at least 3/4 of the dominant beats
*  have been classified as regular.
*******************************************************************************/

Int AnnotationAlg::DomMonitor(Int morphType, Int rhythmClass, Int beatWidth, Int rr, Int reset)
{
    //static Int brIndex = 0 ;
    Int i, oldType, runCount, dom, max;

    // Fetch the type of the beat before the last beat.

    i = DomMonBrIndex - 2;
    if (i < 0)
    {
        i += DM_BUFFER_LENGTH;
    }
    oldType = DMBeatTypes[i];

    // If reset flag is set, reset beat type counts and
    // beat information buffers.

    if (reset != 0)
    {
        for (i = 0; i < DM_BUFFER_LENGTH; ++i)
        {
            DMBeatTypes[i] = -1;
            DMBeatClasses[i] = 0;
        }

        for (i = 0; i < 8; ++i)
        {
            DMNormCounts[i] = 0;
            DMBeatCounts[i] = 0;
        }
        DMIrregCount = 0;
        return(0);
    }

    // Once we have wrapped around, subtract old beat types from
    // the beat counts.

    if ((DMBeatTypes[DomMonBrIndex] != -1) && (DMBeatTypes[DomMonBrIndex] != MAXTYPES))
    {
        --DMBeatCounts[DMBeatTypes[DomMonBrIndex]];
        DMNormCounts[DMBeatTypes[DomMonBrIndex]] -= DMBeatClasses[DomMonBrIndex];
        if (DMBeatRhythms[DomMonBrIndex] == UNKNOWN)
        {
            --DMIrregCount;
        }
    }

    // If this is a morphology that has been detected before, decide
    // (for the purposes of selecting the dominant normal beattype)
    // whether it is normal or not and update the approporiate counts.

    if (morphType != 8)
    {

        // Update the buffers of previous beats and increment the
        // count for this beat type.

        DMBeatTypes[DomMonBrIndex] = morphType;
        ++DMBeatCounts[morphType];
        DMBeatRhythms[DomMonBrIndex] = rhythmClass;

        // If the rhythm appears regular, update the regular rhythm
        // count.

        if (rhythmClass == UNKNOWN)
        {
            ++DMIrregCount;
        }
        // Check to see how many beats of this type have occurred in
        // a row (stop counting at six).

        i = DomMonBrIndex - 1;
        if (i < 0)
        {
            i += DM_BUFFER_LENGTH;
        }
        for (runCount = 0; (DMBeatTypes[i] == morphType) && (runCount < 6); ++runCount)
        {
            if (--i < 0)
            {
                i += DM_BUFFER_LENGTH;
            }
        }

        // If the rhythm is regular, the beat width is less than 130 ms, and
        // there have been at least two in a row, consider the beat to be
        // normal.

        if ((rhythmClass == NORMAL) && (beatWidth < BEAT_MS130) && (runCount >= 1))
        {
            DMBeatClasses[DomMonBrIndex] = 1;
            ++DMNormCounts[morphType];
        }

        // If the last beat was within the normal P-R interval for this beat,
        // and the one before that was this beat type, assume the last beat
        // was noise and this beat is normal.

        else if (rr < ((FIDMARK - GetBeatBegin(morphType)) * SAMPLE_RATE / BEAT_SAMPLE_RATE)
            && (oldType == morphType))
        {
            DMBeatClasses[DomMonBrIndex] = 1;
            ++DMNormCounts[morphType];
        }

        // Otherwise assume that this is not a normal beat.

        else
        {
            DMBeatClasses[DomMonBrIndex] = 0;
        }
    }

    // If the beat does not match any of the beat types, store
    // an indication that the beat does not match.

    else
    {
        DMBeatClasses[DomMonBrIndex] = 0;
        DMBeatTypes[DomMonBrIndex] = -1;
    }

    // Increment the index to the beginning of the circular buffers.

    if (++DomMonBrIndex == DM_BUFFER_LENGTH)
    {
        DomMonBrIndex = 0;
    }

    // Determine which beat type has the most beats that seem
    // normal.

    dom = 0;
    for (i = 1; i < 8; ++i)
    {
        if (DMNormCounts[i] > DMNormCounts[dom])
        {
            dom = i;
        }
    }
    max = 0;
    for (i = 1; i < 8; ++i)
    {
        if (DMBeatCounts[i] > DMBeatCounts[max])
        {
            max = i;
        }
    }

    // If there are no normal looking beats, fall back on which beat
    // has occurred most frequently since classification began.

    if ((DMNormCounts[dom] == 0) || (DMBeatCounts[max] / DMBeatCounts[dom] >= 2))			// == 0
    {
        dom = GetDominantType();
    }

    // If at least half of the most frequently occuring normal
    // type do not seem normal, fall back on choosing the most frequently
    // occurring type since classification began.

    else if (DMBeatCounts[dom] / DMNormCounts[dom] >= 2)
    {
        dom = GetDominantType();
    }

    // If there is any beat type that has been classfied as normal,
    // but at least 10 don't seem normal, reclassify it to UNKNOWN.

    for (i = 0; i < 8; ++i)
    {
        if ((DMBeatCounts[i] > 10) && (DMNormCounts[i] == 0) && (i != dom)
        && (GetBeatClass(i) == NORMAL))
        {
            SetBeatClass(i, UNKNOWN);
        }
    }

    // Save the dominant type in a global variable so that it is
    // accessable for debugging.

    NewDom = dom;
    return(dom);
}

Int AnnotationAlg::GetNewDominantType(void)
{
    return(NewDom);
}

Int AnnotationAlg::GetDomRhythm(void)
{
    if (DMIrregCount > IRREG_RR_LIMIT)
    {
        return(0);
    }
    else
    {
        return(1);
    }
}

void AnnotationAlg::AdjustDomData(Int oldType, Int newType)
{
    Int i;

    for (i = 0; i < DM_BUFFER_LENGTH; ++i)
    {
        if (DMBeatTypes[i] == oldType)
        {
            DMBeatTypes[i] = newType;
        }
    }

    if (newType != MAXTYPES)
    {
        DMNormCounts[newType] = DMNormCounts[oldType];
        DMBeatCounts[newType] = DMBeatCounts[oldType];
    }

    DMNormCounts[oldType] = DMBeatCounts[oldType] = 0;

}

void AnnotationAlg::CombineDomData(Int oldType, Int newType)
{
    Int i;
    for (i = 0; i < DM_BUFFER_LENGTH; ++i)
    {
        if (DMBeatTypes[i] == oldType)
        {
            DMBeatTypes[i] = newType;
        }
    }
    if (newType != MAXTYPES)
    {
        DMNormCounts[newType] += DMNormCounts[oldType];
        DMBeatCounts[newType] += DMBeatCounts[oldType];
    }

    DMNormCounts[oldType] = DMBeatCounts[oldType] = 0;

}

/***********************************************************************
    GetRunCount() checks how many of the present beat type have occurred
    in a row.
***********************************************************************/

Int AnnotationAlg::GetRunCount(void)
{
    Int i;
    for (i = 1; (i < 8) && (RecentTypes[0] == RecentTypes[i]); ++i);
    return(i);
}

/*****************************************************************************
FILE:  POSTCLAS.CPP
*******************************************************************************/

/**********************************************************************
 Resets post classifications for beats.
**********************************************************************/

void AnnotationAlg::ResetPostClassify()
{
    Int i, j;
    for (i = 0; i < MAXTYPES; ++i)
    {
        for (j = 0; j < 8; ++j)
        {
            PostClass[i][j] = 0;
            PCRhythm[i][j] = 0;
        }
    }
    PCInitCount = 0;
}

/***********************************************************************
    Classify the previous beat type and rhythm type based on this beat
    and the preceding beat.  This classifier is more sensitive
    to detecting premature beats followed by compensitory pauses.
************************************************************************/

void AnnotationAlg::PostClassify(Int* recentTypes, Int domType, Int* recentRRs, Int width, Double mi2, Int rhythmClass)
{
    //static Int lastRC, lastWidth;
    //static Double lastMI2;
    Int i, regCount, pvcCount, normRR;
    Double mi3;

    // If the preceeding and following beats are the same type,
    // they are generally regular, and reasonably close in shape
    // to the dominant type, consider them to be dominant.

    if ((recentTypes[0] == recentTypes[2]) && (recentTypes[0] != domType)
        && (recentTypes[0] != recentTypes[1]))
    {
        mi3 = DomCompare(recentTypes[0], domType);
        for (i = regCount = 0; i < 8; ++i)
        {
            if (PCRhythm[recentTypes[0]][i] == NORMAL)
            {
                ++regCount;
            }
        }
        if ((mi3 < 2.0) && (regCount > 6))
        {
            domType = recentTypes[0];
        }
    }

    // Don't do anything until four beats have gone by.

    if (PCInitCount < 3)
    {
        ++PCInitCount;
        PostClasifyLastWidth = width;
        PostClasifyLastMI2 = 0;
        PostClasifyLastRC = 0;
        return;
    }

    if (recentTypes[1] < MAXTYPES)
    {

        // Find first NN interval.
        for (i = 2; (i < 7) && (recentTypes[i] != recentTypes[i + 1]); ++i);
        if (i == 7)
        {
            normRR = 0;
        }
        else
        {
            normRR = recentRRs[i];
        }

        // Shift the previous beat classifications to make room for the
        // new classification.
        for (i = pvcCount = 0; i < 8; ++i)
        {
            if (PostClass[recentTypes[1]][i] == PVC)
            {
                ++pvcCount;
            }
        }

        for (i = 7; i > 0; --i)
        {
            PostClass[recentTypes[1]][i] = PostClass[recentTypes[1]][i - 1];
            PCRhythm[recentTypes[1]][i] = PCRhythm[recentTypes[1]][i - 1];
        }

        // If the beat is premature followed by a compensitory pause and the
        // previous and following beats are normal, post classify as
        // a PVC.
        // && (PostClasifyLastMI2 > 3)
        if(((normRR-(normRR>>3)) >= recentRRs[1]) && ((recentRRs[0]-(recentRRs[0]>>3)) >= normRR)// && (lastMI2 > 3)
            && (recentTypes[0] == domType) && (recentTypes[2] == domType)
                && (recentTypes[1] != domType))
        {
            PostClass[recentTypes[1]][0] = PVC;
        }

        // If previous two were classified as PVCs, and this is at least slightly
        // premature, classify as a PVC.

        else if(((normRR-(normRR>>4)) > recentRRs[1]) && ((normRR+(normRR>>4)) < recentRRs[0]) &&
            (((PostClass[recentTypes[1]][1] == PVC) && (PostClass[recentTypes[1]][2] == PVC)) ||
                (pvcCount >= 6) ) &&
            (recentTypes[0] == domType) && (recentTypes[2] == domType) && (recentTypes[1] != domType))
        {
            PostClass[recentTypes[1]][0] = PVC;
        }

        // If the previous and following beats are the dominant beat type,
        // and this beat is significantly different from the dominant,
        // call it a PVC.

        else if ((recentTypes[0] == domType) && (recentTypes[2] == domType) && (PostClasifyLastMI2 > 2.5))
        {
            PostClass[recentTypes[1]][0] = PVC;
        }
        // Otherwise post classify this beat as UNKNOWN.

        else
        {
            PostClass[recentTypes[1]][0] = UNKNOWN;
        }
        // If the beat is premature followed by a compensitory pause, post
        // classify the rhythm as PVC.

        if (((normRR - (normRR >> 3)) > recentRRs[1]) && ((recentRRs[0] - (recentRRs[0] >> 3)) > normRR))
        {
            PCRhythm[recentTypes[1]][0] = PVC;
        }
        // Otherwise, post classify the rhythm as the same as the
        // regular rhythm classification.

        else
        {
            PCRhythm[recentTypes[1]][0] = PostClasifyLastRC;
        }
    }

    PostClasifyLastWidth = width;
    PostClasifyLastMI2 = mi2;
    PostClasifyLastRC = rhythmClass;
}

/*************************************************************************
    CheckPostClass checks to see if three of the last four or six of the
    last eight of a given beat type have been post classified as PVC.
*************************************************************************/

Int AnnotationAlg::CheckPostClass(Int type)
{
    Int i, pvcs4 = 0, pvcs8;

    if (type == MAXTYPES)
    {
        return(UNKNOWN);
    }

    for (i = 0; i < 4; ++i)
    {
        if (PostClass[type][i] == PVC)
        {
            ++pvcs4;
        }
    }
    for (pvcs8 = pvcs4; i < 8; ++i)
    {
        if (PostClass[type][i] == PVC)
        {
            ++pvcs8;
        }
    }
    if ((pvcs4 >= 3) || (pvcs8 >= 6))
    {
        return(PVC);
    }
    else
    {
        return(UNKNOWN);
    }
}

/****************************************************************************
    Check classification of previous beats' rhythms based on post beat
    classification.  If 7 of 8 previous beats were classified as NORMAL
    (regular) classify the beat type as NORMAL (regular).
    Call it a PVC if 2 of the last 8 were regular.
****************************************************************************/

Int AnnotationAlg::CheckPCRhythm(Int type)
{
    Int i, normCount, n;
    if (type == MAXTYPES)
    {
        return(UNKNOWN);
    }

    if (GetBeatTypeCount(type) < 9)
    {
        n = GetBeatTypeCount(type) - 1;
    }
    else
    {
        n = 8;
    }
    for (i = normCount = 0; i < n; ++i)
    {
        if (PCRhythm[type][i] == NORMAL)
        {
            ++normCount;
        }
    }
    if (normCount >= 7)
    {
        return(NORMAL);
    }
    if(((normCount == 0) && (n < 4)) ||
        ((normCount <= 1) && (n >= 4) && (n < 7)) ||
        ((normCount <= 2) && (n >= 7)))
    {
        return(PVC);
    }

    return(UNKNOWN);
}

/*****************************************************************************
FILE:  BDAC.CPP
*******************************************************************************/

/******************************************************************************
    ResetBDAC() resets static variables required for beat detection and
    classification.
*******************************************************************************/

void AnnotationAlg::ResetBDAC(void)
{
    NBPtr = 0;								//Aalizadeh From NOISECHK.CPP		>> (IMPORTANT) necessary , Global variable in NOISECHK.CPP
    ClasifyLastIsoLevel = 0;				//Aalizadeh From CLASSIFY.CPP		>> (IMPORTANT) necessary , static variable in Classify()
    ClasifyLastRhythmClass = UNKNOWN;		//Aalizadeh From CLASSIFY.CPP		>> (IMPORTANT) necessary , static variable in Classify()
    ClasifyLastBeatWasNew = 0;				//Aalizadeh From CLASSIFY.CPP		>> (IMPORTANT) necessary , static variable in Classify()
    DomMonBrIndex = 0;						//Aalizadeh From CLASSIFY.CPP       >> (IMPORTANT) necessary , static variable in DomMonitor()
    ECGBufferIndex = 0;						//Aalizadeh From BDAC.CPP			>> (IMPORTANT) necessary , Global variable in BDAC.CPP

    Int dummy = 0;  //Aalizadeh add initial value
    bool dummy2 = false;  //Aalizadeh
    RRCount = 0;
    Classify(BeatBuffer, 0, 0, &dummy, &dummy, 1, &dummy2);
    InitBeatFlag = 1;
    BeatQueCount = 0;	// Flush the beat que.
    notchFiltBdac(0, 1);
}

/*****************************************************************************
Syntax:
    int BeatDetectAndClassify(int ecgSample, int *beatType, *beatMatch) ;

Description:
    BeatDetectAndClassify() implements a beat detector and classifier.
    ECG samples are passed into BeatDetectAndClassify() one sample at a
    time.  BeatDetectAndClassify has been designed for a sample rate of
    200 Hz.  When a beat has been detected and classified the detection
    delay is returned and the beat classification is returned through the
    pointer *beatType.  For use in debugging, the number of the template
   that the beat was matched to is returned in via *beatMatch.

Returns
    BeatDetectAndClassify() returns 0 if no new beat has been detected and
    classified.  If a beat has been classified, BeatDetectAndClassify returns
    the number of samples since the approximate location of the R-wave.

****************************************************************************/

Int AnnotationAlg::BeatDetectAndClassify(Int ecgSample, Int* beatType, Int* beatMatch, Int detectDelay2 ,bool* pWaveFlag)
{
    Int detectDelay, rr=0, i, j ;//Aalizadeh add initial value
    Int noiseEst = 0, beatBegin = 0, beatEnd = 0;//Aalizadeh add initial value
    Int domType;
    Int fidAdj;
    Int tempBeat[(SAMPLE_RATE / BEAT_SAMPLE_RATE) * BEATLGTH];

    // Store new sample in the circular buffer.
    Int ecgSample2 = ecgSample;
    ecgSample = notchFiltBdac(ecgSample, 0);
    ECGBuffer[ECGBufferIndex] = ecgSample;
    if (++ECGBufferIndex == ECG_BUFFER_LENGTH)
    {
        ECGBufferIndex = 0;
    }

    // Increment RRInterval count.

    ++RRCount;

    // Increment detection delays for any beats in the que.

    for (i = 0; i < BeatQueCount; ++i)
    {
        ++BeatQue[i];
    }

    // Run the sample through the QRS detector.

    detectDelay = detectDelay2;
    if (detectDelay != 0)
    {
        BeatQue[BeatQueCount] = detectDelay;
        ++BeatQueCount;
    }

    // Return if no beat is ready for classification.

    if ((BeatQue[0] < (BEATLGTH - FIDMARK) * (SAMPLE_RATE / BEAT_SAMPLE_RATE))
        || (BeatQueCount == 0))
    {
        NoiseCheck(ecgSample, 0, rr, beatBegin, beatEnd);	// Update noise check buffer
        return 0;
    }

    // Otherwise classify the beat at the head of the que.

    rr = RRCount - BeatQue[0];	// Calculate the R-to-R interval
    detectDelay = RRCount = BeatQue[0];

    // Estimate low frequency noise in the beat.
    // Might want to move this into classify().

    domType = GetDominantType();
    if (domType == -1)
    {
        beatBegin = MS250;
        beatEnd = MS300;
    }
    else
    {
        beatBegin = (SAMPLE_RATE / BEAT_SAMPLE_RATE) * (FIDMARK - GetBeatBegin(domType));
        beatEnd = (SAMPLE_RATE / BEAT_SAMPLE_RATE) * (GetBeatEnd(domType) - FIDMARK);
    }
    noiseEst = NoiseCheck(ecgSample, detectDelay, rr, beatBegin, beatEnd);

    // Copy the beat from the circular buffer to the beat buffer
    // and reduce the sample rate by averageing pairs of data
    // points.

    j = ECGBufferIndex - detectDelay - (SAMPLE_RATE / BEAT_SAMPLE_RATE) * FIDMARK;
    if (j < 0)
    {
        j += ECG_BUFFER_LENGTH;
    }

    for (i = 0; i < (SAMPLE_RATE / BEAT_SAMPLE_RATE) * BEATLGTH; ++i)
    {
        tempBeat[i] = ECGBuffer[j];
        if (++j == ECG_BUFFER_LENGTH)
        {
            j = 0;
        }
    }

    DownSampleBeat(BeatBuffer, tempBeat);

    // Update the QUE.

    for (i = 0; i < BeatQueCount - 1; ++i)
    {
        BeatQue[i] = BeatQue[i + 1];
    }
    --BeatQueCount;


    // Skip the first beat.

    if (InitBeatFlag)
    {
        InitBeatFlag = 0;
        *beatType = 13;
        *beatMatch = 0;
        fidAdj = 0;
    }

    // Classify all other beats.

    else
    {
        *beatType = Classify(BeatBuffer, rr, noiseEst, beatMatch, &fidAdj, 0, pWaveFlag);
        fidAdj *= SAMPLE_RATE / BEAT_SAMPLE_RATE;
    }

    // Ignore detection if the classifier decides that this
    // was the trailing edge of a PVC.

    if (*beatType == 100)
    {
        RRCount += rr;
        return(0);
    }

    // Limit the fiducial mark adjustment in case of problems with
    // beat onset and offset estimation.

    if (fidAdj > MS80)
    {
        fidAdj = MS80;
    }
    else if (fidAdj < -MS80)
    {
        fidAdj = -MS80;
    }

    return(detectDelay /*- fidAdj*/);
}

void AnnotationAlg::DownSampleBeat(Int* beatOut, Int* beatIn)
{
    Int i;
    for (i = 0; i < BEATLGTH; ++i)
    {
        beatOut[i] = (beatIn[i << 1] + beatIn[(i << 1) + 1]) >> 1;
    }
}

Int AnnotationAlg::notchFiltBdac(Int x, Int init)
{
    if(init)
    {
        for(Int i = 0; i < 2; i++)
        {
            xNotchBdac[i] = 0;
            yNotchBdac[i] = 0;
        }
    }

    // 200 Hz - Aalizadeh
    // MATLAB: W0 = 50/(200/2); Q = 10; BW = W0/Q; [num,den] = iirnotch(W0, BW); => *10000 => round => sum(num) == sum(den)
    const Int num[3] = {9270 , 0 , 9270};
    const Int den[3] = {9999 , 0 , 8541};

    Float y = 0 ;

    y = (Float)x * num[0];
    y += xNotchBdac[0] * num[1];
    y += xNotchBdac[1] * num[2];

    y -= yNotchBdac[0] * den[1];
    y -= yNotchBdac[1] * den[2];

    y = (Int)round(y/den[0]);

    //update xNotch, yNotch
    xNotchBdac[1] = xNotchBdac[0];
    xNotchBdac[0] = x ;
    yNotchBdac[1] = yNotchBdac[0];
    yNotchBdac[0] = (Int)y ;

    return (Int)y;
}

// Aalizadeh added for p-wave detection will be used in AFib arrhythmia

bool AnnotationAlg::pWaveDetection(Int* beat, Int* onset, Int* beatBegin, Int* amp)
{
    Int i , maxV, minV;
    Float pAmp, qrsAmp;
    maxV = minV = beat[*beatBegin];
    for (i = *beatBegin; i < *onset; ++i)
    {
        if (beat[i] > maxV)
        {
            maxV = beat[i];
        }
        else if (beat[i] < minV)
        {
            minV = beat[i];
        }
    }
    pAmp = (Float)(maxV - minV);
    qrsAmp = (*amp);

    if(pAmp>10 && pAmp<qrsAmp/3 && pAmp>qrsAmp/15)
    {
        return true;
    }
    else
    {
        return false;
    }
}
