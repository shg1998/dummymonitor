#include "ShockAlg.h"


void ShockAlg::ShockAlgMain(struct ShockAlgStrIn* In, struct ShockAlgStrOut* Out)
{
    //Init Output structure values when first sample feed to ShockAlgMain
    if (In->BufferCounter == 0)
    {
        ShockAlgInit(In, Out);
    }

    //Preprocess data in any BufferCounter
    PreprocessData(In, Out);


    // Run feature extraction and classification when final sample stored
    if (In->BufferCounter == (ECG_LENGTH_SAMPLE - 1))
    {
        TCI(In, Out);
        VFf(In, Out);
        TCSC(In, Out);
        PSR(In, Out);
        Amplitude(In, Out);

        Classification(Out);
    }
}

void ShockAlg::ShockAlgInit(struct ShockAlgStrIn* In, struct ShockAlgStrOut* Out)
{
    //Init ShockAlg inputs
    In->BufferCounter =0 ;
    In->PatientType = ALG_ADULT ;
    In->RawData = 0;

    //Init ShockAlg outputs
    for (int16_ i = 0; i < ECG_LENGTH_SAMPLE; i++)
    {
        Out->FilteredData[i] = 0;		//Should be ZERO not INVALID_VALUE(for filter)
    }

    Out->FinalLabel = INVALID_VALUE;

    Out->TCILabel = INVALID_VALUE;
    Out->TCIRhythm = INVALID_VALUE;
    Out->TCIMean = INVALID_VALUE;
    for (int16_ i = 0; i < ECG_LENGTH_SAMPLE; i++)
    {
        Out->TCIBinary[i] = FALSE;
    }

    Out->VFfLabel = INVALID_VALUE;
    Out->VFfLeakage = INVALID_VALUE;

    Out->TCSCLabel = INVALID_VALUE;
    Out->TCSCMean = INVALID_VALUE;

    Out->PSRLabel = INVALID_VALUE;
    Out->PSRdvalue = INVALID_VALUE;

    Out->AmplitudeAverage = INVALID_VALUE;

    Out->SaturationFlag = FALSE;

    //Init other variables
    LastValidData = 0;
    SaturationCounter = 0;
    xNotch[0] = xNotch[1] = yNotch[0] = yNotch[1] = 0;
    TempData_1 = 0;
    FilteredDataHP_1 = 0;

    for (int16_ i = 0; i < LPOrder; i++)
    {
        TempData_last[i] = 0;
    }
}

void ShockAlg::PreprocessData(struct ShockAlgStrIn* In, struct ShockAlgStrOut* Out)
{
    int16_ TempData, Counter;
    TempData = In->RawData;
    Counter = In->BufferCounter;

    TempData = PaceRemove(TempData, Counter);
    Out->SaturationFlag = Saturation(TempData, Counter);
    TempData = NotchFilter(TempData);
    TempData = HighPassFilter(TempData, Counter);
    TempData = LowPassFilter(TempData);

    Out->FilteredData[In->BufferCounter] = TempData;
}

int16_ ShockAlg::PaceRemove(int16_ TempData, int16_ Counter)
{
    if (TempData == PACE_CODE)
    {
        TempData = LastValidData;
    }
    else
    {
        LastValidData = TempData;
    }

    return TempData;
}
bool_ ShockAlg::Saturation(int16_ TempData, int16_ Counter)
{
    if (abs(TempData) > SATURATION_TH)
    {
        SaturationCounter++;
    }

    if (Counter == (ECG_LENGTH_SAMPLE - 1))
    {
        if (SaturationCounter > (SATURATION_PERCENT * ECG_LENGTH_SAMPLE))
        {
            return TRUE;
        }

    }

    return FALSE;
}
int16_ ShockAlg::NotchFilter(int16_ x)
{
    // 250 Hz - Aalizadeh
    // MATLAB: W0 = 50/(250/2); Q = 10; BW = W0/Q; [num,den] = iirnotch(W0, BW); => *10000 => round => sum(num) == sum(den)
#if (ECG_FS==250)
    const int16_ num[3] = { 9408,-5815,9408 };
    const int16_ den[3] = { 10000,-5815,8816 };
#elif (ECG_FS==200)
    const int16_ num[3] = { 9270 , 0 , 9270 };
    const int16_ den[3] = { 9999 , 0 , 8541 };
#endif

    float_ y = 0;

    y = (float_)x * num[0];
    y += xNotch[0] * num[1];
    y += xNotch[1] * num[2];

    y -= yNotch[0] * den[1];
    y -= yNotch[1] * den[2];

    y = (int16_)myRound(y / den[0]);

    //update xNotch, yNotch
    xNotch[1] = xNotch[0];
    xNotch[0] = x;
    yNotch[1] = yNotch[0];
    yNotch[0] = (int16_)y;

    return (int16_)y;
}
int16_ ShockAlg::HighPassFilter(int16_ TempData, int16_ Counter)
{
    /*Matlab:
              [b,a] = butter(1,1/(250/2),'high'); %Fc = 1 Hz
              Num = round(b*10000);
              Den = round(a*10000);
    */
#if (ECG_FS==250)
    const int16_ Num[2] = { 9876,-9876 };
    const int16_ Den[2] = { 10000,-9752 };
#elif (ECG_FS==200)
    const int16_ Num[2] = { 9845,-9845 };
    const int16_ Den[2] = { 10000,-9690 };// (-9691)->(-9690) // Num(1)-Num(2) == Den(1)-Den(2)
#endif

    int16_ FilteredDataHP = 0;

    //calculate in every counter except 0, because 1.group delay of filter and 2.to reinitial static parameters.
    if (Counter != 0)
    {
        int32_ TempAcc = ((int32_)TempData_1 * Num[1] + (int32_)TempData * Num[0] - (int32_)FilteredDataHP_1 * Den[1]);
        FilteredDataHP = (int16_)(TempAcc / Den[0]);
    }

    TempData_1 = TempData;
    FilteredDataHP_1 = FilteredDataHP;   // Will be 0 if Counter == 0

    return FilteredDataHP;
}
int16_ ShockAlg::LowPassFilter(int16_ TempData)
{
    /*Matlab:
              b = fir1(24,34/(250/2)) ; % 34 Hz --> (-6 dB) => (-3 dB) --> 30 Hz
              Num = round(b*10000); I change center value( 2721->2720 ) to sum(Num)=10000
    */
#if (ECG_FS==250)
    const int16_ Num[LPOrder + 1] = { -16,1,35,75,65,-57,-262,-380,-167,502,1480,2364,2720,2364,1480,502,-167,-380,-262,-57,65,75,35,1,-16 };
#elif (ECG_FS==200)
    const int16_ Num[LPOrder + 1] = { 1,-23,-40,-4,104,170,9,-358,-538,-14,1288,2727,3356,2727,1288,-14,-538,-358,9,170,104,-4,-40,-23,1 };
#endif

    int16_ FilteredDataLP = 0;

    //convolve filter coefficient and data
    int32_ TempAcc = 0;
    TempAcc = (int32_)TempData * Num[0];
    for (int16_ j = 1; j <= LPOrder; j++)
    {
        TempAcc += (int32_)TempData_last[j - 1] * Num[j];
    }
    FilteredDataLP = (int16_)(TempAcc / 10000);

    //Update TempData_last
    for (int16_ i = (LPOrder - 1); i > 0; i--)
    {
        TempData_last[i] = TempData_last[i - 1];
    }
    TempData_last[0] = TempData;


    return FilteredDataLP;
}



void ShockAlg::TCI(struct ShockAlgStrIn* In, struct ShockAlgStrOut* Out)
{
    int16_ i, j;            // For counter

    /* The first step is finding the maximum value for each second */ //Aalizadeh added minimum to measure mid point and P2P values
    int16_  Max[ECG_LENGTH_SEC] = { 0 };
    int16_  Min[ECG_LENGTH_SEC] = { 0 };

    for (i = 0; i < ECG_LENGTH_SEC; i++)
    {
        Max[i] = POSSIBLE_MIN;
        Min[i] = POSSIBLE_MAX;

        for (j = i * ECG_FS; j < (i + 1) * ECG_FS; j++)
        {
            if (Out->FilteredData[j] > Max[i])
            {
                Max[i] = Out->FilteredData[j];
            }
            if (Out->FilteredData[j] < Min[i])
            {
                Min[i] = Out->FilteredData[j];
            }
        }
    }

    /* The second step is to binarize the ECG signal with a threshold */

    for (i = 0; i < ECG_LENGTH_SEC; i++)
    {
        int16_ P2P = Max[i] - Min[i];
        int16_ Mid = (Max[i] + Min[i]) / 2;
        int16_ Threshold;

        if (Max[i] > 0)
        {
            Threshold = (int16_)(Max[i] * TCI_THRESH);			//By default the threshold is 20% maximum
        }
        else if(Max[i] < 0)
        {
            Threshold = (int16_)(Max[i] * (2 - TCI_THRESH));
        }
        else // (Max[i] == 0)
        {
            Threshold = Mid + (int16_)(P2P * TCI_THRESH);	//Aalizadeh
        }

        for (j = i * ECG_FS; j < (i + 1) * ECG_FS; j++)
        {
            Out->TCIBinary[j] = (Out->FilteredData[j] > Threshold);
        }
    }

    /* The third step is evaluating the T values */
    float_  T1[ECG_LENGTH_SEC] = { 0 };
    float_  T2[ECG_LENGTH_SEC] = { 0 };
    float_  T3[ECG_LENGTH_SEC] = { 0 };
    float_  T4[ECG_LENGTH_SEC] = { 0 };

    //Init values
    for (i = 0; i < ECG_LENGTH_SEC; i++)
    {
        T1[i] = 0;
        T2[i] = 0;
        T3[i] = 0;
        T4[i] = 0;
    }

    /* T2 is defined as the time elapsed until the first value not 0, from the beginning of each 1second segment. */
    for (i = 0; i < ECG_LENGTH_SEC; i++)
    {
        for (j = i * ECG_FS; j < (i + 1) * ECG_FS; j++)
        {
            if (Out->TCIBinary[j])
            {
                T2[i] = (float_)j / ECG_FS - i;
                break;
            }
        }
    }

    /* T3 is defined as the time elapsed from the last value not 0 until the end for each segment. */
    for (i = 0; i < ECG_LENGTH_SEC; i++)
    {
        for (j = (i + 1) * ECG_FS - 1; j >= i * ECG_FS; j--) //Aalizadeh added -1,>=
        {
            if (Out->TCIBinary[j])
            {
                if (j == i * ECG_FS)
                {
                    T3[i] = i + 1 - (float_)j / ECG_FS;
                }
                else
                {
                    T3[i] = i + 1 - (float_)(j + 1) / ECG_FS; //Aalizadeh added +1 to round float number
                }
                break;
            }
        }
    }

    /* T1 and T4 are equal to the last T3 and the next T2 respectively. */
    for (i = 0; i < ECG_LENGTH_SEC; i++)
    {
        T1[i] = (i == 0) ? T3[i] : T3[i - 1];                      //Aalizadeh remove lastT and assume T1 = T3 in first part
        T4[i] = (i == (ECG_LENGTH_SEC - 1)) ? T2[i] : T2[i + 1];   //Aalizadeh added -1 and assume T4 = T2 in latest part
    }

    /* The fourth step is pulse counting in the binary ECG for each segment. */
    int16_  N[ECG_LENGTH_SEC] = { 0 };      // Number of pulses

    //Init value
    for (i = 0; i < ECG_LENGTH_SEC; i++)
    {
        N[i] = 0;
    }

    for (i = 0; i < ECG_LENGTH_SEC; i++)
    {
        N[i] = 0;
        /* Count each transitions */
        for (j = i * ECG_FS; j < (i + 1) * ECG_FS - 1; j++) //Aalizadeh change +1 to -1 to prevent index out of range
        {
            if (Out->TCIBinary[j] != Out->TCIBinary[j + 1])
            {
                N[i]++;
            }
        }

        N[i] = (int16_)(N[i] / 2) + N[i] % 2;  //N[i] = ceil( N[i]/2 );

        /* If a pulse is between two segments, T2 or T3 are zeros. In that case
           there is a odd number of transitions, hence the ceil fix it adding 1.
           If both T3 and T2 are zeros the ceil operator adds nothing, therefore
           we have to add 1 manually.
         */
        if (T2[i] == 0 && T3[i] == 0)
        {
            N[i]++;
        }
    }

    /* The fifth step is the actual TCI calculation. */
    float_  TCIValue[ECG_LENGTH_SEC] = { 0 };   // TCI values
    float_  TCISum = 0;							// Summation of TCIs

    //Init value
    for (i = 0; i < ECG_LENGTH_SEC; i++)
    {
        TCIValue[i] = 0;
    }

    for (i = 0; i < ECG_LENGTH_SEC; i++)
    {
        float_ t12 = 0;
        float_ t34 = 0;

        /* If T1/T2 or T3/T4 are zero we must avoid the 0/0 division */
        if (T2[i] != 0)
        {
            t12 = T2[i] / (T1[i] + T2[i]);
        }
        if (T3[i] != 0)
        {
            t34 = T3[i] / (T3[i] + T4[i]);
        }

        if ((N[i] - 1 + t12 + t34) != 0)
        {
            TCIValue[i] = 1000 / (N[i] - 1 + t12 + t34);
        }
        else	//Aalizadeh added for special case: N=1 , T2 = 0 , T3=0 (Out->TCIBinary[all of segment] = true)
        {
            TCIValue[i] = 1000;
        }
        TCISum += TCIValue[i];
    }
    Out->TCIMean = (float_)(TCISum / 1000) / ECG_LENGTH_SEC; //Aalizadeh added /1000 for value range from 0 to 1

    //Aalizadeh added for confidence
    if (Out->TCIMean < 0)
    {
        Out->TCIMean = 0;
    }
    if (Out->TCIMean > 1)
    {
        Out->TCIMean = 1;
    }

    /* The last step is the comparison of the mean TCI value with the pre established critical value and the statistical inference. */
    if (Out->TCIMean >= TCI_CRIT) // if the TCI mean is higher than the critical value
    {
        Out->TCIRhythm = NSR_RHYTHM;
        Out->TCILabel = NO_SHOCK;
    }
    else
    {
        float_ F = 0;        /* F calculus */

        for (i = 0; i < ECG_LENGTH_SEC; i++)
        {
            F += (float_)((TCIValue[i] - TCI_MU_VF) * (TCIValue[i] - TCI_MU_VF)) / (float_)(TCI_SIGMA2_VF);
            F -= (float_)((TCIValue[i] - TCI_MU_VT) * (TCIValue[i] - TCI_MU_VT)) / (float_)(TCI_SIGMA2_VT);
        }

        /* F evaluation */
        if (F <= (TCI_F_VF + ECG_LENGTH_SEC * TCI_F_VX)) //Aalizadeh  TCI_F_VT -> TCI_F_VF
        {
            Out->TCIRhythm = VF_RHYTHM;            // Ventricular fibrillation
            Out->TCILabel = SHOCK;
        }
        else if (F >= (TCI_F_VT + ECG_LENGTH_SEC * TCI_F_VX)) //Aalizadeh  TCI_F_VF -> TCI_F_VT
        {
            Out->TCIRhythm = VT_RHYTHM;            // Ventricular tachicardia
            Out->TCILabel = SHOCK;
        }
        else
        {
            Out->TCIRhythm = UNK_RHYTHM;            // Rhythm is not normal, but we can't confirm neither VT, nor VF.
            Out->TCILabel = NO_SHOCK;
        }
    }

}


void ShockAlg::VFf(struct ShockAlgStrIn* In, struct ShockAlgStrOut* Out)
{
    int16_ i;					// For counter
    float_ Den, Num;            // Temporary denominator and numerator

    /* First we find the mean period T. */
    Num = 0;
    Den = 0;
    for (i = 1; i < ECG_LENGTH_SAMPLE; i++)
    {
        Num += abs(Out->FilteredData[i]);
        Den += abs(Out->FilteredData[i] - Out->FilteredData[i - 1]);
    }

    /* T = 2 * PI * Num / Den + 1 */
    /* We need the half-period T2 = T/2 */
    int16_ T2;
    if (Den != 0)
    {
        T2 = (int16_)floor(3.1415 * Num / Den + 0.5);
    }
    else
    {
        T2 = 0;
    }


    /* Although the variable T may seem to indicate a time, it is actually an
       adimensional number. Hence it indicate a period of samples.
    */

    if (T2>=0 && T2 < 2 * ECG_FS) //2 sec
    {
        /* The second step is finding the mean leakage */
        Num = 0;
        Den = 0;
        for (i = T2; i < ECG_LENGTH_SAMPLE; i++)
        {
            Num += abs(Out->FilteredData[i] + Out->FilteredData[i - T2]);
            Den += abs(Out->FilteredData[i]) + abs(Out->FilteredData[i - T2]);
        }

        if (Den != 0)
        {
            Out->VFfLeakage = Num / Den;
        }
        else
        {
            Out->VFfLeakage = 1; //Force to be NO_SHOCK
        }
    }
    else
    {
        Out->VFfLeakage = 1; //Force to be NO_SHOCK
    }

    /* The final step is the rhythm assertion. */
    if (Out->VFfLeakage < VFf_CRIT)
    {
        Out->VFfLabel = SHOCK;          // VF confirmed
    }
    else
    {
        Out->VFfLabel = NO_SHOCK;       // Normal sinus rhythm
    }
}


void ShockAlg::TCSC(struct ShockAlgStrIn* In, struct ShockAlgStrOut* Out)
{
    extern float_ tcscCosineTable[TCSC_Ls*ECG_FS];

    float_	N[TCSC_NS] = { 0 };                     // N values
    int16_  i = 0;                                // For counter

    /* Reset N array */
    for (i = 0; i < TCSC_NS; i++)
    {
        N[i] = 0;
    }

    /* Find the absolute maximum for each segment */
    float_  Max[TCSC_NS] = { 0 };        // ECG maximum

    for (i = 0; i < TCSC_NS; i++)
    {
        Max[i] = POSSIBLE_MIN;
        for (int16_ j = i * ECG_FS; j < (i + TCSC_Ls) * ECG_FS; j++)
        {
            if (abs(Out->FilteredData[j]) > Max[i])
            {
                Max[i] = (float_)abs(Out->FilteredData[j]);
            }
        }
    }

    /* Evaluate the N for each segment */
    float_  Nsum = 0;                            // N sum value

    for (i = 0; i < TCSC_NS; i++)
    {
        for (int16_ j = i * ECG_FS; j < (i + TCSC_Ls) * ECG_FS; j++)
        {
            /* TCSC use absolute values */
            float_ temp = (float_)abs((Out->FilteredData[j]));

            /* Apply the cosine window if we are in the first or last 0.25 sec*/
            float_ t = ((float_)(j) / ECG_FS) - i;

            if ((t>=0 && t<0.25) || (t>(float_)(TCSC_Ls)-0.25 && t<=(float_)TCSC_Ls))
            {
                //temp *= (float_)(0.5 * (1 - cos(4 * PI * (t))));
                temp *= tcscCosineTable[j - i * ECG_FS];
            }

            /* Check with the threshold */
            if (temp > (float_)(TCSC_THRESH * Max[i]))
            {
                N[i]++;
            }
        }

        /* Ns are weighted on the Ls window */
        N[i] /= (float_)(TCSC_Ls * ECG_FS);
        /* Add the N to the mean */
        Nsum += N[i];
    }

    Out->TCSCMean = Nsum / (float_)(TCSC_NS);

    /* Evaluate the rhythm */
    if (Out->TCSCMean > TCSC_CRIT)
    {
        Out->TCSCLabel = SHOCK;                // VF confirmed
    }
    else
    {
        Out->TCSCLabel = NO_SHOCK;             // Normal sinus rhythm
    }
}


void ShockAlg::PSR(struct ShockAlgStrIn* In, struct ShockAlgStrOut* Out)
{
    bool_   Grid[PSR_GRID_N][PSR_GRID_N] = { FALSE };   // Grid
    int16_  ECGmax = POSSIBLE_MIN;						// Maximum
    int16_	ECGmin = POSSIBLE_MAX;						// Minimum
    int16_  i = 0;										// counter
    int16_	j = 0;                                      // counter

    /* Init grid */
    for (i = 0; i < PSR_GRID_N; i++)
    {
        for (j = 0; j < PSR_GRID_N; j++)
        {
            Grid[i][j] = FALSE;
        }
    }

    /* Find the maximum and the minimum */
    for (i = 0; i < ECG_LENGTH_SAMPLE; i++)
    {
        if (ECGmax < Out->FilteredData[i])
        {
            ECGmax = Out->FilteredData[i];
        }
        if (ECGmin > Out->FilteredData[i])
        {
            ECGmin = Out->FilteredData[i];
        }
    }

    /* Calculate cell size */
    float_	Delta = 0;			// Cell size

    Delta = (float_)(ECGmax - ECGmin) / PSR_GRID_N;
    Delta = (float_)ceil(Delta);

    if (Delta != 0)
    {
        /* Light the grid */
        int16_  Gx = 0;             // Grid index
        int16_	Gy = 0;				// Grid index

        for (i = 0; i < (int16_)ECG_LENGTH_SAMPLE - (int16_)PSR_TAU_N; i++)	//Aalizadeh //i = i + 2
        {
            Gx = (int16_)floor((float_)(Out->FilteredData[i] - ECGmin) / Delta);
            Gy = (int16_)floor((float_)(Out->FilteredData[(int16_)(i + PSR_TAU_N)] - ECGmin) / Delta);
            if (Gx >= 0 && Gx < PSR_GRID_N && Gy >= 0 && Gy < PSR_GRID_N) //Aalizadeh
            {
                Grid[Gx][Gy] = TRUE;
            }
        }
    }

    /* Calculate d */
    int16_  LightCount = 0;              // d value
    for (i = 0; i < PSR_GRID_N; i++)
    {
        for (j = 0; j < PSR_GRID_N; j++)
        {
            if (Grid[i][j])
            {
                LightCount++;
            }
        }
    }
    Out->PSRdvalue = (float_)LightCount / (PSR_GRID_N * PSR_GRID_N);

    /* Evaluate rhythm */
    if (Out->PSRdvalue > PSR_D0)
    {
        Out->PSRLabel = SHOCK;        // VF confirmed
    }
    else
    {
        Out->PSRLabel = NO_SHOCK;     // VF not confirmed
    }
}

void ShockAlg::Amplitude(struct ShockAlgStrIn* In, struct ShockAlgStrOut* Out)
{
    int16_ i, j;
    int16_ Max, Min;
    int16_ Peak2Peak[AMPLITUDE_SEGMENTS] = { 0 };

    //Find peak to peak value of each segment
    for (i = 0; i < AMPLITUDE_SEGMENTS; i++)
    {
        Max = POSSIBLE_MIN;
        Min = POSSIBLE_MAX;
        for (j = i * AMPLITUDE_LENGTH_SAMPLE; j < (i + 1) * AMPLITUDE_LENGTH_SAMPLE; j++)
        {
            if (Out->FilteredData[j] > Max)
            {
                Max = Out->FilteredData[j];
            }
            if (Out->FilteredData[j] < Min)
            {
                Min = Out->FilteredData[j];
            }
        }
        Peak2Peak[i] = Max - Min;
    }
    //Peak2Peak[0] = -1; //Aalizadeh remove first value because of filter effect

    //Sort P2P values
    BubbleSort(Peak2Peak, AMPLITUDE_SEGMENTS);

    int16_ Counter = 0;
    float_ AmpSum = 0;

    // Remove 25% of the beginning and end
    for (i = (int16_)(0.25 * AMPLITUDE_SEGMENTS); i < (int16_)((1 - 0.25) * AMPLITUDE_SEGMENTS); i++)
    {
        Counter++;
        AmpSum += Peak2Peak[i];
    }
    Out->AmplitudeAverage = (int16_)(AmpSum / Counter);
}

// Function to swap elements
void ShockAlg::Swap(int16_* a, int16_* b)
{
    int16_ temp = *a;
    *a = *b;
    *b = temp;
}
// bubble sort function
void ShockAlg::BubbleSort(int16_ array[], int16_ n)
{
    int16_ i, j;
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (array[j] > array[j + 1])
            {
                Swap(&array[j], &array[j + 1]);
            }
        }
    }
}
int16_ ShockAlg::myRound(float_ x)
{
    int16_ y = 0;

    if (x > 0)
    {
        y = (int16_)(x + 0.5);
    }
    else if (x < 0)
    {
        y = (int16_)(x - 0.5);
    }

    return(y);
}
void ShockAlg::Classification(struct ShockAlgStrOut* Out)
{
    int16_ DemocraticVote = 0;
    if (Out->TCILabel == SHOCK) DemocraticVote++;
    if (Out->VFfLabel == SHOCK) DemocraticVote++;
    if (Out->TCSCLabel == SHOCK) DemocraticVote++;
    if (Out->PSRLabel == SHOCK) DemocraticVote++;

    if ((DemocraticVote >= 3) && (Out->AmplitudeAverage > AMPLITUDE_CRIT))
    {
        Out->FinalLabel = SHOCK;

    }
    else
    {
        Out->FinalLabel = NO_SHOCK;
    }
}
