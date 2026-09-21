#ifndef _ARRHYTHMIAALG_H_
#define _ARRHYTHMIAALG_H_

#include "../Other/Global.h"
#include "../ShockAlg/ShockAlg.h"

//Aalizadeh Macro
#define     BEAT_BUFFER_COUNT               32      // Do NOT decrease number
#define     FIRST_BEATS_REJECT_COUNT        2
#define     ARRHY_PER_MIN_UPDATE_TIME       2       //sec // (60/ARRHY_PER_MIN_UPDATE_TIME) should be integer
#define     ARRHY_PER_MIN_BUFF_COUNT        (60/ARRHY_PER_MIN_UPDATE_TIME)
#define     V_FIB_BUFFER_COUNT              4

struct ArrhythmiaAlgStrIn
{
    Int		ecgSample;              // sample rate should be 200 sample/sec and 1mV=200 means 5uV/LSB and pace code should be removed from signal
    Int     hrValue;                // value of HR from HrAlg
    bool    paceLabel;              // true when this sample is pace spike, be careful: pace code removed from ecgSample
    bool    paceDetectSetting;      // user selected pace detection setting. ON:true, OFF:false

    Int     delay;
    Int     beatType;
    Int     beatMatch;
    bool    pWaveFlag;

    bool	arrhythmiaOnOff[ECG_ARRHYTHMIA_SIZE];                                       //True: On, False: Off

    Int     vTachPvcs,vTachRate,vBradyPvcs,vBradyRate,multiformWindow,pvcPerMinCount;   //pvcBasedArrhythmia settings
    Int     extremeTachyRate,extremeBradyRate,tachyRate,bradyRate;                      //rateBasedArrhythmia settings
    Int     pausePerMinCount;                                                           //beatBasedArrhythmia settings
    Float   pauseThreshold;                                                             //beatBasedArrhythmia settings
    Int     aFibIrrEndTime;                                                             //aFibArrhythmia settings
};

struct ArrhythmiaAlgStrOut
{
    bool	arrhythmiaList[ECG_ARRHYTHMIA_SIZE];
    bool	arrhythmiaListSorted[ECG_ARRHYTHMIA_SIZE];
    Int		arrPerMinValue[ECG_ARR_PER_MIN_VALUE_SIZE];
};



class ArrhythmiaAlg
{
public:
    void ArrhythmiaAlgInit(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut);
    void ArrhythmiaAlgMain(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut);

private:
    bool	isInitiated = false;

    void arrhythmiaAlarmChain(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut);

    void updateBeatBuffers(Int newRr, Int beatType, Int beatMatch, bool pWaveFlag);
    void updateTempCounters(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut);

    void measureArrhyPerMinute(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn,ArrhythmiaAlgStrOut *ArrhythmiaAlgOut);

    void pvcBasedArrhythmiaDetection(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut);
    void rateBasedArrhythmiaDetection(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut);
    void beatBasedArrhythmiaDetection(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut);
    void vFibArrhythmiaDetection(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut);
    void aFibArrhythmiaDetection(struct ArrhythmiaAlgStrIn* ArrhythmiaAlgIn, struct ArrhythmiaAlgStrOut* ArrhythmiaAlgOut);

    bool checkBigeminy();
    bool checkTrigeminy();
    bool checkCouplet();
    bool checkPvc();
    bool checkVTach(Int vTachPvcs,Int vTachRate);
    bool checkNonsusVTach(Int vTachPvcs,Int vTachRate);
    bool checkVentRhythm(Int vBradyPvcs,Int vBradyRate,Int vTachRate);
    bool checkVentBrady(Int vBradyPvcs,Int vBradyRate);
    bool checkRunPvcs(Int vBradyPvcs,Int vTachRate);
    bool checkRonT(Int hrValue);
    bool checkMultiformPvc(Int multiformWindow);
    bool checkPvcPerMinute(Int pvcPerMinuteValue,Int pvcPerMinCount);

    bool checkExtremeTachy(Int hrValue, Int extremeTachyRate);
    bool checkExtremeBrady(Int hrValue, Int extremeBradyRate);
    bool checkTachy(Int hrValue, Int tachyRate);
    bool checkBrady(Int hrValue, Int bradyRate);
    bool checkAsystole(Int hrValue);

    bool checkMissedBeat(Int hrValue);
    bool checkPause(Float pauseThreshold);
    bool checkPausePerMinute(Int pausePerMinuteValue,Int pausePerMinCount);
    Int  checkPncPnp(Int hrValue);

    Int  checkIrregular(Int hrValue, Int aFibIrrEndTime, Int lastIrregular);
    Int  checkAFib(Int hrValue, Int aFibIrrEndTime, Int lastAFib);

    Int sampleCounter,firstBeatCounter;
    Int rrBuffer[BEAT_BUFFER_COUNT],beatTypeBuffer[BEAT_BUFFER_COUNT],beatMatchBuffer[BEAT_BUFFER_COUNT],pWaveFlagBuffer[BEAT_BUFFER_COUNT];
    Int tempPvcCounter,tempPauseCounter,tempVpbCounter,tempCoupletCounter,tempMissedBeatCounter,tempRonTCounter,tempPncCounter,tempPnpCounter;
    Int tempPvcBuffer[ARRHY_PER_MIN_BUFF_COUNT],tempPauseBuffer[ARRHY_PER_MIN_BUFF_COUNT],tempVpbBuffer[ARRHY_PER_MIN_BUFF_COUNT],tempCoupletBuffer[ARRHY_PER_MIN_BUFF_COUNT],tempMissedBeatBuffer[ARRHY_PER_MIN_BUFF_COUNT],tempROnTBuffer[ARRHY_PER_MIN_BUFF_COUNT],tempPncBuffer[ARRHY_PER_MIN_BUFF_COUNT],tempPnpBuffer[ARRHY_PER_MIN_BUFF_COUNT];
    Int timeCounterArrhyPerMinute,bufferIndexArrhyPerMinute;

    Int paceCounterCurrentBeat,paceCountPreviousBeat;

    Word timeCounterIrregularEnd,timeCounterAFibEnd;

    bool vFibLabelBuffer[V_FIB_BUFFER_COUNT]; // buffer length = 4 if ECG_LENGTH_SEC==4 in shockAlg

    //VF from ShockAlg -- AED
    ShockAlg            Shock;
    ShockAlgStrIn		ShockAlgIn;
    ShockAlgStrOut		ShockAlgOut;

};

#endif
