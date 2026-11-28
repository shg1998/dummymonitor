#include "QrsAlg.h"

//#include <stdio.h>	
//#include <iostream>

//extern FILE* fp_debug;    //TODO still have a debug output, remove this later, not only this line, search for others 

void QrsAlg::QrsAlgInit(QrsAlgStrIn* QrsAlgIn, QrsAlgStrOut* QrsAlgOut)
{
    if (isInitiated) return;

    //Init QrsAlgIn inputs
    QrsAlgIn->ecgSample     = 0;
    QrsAlgIn->patientType   = 1;

    //Init QrsAlgOut outputs
    QrsAlgOut->heartBeat    = false;
    QrsAlgOut->detectDelay  = 0;

    //Init QRS Detection Algorithm
    QRSDet(0, 1, 1);

    isInitiated = true;
}

void QrsAlg::QrsAlgMain(QrsAlgStrIn* QrsAlgIn, QrsAlgStrOut* QrsAlgOut)
{
    isInitiated = false;

    QrsAlgOut->detectDelay = QRSDet(QrsAlgIn->ecgSample, QrsAlgIn->patientType, 0);

    if (QrsAlgOut->detectDelay)
    {
        QrsAlgOut->heartBeat = true;
    }
    else
    {
        QrsAlgOut->heartBeat = false;
    }
}

/******************************************************************************
* Syntax:
*	int QRSFilter(int datum, int init);
* Description:
*	QRSFilter() takes samples of an ECG signal as input and returns a sample of
*	a signal that is an estimate of the local energy in the QRS bandwidth.  In
*	other words, the signal has a lump in it whenever a QRS complex, or QRS
*	complex like artifact occurs.  The filters were originally designed for data
*  sampled at 200 samples per second, but they work nearly as well at sample
*	frequencies from 150 to 250 samples per second.
*
*	The filter buffers and static variables are reset if a value other than
*	0 is passed to QRSFilter through init.
*******************************************************************************/

Int QrsAlg::QRSFilter(Int datum, Int init)
{
    Int fdatum;

    if (init)			// Initialize filters.
    {
        hpfilt(0, 1);
        lpfilt(0, 1);
        notchFilt(0, 1);    // Notch filter added by H.Aalizadeh
        mvwint(0, 1);
        deriv1(0, 1);
        deriv2(0, 1);
    }

    fdatum = lpfilt(datum, 0);      // Low pass filter data.
    fdatum = hpfilt(fdatum, 0);     // High pass filter data.
    fdatum = notchFilt(fdatum, 0);  // Notch filter added by H.Aalizadeh
    fdatum = deriv2(fdatum, 0);     // Take the derivative.
    fdatum = abs(fdatum);           // Take the absolute value.
    fdatum = mvwint(fdatum, 0);     // Average over an 80 ms window .
    return (fdatum);
}

/*************************************************************************
*  lpfilt() implements the digital filter represented by the difference
*  equation:
*
* 	y[n] = 2*y[n-1] - y[n-2] + x[n] - 2*x[t-24 ms] + x[t-48 ms]
*
*	Note that the filter delay is (LPBUFFER_LGTH/2)-1
*
**************************************************************************/

Int QrsAlg::lpfilt(Int datum, Int init) //Aalizadeh: This is Hamilton source code without any modification except for static values.
{
    Lint y0;
    Int output, halfPtr;
    if (init)
    {
        for (ptrlpfilt = 0; ptrlpfilt < LPBUFFER_LGTH; ++ptrlpfilt)
        {
            datalpfilt[ptrlpfilt] = 0;
        }
        y1lpfilt = y2lpfilt = 0;
        ptrlpfilt = 0;
    }
    halfPtr = ptrlpfilt - (LPBUFFER_LGTH / 2);	// Use halfPtr to index
    if (halfPtr < 0)							// to x[n-6].
    {
        halfPtr += LPBUFFER_LGTH;
    }
    y0 = (y1lpfilt << 1) - y2lpfilt + datum - (datalpfilt[halfPtr] << 1) + datalpfilt[ptrlpfilt];
    y2lpfilt = y1lpfilt;
    y1lpfilt = y0;

    output = (Int)(y0 / ((LPBUFFER_LGTH * LPBUFFER_LGTH) / 4));
    datalpfilt[ptrlpfilt] = datum;		// Stick most recent sample into
    if (++ptrlpfilt == LPBUFFER_LGTH)	// the circular buffer and update
    {
        ptrlpfilt = 0;					// the buffer pointer.
    }
    return(output);
}

/******************************************************************************
*  hpfilt() implements the high pass filter represented by the following
*  difference equation:
*
*	y[n] = y[n-1] + x[n] - x[n-128 ms]
*	z[n] = x[n-64 ms] - y[n];
*
*  Filter delay is (HPBUFFER_LGTH-1)/2
******************************************************************************/

Int QrsAlg::hpfilt(Int datum, Int init) //Aalizadeh: This is Hamilton source code without any modification except for static values.
{
    Int z, halfPtr;

    if (init)
    {
        for (ptrhpfilt = 0; ptrhpfilt < HPBUFFER_LGTH; ++ptrhpfilt)
        {
            datahpfilt[ptrhpfilt] = 0;
        }
        ptrhpfilt = 0;
        yhpfilt = 0;
    }
    yhpfilt += datum - datahpfilt[ptrhpfilt];
    halfPtr = ptrhpfilt - (HPBUFFER_LGTH / 2);
    if (halfPtr < 0)
    {
        halfPtr += HPBUFFER_LGTH;
    }
    z = (Int)(datahpfilt[halfPtr] - (yhpfilt / HPBUFFER_LGTH));
    datahpfilt[ptrhpfilt] = datum;
    if (++ptrhpfilt == HPBUFFER_LGTH)
    {
        ptrhpfilt = 0;
    }
    return(z);
}

/*****************************************************************************
*  deriv1 and deriv2 implement derivative approximations represented by
*  the difference equation:
*
*	y[n] = x[n] - x[n - 10ms]
*
*  Filter delay is DERIV_LENGTH/2
*****************************************************************************/

Int QrsAlg::deriv1(Int x, Int init) //Aalizadeh: This is Hamilton source code without any modification except for static values.
{
    Int y;

    if (init != 0)
    {
        for (derI1 = 0; derI1 < DERIV_LENGTH; ++derI1)
        {
            derBuff1[derI1] = 0;
        }
        derI1 = 0;
        return(0);
    }

    y = x - derBuff1[derI1];
    derBuff1[derI1] = x;
    if (++derI1 == DERIV_LENGTH)
    {
        derI1 = 0;
    }
    return(y);
}

Int QrsAlg::deriv2(Int x, Int init) //Aalizadeh: This is Hamilton source code without any modification except for static values.
{
    Int y;
    if (init != 0)
    {
        for (derI2 = 0; derI2 < DERIV_LENGTH; ++derI2)
        {
            derBuff2[derI2] = 0;
        }
        derI2 = 0;
        return(0);
    }
    y = x - derBuff2[derI2];
    derBuff2[derI2] = x;
    if (++derI2 == DERIV_LENGTH)
    {
        derI2 = 0;
    }
    return(y);
}

/*****************************************************************************
* mvwint() implements a moving window integrator.  Actually, mvwint() averages
* the signal values over the last WINDOW_WIDTH samples.
*****************************************************************************/

Int QrsAlg::mvwint(Int datum, Int init) //Aalizadeh: This is Hamilton source code without any modification except for static values.
{
    Int output;
    if (init)
    {
        for (ptrmvwint = 0; ptrmvwint < WINDOW_WIDTH; ++ptrmvwint)
        {
            datamvwint[ptrmvwint] = 0;
        }
        summvwint = 0;
        ptrmvwint = 0;
    }
    summvwint += datum;
    summvwint -= datamvwint[ptrmvwint];
    datamvwint[ptrmvwint] = datum;
    if (++ptrmvwint == WINDOW_WIDTH)
    {
        ptrmvwint = 0;
    }
    if ((summvwint / WINDOW_WIDTH) > 32000)
    {
        output = 32000;
    }
    else
    {
        output = (Int)(summvwint / WINDOW_WIDTH);
    }
    return(output);
}


/*****************************************************************************
  __________________________________________________________________________

This file contains functions for detecting QRS complexes in an ECG.  The
QRS detector requires filter functions in qrsfilt.cpp and parameter
definitions in qrsdet.h.  QRSDet is the only function that needs to be
visable outside of these files.

Syntax:
    int QRSDet(int ecgSample, int init);

Description:
    QRSDet() implements a modified version of the QRS detection
    algorithm described in:

    Hamilton, Tompkins, W. J., "Quantitative investigation of QRS
    detection rules using the MIT/BIH arrhythmia database",
    IEEE Trans. Biomed. Eng., BME-33, pp. 1158-1165, 1987.

    Consecutive ECG samples are passed to QRSDet.  QRSDet was
    designed for a 200 Hz sample rate.  QRSDet contains a number
    of static variables that it uses to adapt to different ECG
    signals.  These variables can be reset by passing any value
    not equal to 0 in init.

    Note: QRSDet() requires filters in QRSFilt.cpp

Returns:
    When a QRS complex is detected QRSDet returns the detection delay.

****************************************************************/

Int QrsAlg::QRSDet(Int datum, Uint FlgAdult_Neonate1, Int init)
{
    Int fdatum, QrsDelay = 0;
    Int i, newPeak, aPeak;
    Int time_delay, newDelay, newQrsPeakAmp=0;
    Int qrsPeakAmp;

    FlgAdult_Neonate = FlgAdult_Neonate1;

    if (FlgAdult_Neonate)
    {
        preBlank_Delay = PRE_BLANK_Adult;
    }
    else
    {
        preBlank_Delay = PRE_BLANK_Neonate;
    }

    /*	Initialize all buffers to 0 on the first call.	*/

    if (init)
    {
        for (i = 0; i < 8; ++i)
        {
            noise[i] = 0;	/* Initialize noise buffer */
            rrbuf[i] = MS1000;/* and R-to-R interval buffer. */
        }

        qpkcnt = maxder = lastmax = count = sbpeak = 0;
        initBlank = initMax = preBlankCnt = DDPtr = 0;
        initMaxAmp = 0;
        cnt_peak = cnt_search_back = 0;
        BeatPtr = 0;
        sbcount = MS1500;
        QRSFilter(0, 1);	/* initialize filters. */
        Peak(0, &time_delay,&qrsPeakAmp, 1);
        tempDelay = sbNewDelay = sbNewQrsPeakAmp = 0;
        tempQrsPeakAmp = 0 ;
        det_thresh=rsetCount = 0; //Aalizadeh
        calcSigAmp(0, 1); //Aalizadeh
    }

    calcSigAmp(datum, 0); //Aalizadeh

    fdatum = QRSFilter(datum, 0);	/* Filter data. */

    /* Wait until normal detector is ready before calling early detections. */

    aPeak = Peak(fdatum, &time_delay, &qrsPeakAmp, 0);

    //fprintf(fp_debug, "%d\t%d\t%d\t%d\t%d\t%d\t", datum, fdatum, aPeak, time_delay, qrsPeakAmp,datumBuff[DATUM_BUFF_LENGTH-1]);

    //fprintf(fp_debug, "%d\t%d\n", ampBuf[0], sigAmp);

    if (aPeak > 300)
    {
        aPeak = 0;
    }

    if (FlgAdult_Neonate)
    {  // Adult  , Beat with 0.3 mV Amplitude is Detect
        //if (aPeak < 5)
        //{
        //    aPeak = 0;
        //}

        //TODO replace these rules with above rule after signal drift have been solved in SMM
        if (aPeak < 3)
        {
            aPeak = 0;
        }
        else if (aPeak < 5)
        {
            if ((Float)sigAmp / 200 > (Float)0.25 || (Float)sigAmp / 200 < (Float)0.165)
                aPeak = 0;
        }
    }
    else
    {  // Neonate , Beat with 0.2 mV Amplitude is Detect
        if (aPeak < 3)
        {
            aPeak = 0;
        }
    }

    // Hold any peak that is detected for 200 ms in case a bigger one comes along.  There can only be one QRS complex in any 200 ms window.

    newPeak = 0;
    if (aPeak && !preBlankCnt)			// If there has been no peak for 200 ms
    {										// save this one and start counting.
        tempPeak = aPeak;
        tempDelay = time_delay;
        tempQrsPeakAmp = qrsPeakAmp;
        
        preBlankCnt = preBlank_Delay;
    }
    else if (!aPeak && preBlankCnt)	// If we have held onto a peak for
    {										// 200 ms pass it on for evaluation.
        if (--preBlankCnt == 0)
        {
            newPeak = tempPeak;
            newDelay = tempDelay;
            newQrsPeakAmp = tempQrsPeakAmp;
        }
    }
    else if (aPeak)							// If we were holding a peak, but
    {										// this ones bigger, save it and
        if (aPeak > tempPeak)				// start counting to 200 ms again.
        {
            tempPeak = aPeak;
            tempDelay = time_delay;
            tempQrsPeakAmp = qrsPeakAmp;

            preBlankCnt = preBlank_Delay;
        }
        else if (--preBlankCnt == 0)
        {
            newPeak = tempPeak;
            newDelay = tempDelay;
            newQrsPeakAmp = tempQrsPeakAmp;
        }
    }

    /*	newPeak = 0;
    if((aPeak != 0) && (preBlankCnt == 0))
    newPeak = aPeak;
    else if(preBlankCnt != 0) --preBlankCnt; */

    QrsBuffer[BeatPtr] = datum;
    if (++BeatPtr >= 145)
    {
        BeatPtr = 0;
    }

    /* Save derivative of raw signal for T-wave and baseline shift discrimination. */

    DDBuffer[DDPtr] = deriv1(datum, 0);
    if (++DDPtr >= DER_DELAY)
    {
        DDPtr = 0;
    }

    /* Initialize the qrs peak buffer with the first eight 	*/
    /* local maximum peaks detected.						*/

    if (qpkcnt < 8)
    {
        ++count;
        if (newPeak > 0)
        {
            count = 0;
        }
        if (++initBlank == MS1000)
        {
            initBlank = 0;
            qrsbuf[qpkcnt] = initMax;
            ampBuf[qpkcnt] = initMaxAmp;
            initMax = 0;
            initMaxAmp = 0;
            ++qpkcnt;
            if (qpkcnt == 8)
            {
                qmedian = median(qrsbuf, 8);
                amedian = median(ampBuf, 4);
                nmedian = 0;
                rrmedian = MS1000;
                sbcount = MS1500 + MS150;
                det_thresh = thresh(qmedian, nmedian);
            }
        }
        if (newPeak > initMax)
        {
            initMax = newPeak;
            initMaxAmp = newQrsPeakAmp;
        }
    }
    else	/* Else test for a qrs. */
    {
        ++count;
        if (newPeak > 0)
        {
            /* Check for maximum derivative and matching minima and maxima	for T-wave and baseline shift rejection.  Only consider this
            peak if it doesn't seem to be a base line shift. */
            if (!BLSCheck(DDBuffer, DDPtr, &maxder))
            {
                if (FlgAdult_Neonate)
                {
                    i = QrsWideCheck(QrsBuffer, BeatPtr);
                }
                else
                {
                    i = 0;  // Neonate
                }
                if (i == 0)
                {
                    if (count <= MS300)
                    {
                        if (FlgAdult_Neonate)
                        {
                            det_thresh = (Int)((Float)det_thresh * 1.15 + 3);
                        }
                        else
                        {
                            det_thresh += 1;
                        }
                    }
                    // Classify the beat as a QRS complex if the peak is larger than the detection threshold.

                    if (newPeak > det_thresh)
                    {
                        memmove(&qrsbuf[1], qrsbuf, MEMMOVELEN);
                        qrsbuf[0] = newPeak;
                        qmedian = median(qrsbuf, 8);
                        // TODO :may be unnecessary
                        memmove(&ampBuf[1], ampBuf, MEMMOVELEN);
                        ampBuf[0] = newQrsPeakAmp;
                        amedian = median(ampBuf, 4);
                        //------------------------- and other places. check this commit
                        det_thresh = thresh(qmedian, nmedian);
                        memmove(&rrbuf[1], rrbuf, MEMMOVELEN);
                        rrbuf[0] = count;
                        rrmedian = median(rrbuf, 8);
                        sbcount = rrmedian + (rrmedian >> 1) + 0;
                        count = 0;
                        sbpeak = 0;
                        lastmax = maxder;
                        maxder = 0;
                        QrsDelay = 0 + FILTER_DELAY + preBlank_Delay + newDelay;
                        initBlank = initMax = rsetCount = 0;
                        initMaxAmp = 0;
                        cnt_search_back = 0;
                        cnt_peak++;
                        if (cnt_peak > 80)
                        {
                            for (i = 0; i < 8; ++i)
                            {
                                noise[i] = 0;
                            }
                            nmedian = 0;
                            cnt_peak = 0;
                        }
                    }
                    // If a peak isn't a QRS update noise buffer and estimate. Store the peak for possible search back.
                    else
                    {
                        memmove(&noise[1], noise, MEMMOVELEN);
                        noise[0] = newPeak;
                        nmedian = median(noise, 8);
                        det_thresh = thresh(qmedian, nmedian);
                        cnt_peak = cnt_peak - 40;
                        if (cnt_peak <= 0)
                        {
                            cnt_peak = 0;
                        }

                        // Don't include early peaks (which might be T-waves) in the search back process.  A T-wave can mask a small following QRS.
                        if ((newPeak > sbpeak) && (count >= MS360))
                        {
                            sbpeak = newPeak;
                            sbloc = count;
                            sbNewDelay = newDelay;
                            sbNewQrsPeakAmp = newQrsPeakAmp;
                        }
                    }
                }
            }
        }
        /* Test for search back condition.  If a QRS is found in search back update the QRS buffer and det_thresh.      */
        if ((count > sbcount) && (sbpeak > (det_thresh >> 1)))
        {
            memmove(&qrsbuf[1], qrsbuf, MEMMOVELEN);
            qrsbuf[0] = sbpeak;
            qmedian = median(qrsbuf, 8);
            memmove(&ampBuf[1], ampBuf, MEMMOVELEN);
            ampBuf[0] = sbNewQrsPeakAmp;
            amedian = median(ampBuf, 4);
            det_thresh = thresh(qmedian, nmedian);
            memmove(&rrbuf[1], rrbuf, MEMMOVELEN);
            rrbuf[0] = sbloc;
            rrmedian = median(rrbuf, 8);
            sbcount = rrmedian + (rrmedian >> 1) + 0;
            QrsDelay = count = count - sbloc;
            QrsDelay += FILTER_DELAY;
            QrsDelay += preBlank_Delay;
            QrsDelay += sbNewDelay;
            sbNewQrsPeakAmp = 0;
            sbNewDelay = 0;
            sbpeak = 0;
            lastmax = maxder;
            maxder = 0;
            initBlank = initMax = rsetCount = 0;
            initMaxAmp = 0;
            cnt_search_back++;
            if (cnt_search_back == 12)
            {
                for (i = 0; i < 8; ++i)
                {
                    noise[i] = 0;
                }
                nmedian = 0;
                cnt_search_back = 0;
            }
        }
    }

    // In the background estimate threshold to replace adaptive threshold if eight seconds elapses without a QRS detection.

    if (qpkcnt == 8)
    {
        if (++initBlank == MS1000)
        {
            initBlank = 0;
            rsetBuff[rsetCount] = initMax;
            rsetBuffAmp[rsetCount] = initMaxAmp;
            initMax = 0;
            initMaxAmp = 0;
            ++rsetCount;

            // Reset threshold if it has been 8 seconds without a detection.

            if (rsetCount == 8)
            {
                for (i = 0; i < 8; ++i)
                {
                    qrsbuf[i] = rsetBuff[i];
                    ampBuf[i] = rsetBuffAmp[i];
                    noise[i] = 0;
                }
                qmedian = median(rsetBuff, 8);
                amedian = median(rsetBuffAmp, 4);
                nmedian = 0;
                rrmedian = MS1000;
                sbcount = MS1500 + MS150;
                det_thresh = thresh(qmedian, nmedian);
                initBlank = initMax = rsetCount = 0;
                initMaxAmp = 0;
                sbpeak = 0;
                cnt_peak = cnt_search_back = 0;
            }
        }
        if (newPeak > initMax)
        {
            initMax = newPeak;
            initMaxAmp = newQrsPeakAmp;
        }
    }

    //fprintf(fp_debug, "%d\n", QrsDelay);

    return(QrsDelay);
}

/**************************************************************
* peak() takes a datum as input and returns a peak height
* when the signal returns to half its peak height, or
**************************************************************/

Int QrsAlg::Peak(Int datum, Int* time_delay, Int* qrsPeakAmp, Int init)
{
    Int pk = 0;
    *time_delay = 0;
    *qrsPeakAmp = 0;

    if (init)
    {
        MaxPeak = TimeSinceMaxPeak = 0;
    }

    if (TimeSinceMaxPeak > 0)
    {
        ++TimeSinceMaxPeak;
    }

    if ((datum >= LastDatumPeak) && (datum >= MaxPeak))
    {
        MaxPeak = datum;
        if (MaxPeak > 2)
        {
            TimeSinceMaxPeak = 1;
        }
    }

    else if (datum < (MaxPeak >> 1))
    {
        pk = MaxPeak;
        *time_delay = TimeSinceMaxPeak;
        MaxPeak = 0;
        TimeSinceMaxPeak = 0;
    }

    else if (TimeSinceMaxPeak > MS95)
    {
        pk = MaxPeak;
        *time_delay = TimeSinceMaxPeak;
        MaxPeak = 0;
        TimeSinceMaxPeak = 0;
    }

    LastDatumPeak = datum;

    if (pk)
    {
        Int delay = (DATUM_BUFF_LENGTH-1) - FILTER_DELAY - (*time_delay);

        Int max = 0 ;
        Int maxIndex = delay;

        for (Int i = delay-10; i < delay+10; i++)
        {
            if (abs(datumBuff[i]) > max)
            {
                max = abs(datumBuff[i]) ;
                maxIndex = i;
            }
        }

        *time_delay += (delay-maxIndex);
        *qrsPeakAmp = max ;
    }

    return(pk);
}

/********************************************************************
median returns the median of an array of integers.  It uses a slow
sort algorithm, but these arrays are small, so it hardly matters.
********************************************************************/

Int QrsAlg::median(Int* array, Int datnum)
{
    Int i, j, k, temp, sort[20];
    Lint sum;
    for (i = 0; i < datnum; ++i)
    {
        sort[i] = array[i];
    }
    for (i = 0; i < datnum; ++i)
    {
        temp = sort[i];
        for (j = 0; (temp < sort[j]) && (j < i); ++j);

        for (k = i - 1; k >= j; --k)
        {
            sort[k + 1] = sort[k];
        }
        sort[j] = temp;
    }

    datnum /= 4;
    for (i = datnum, sum = 0; i < (datnum * 3); i++)
    {
        sum += sort[i];
    }
    sum /= (datnum * 2);
    return (Int)sum;
}


/****************************************************************************
 thresh() calculates the detection threshold from the qrs median and noise
 median estimates.
****************************************************************************/

Int QrsAlg::thresh(Int qmedian, Int nmedian)
{
    Int thrsh, dmed;
    Float temp1, TH = (Float)TH_Adult;
    if (!FlgAdult_Neonate)
    {
        TH = (Float)TH_Neonate;
    }

    dmed = qmedian - nmedian;
    temp1 = dmed;
    temp1 *= TH;
    dmed = (Int)temp1;
    thrsh = nmedian + dmed;
    return(thrsh);
}

/***********************************************************************
    BLSCheck() reviews data to see if a baseline shift has occurred.
    This is done by looking for both positive and negative slopes of
    roughly the same magnitude in a 220 ms window.
***********************************************************************/

Int QrsAlg::BLSCheck(Int* dBuf, Int dbPtr, Int* maxder)
{
    Int max, min, maxt, mint, t, x;
    max = min = 0;

    for (t = 0; t < MS220; ++t)
    {
        x = dBuf[dbPtr];
        if (x > max)
        {
            maxt = t;
            max = x;
        }
        else if (x < min)
        {
            mint = t;
            min = x;
        }
        if (++dbPtr == DER_DELAY)
        {
            dbPtr = 0;
        }
    }

    *maxder = max;
    min = -min;

    /* Possible beat if a maximum and minimum pair are found where the interval between them is less than 150 ms. */

    if ((max > (min >> 3)) && (min > (max >> 3)) && (abs(maxt - mint) < MS150))
    {
        return(0);
    }
    else
    {
        return(1);
    }
}


/***************************************************************************
    QrsWideCheck() reviews data to estimate QRS Width
***************************************************************************/

Int QrsAlg::QrsWideCheck(Int* QBuf, Int QPtr)
{
    Int isoStart, isoEnd;
    Int  i, QBuforg[145];
    Uchar shift = 0;
    Int max = -1000;
    Int index = 72;

    shift = 144 - QPtr;
    for (i = 0; i < 145; i++)
    {
        QBuforg[shift] = QBuf[i];
        if (++shift >= 145)
        {
            shift = 0;
        }
    }

    for (i = 62; i < 82; i++)
    {
        if (abs(QBuforg[i]) >= max)
        {
            max = abs(QBuforg[i]);
            index = i;
        }
    }
    // Search back from the fiducial mark to find the isoelectric region preceeding the QRS complex.

    for (i = index - LENGTH2; (i > 0) && (IsoCheck(&QBuforg[i], LENGTH2) == 0); --i);

    // If the first search didn't turn up any isoelectric region, look for a shorter isoelectric region.

    if (i == 0)
    {
        for (i = index - LENGTH1; (i > 0) && (IsoCheck(&QBuforg[i], LENGTH1) == 0); --i);
        isoStart = i + (LENGTH1 - 1);
    }
    else
    {
        isoStart = i + (LENGTH2 - 1);
    }

    // Search forward from the R-wave to find an isoelectric region following the QRS complex.

    for (i = index; (i < 145) && (IsoCheck(&QBuforg[i], LENGTH1) == 0); ++i);
    isoEnd = i;

    if ((isoEnd - isoStart) > 3 || max < 60)
    {
        return(0);
    }
    else
    {
        return(1);
    }
}


Int QrsAlg::IsoCheck(Int* data, Int isoLength)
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


Int QrsAlg::notchFilt(Int x, Int init)
{
    if (init)
    {
        for (Int i = 0; i < 2; i++)
        {
            xNotch[i] = 0;
            yNotch[i] = 0;
        }
    }

    // 200 Hz - Aalizadeh
    // MATLAB: W0 = 50/(200/2); Q = 10; BW = W0/Q; [num,den] = iirnotch(W0, BW); => *10000 => round => sum(num) == sum(den)
    const Int num[3] = { 9270 , 0 , 9270 };
    const Int den[3] = { 9999 , 0 , 8541 };

    Float y = 0;

    y = (Float)x * num[0];
    y += xNotch[0] * num[1];
    y += xNotch[1] * num[2];

    y -= yNotch[0] * den[1];
    y -= yNotch[1] * den[2];

    y = (Int)round(y / den[0]);

    //update xNotch, yNotch
    xNotch[1] = xNotch[0];
    xNotch[0] = x;
    yNotch[1] = yNotch[0];
    yNotch[0] = (Int)y;

    return (Int)y;
}



void QrsAlg::calcSigAmp(Int x, Int init)
{
    if (init)
    {
        for (Int i = 0; i < DATUM_BUFF_LENGTH; i++)
        {
            datumBuff[i] = 0;
        }
        sigAmp = 0;
        sigAmpCounter = 0;

        //Init filter variables
        xNotch_Amp[0] = xNotch_Amp[1] = yNotch_Amp[0] = yNotch_Amp[1] = 0;
        xHighPass_Amp = yHighPass_Amp = 0;
        return;
    }


    Int max = 0;
    Int min = 0;
    Int input = x;

    input = notchFilter_Amp(input);
    input = HighPassFilter_Amp(input);

    for (Int ii = 0; ii < DATUM_BUFF_LENGTH - 1; ii++)
    {
        datumBuff[ii] = datumBuff[ii + 1];
    }

    datumBuff[DATUM_BUFF_LENGTH-1] = input;

    if (sigAmpCounter++ == DATUM_BUFF_LENGTH-1)
    {
        sigAmpCounter = 0;
        for (Int i = 0; i < DATUM_BUFF_LENGTH; i++)
        {
            if (datumBuff[i] > max)
            {
                max = datumBuff[i];
            }
            if (datumBuff[i] < min)
            {
                min = datumBuff[i];
            }
        }
        sigAmp = (max - min);
    }
}

Int QrsAlg::notchFilter_Amp(Int x)
{
    // 200 Hz - Aalizadeh
    // MATLAB: W0 = 50/(200/2); Q = 10; BW = W0/Q; [num,den] = iirnotch(W0, BW); => *10000 => round => sum(num) == sum(den)
    const Int num[3] = { 9270 , 0 , 9270 };
    const Int den[3] = { 9999 , 0 , 8541 };

    Float y = 0;

    y = (Float)x * num[0];
    y += xNotch_Amp[0] * num[1];
    y += xNotch_Amp[1] * num[2];

    y -= yNotch_Amp[0] * den[1];
    y -= yNotch_Amp[1] * den[2];

    y = (Int)myRound(y / den[0]);

    //update xNotch, yNotch
    xNotch_Amp[1] = xNotch_Amp[0];
    xNotch_Amp[0] = x;
    yNotch_Amp[1] = yNotch_Amp[0];
    yNotch_Amp[0] = (Int)y;

    return (Int)y;
}

Int QrsAlg::HighPassFilter_Amp(Int x)
{
    /*Matlab:
    [b,a] = butter(1,1/(200/2),'high'); %Fc = 1 Hz
    Num = round(b*10000);
    Den = round(a*10000);
    */
    const Int Num[2] = { 9845 , -9845 };
    const Int Den[2] = { 10000, -9690 }; // (-9691)->(-9690) // Num(1)-Num(2) == Den(1)-Den(2)

    Int y = 0;

    Word TempAcc = ((Word)xHighPass_Amp * Num[1] + (Word)x * Num[0] - (Word)yHighPass_Amp * Den[1]);
    y = (Int)(TempAcc / Den[0]);

    xHighPass_Amp = x;      //x[n-1]
    yHighPass_Amp = y;      //y[n-1]

    return y;
}

Int QrsAlg::myRound(Float x)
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
