#include "HrAlg.h"

void HrAlg::HrAlgInit(struct HrAlgStrIn* HrAlgIn, struct HrAlgStrOut* HrAlgOut)
{
    if (isInitiated) return;

    //Init HrAlg inputs
    HrAlgIn->detectDelay    = 0;
    HrAlgIn->asystoleDelay	= 6;

    //Init HrAlg outputs
    HrAlgOut->hrValue       = HR_INVALID;
    HrAlgOut->ecgLearning   = false;

    //Init temporary variables
    rrCounter               = 0;
    asystoleCounter         = 0;
    timeCounter             = 0;
    exitFromAsystoleCounter = 0;
    firstQrs                = true;
    firstRr                 = true;
    firstLearning           = true;
    asystoleFlag            = false;
    newRr                   = RR_INVALID;

    for (Int i = 0; i < RR_BUFFER_LENGTH; i++)
    {
        rrBuffer[i] = RR_INVALID;
    }

    isInitiated = true;
}

void HrAlg::HrAlgMain(struct HrAlgStrIn* HrAlgIn, struct HrAlgStrOut* HrAlgOut)
{
    isInitiated = false;

    rrCounter++;
    timeCounter++;

    if (HrAlgIn->detectDelay)
    {
        if (firstQrs)
        {
            firstQrs = false;
        }
        else
        {
            firstLearning = false;

            newRr = rrCounter - HrAlgIn->detectDelay;

            if (firstRr)
            {
                firstRr = false;
                for (Int i = 0; i < RR_BUFFER_LENGTH; i++)
                {
                    rrBuffer[i] = newRr;
                }
            }
            else
            {
                for (Int i = 0; i < RR_BUFFER_LENGTH-1; i++)
                {
                    rrBuffer[i] = rrBuffer[i + 1];
                }
                rrBuffer[RR_BUFFER_LENGTH-1] = newRr;   //new value goes to last index
            }
        }

        if(asystoleFlag == true)
        {
            if(newRr>=60.0*SAMPLE_RATE/350 && newRr<=60.0*SAMPLE_RATE/200)
            {
                exitFromAsystoleCounter+=1;          //count beats to exit from asystole
            }
            else if(newRr>60.0*SAMPLE_RATE/200 && newRr<=60.0*SAMPLE_RATE/100)
            {
                exitFromAsystoleCounter+=2;          //count beats to exit from asystole
            }
            else if(newRr>60.0*SAMPLE_RATE/100 && newRr<=60.0*SAMPLE_RATE/40)
            {
                exitFromAsystoleCounter+=3;          //count beats to exit from asystole
            }
            else if(newRr>60.0*SAMPLE_RATE/40 && newRr<=60.0*SAMPLE_RATE/20)
            {
                exitFromAsystoleCounter+=4;          //count beats to exit from asystole
            }
            else if(newRr>60.0*SAMPLE_RATE/20 && newRr<=60.0*SAMPLE_RATE/15)
            {
                if(HrAlgIn->asystoleDelay>=4)
                    exitFromAsystoleCounter+=5;          //count beats to exit from asystole
            }



            if(exitFromAsystoleCounter>=25)    //exit from asystole
            {
                exitFromAsystoleCounter = 0;
                asystoleCounter = 0;
                asystoleFlag = false;
                firstQrs = true;
                firstRr = true;
            }
        }
        else
        {
            asystoleCounter = 0;
        }

        rrCounter = HrAlgIn->detectDelay;
    }
    else
    {
        if(asystoleFlag == false)
        {
            asystoleCounter++;

            Int asystoleDelay = 6 ;

            if (firstLearning)
            {
                asystoleDelay = 10 ;
            }
            else
            {
                if (HrAlgIn->asystoleDelay >= 3 && HrAlgIn->asystoleDelay < 10)
                {
                    asystoleDelay = HrAlgIn->asystoleDelay;
                }
                else if (HrAlgIn->asystoleDelay == 10)
                {
                    asystoleDelay = 9;
                }
                else
                {
                    asystoleDelay = 6;
                }
            }

            if (asystoleCounter >= asystoleDelay * SAMPLE_RATE)
            {
                asystoleFlag = true;
                if(firstLearning)
                {
                    firstLearning = false;
                }
                for (Int i = 0; i < RR_BUFFER_LENGTH; i++)
                {
                    rrBuffer[i] =RR_INVALID;
                }
            }
        }
    }

    if(asystoleFlag)
    {
        HrAlgOut->hrValue = 0;
        HrAlgOut->ecgLearning  = false;
    }
    else if(firstLearning)
    {
        HrAlgOut->hrValue = HR_INVALID;
        HrAlgOut->ecgLearning  = true;
    }
    else if(firstQrs || firstRr)
    {
        HrAlgOut->hrValue = HR_INVALID;
        HrAlgOut->ecgLearning  = false;
    }
    else
    {
        if(timeCounter>=SAMPLE_RATE)
        {
            HrAlgOut->hrValue = hrMeasure(true); //true to averaging, false to realtime hr
            HrAlgOut->ecgLearning  = false;
        }
    }

    //protect rrCounter from overflow when asystoleFlag is true.
    if(rrCounter>11*SAMPLE_RATE)
    {
        rrCounter = 11*SAMPLE_RATE ;
        exitFromAsystoleCounter = 0 ; //reset exitFromAsystoleCounter if there was an episode of qrs that was not long enough to exit from asystole
    }


    //reset timer every 1 second
    if(timeCounter>=SAMPLE_RATE)
    {
        timeCounter = 0 ;
    }
}

Int HrAlg::hrMeasure(bool hrAverage)
{
    Int rrSum = 0;
    Float rrMean = 0;
    Int hrValue = HR_INVALID;

    for (Int i = 0; i < RR_BUFFER_LENGTH; i++)
    {
        if(rrBuffer[i]==RR_INVALID)
        {
            hrValue = -2 ;      //For test, nabayad ettefagh beioftad
            return hrValue ;
        }
    }

    if(hrAverage)
    {
        if (rrBuffer[RR_BUFFER_LENGTH-1]>1.2*SAMPLE_RATE && rrBuffer[RR_BUFFER_LENGTH-2]>1.2*SAMPLE_RATE && rrBuffer[RR_BUFFER_LENGTH-3]>1.2*SAMPLE_RATE)
        {
            for (Int i = RR_BUFFER_LENGTH-4; i < RR_BUFFER_LENGTH; i++)
            {
                rrSum += rrBuffer[i];
            }
            rrMean = (Float)rrSum / 4;
        }
        else
        {
            Int rrMax,rrMin;
            rrMax = rrMin = rrBuffer[0] ;
            for (Int i = 0; i < RR_BUFFER_LENGTH; i++)
            {
                rrSum += rrBuffer[i];

                if(rrBuffer[i]>rrMax)
                {
                    rrMax = rrBuffer[i] ;
                }
                if(rrBuffer[i]<rrMin)
                {
                    rrMin = rrBuffer[i];
                }
            }
            rrSum = rrSum - rrMax - rrMin ;
            rrMean = (Float)rrSum / (RR_BUFFER_LENGTH-2);
        }
        hrValue = (Int)round(60.0 / (rrMean / SAMPLE_RATE));
    }
    else
    {
        hrValue = (Int)round(60.0 / ((Float)newRr / SAMPLE_RATE));
    }
    return hrValue;
}