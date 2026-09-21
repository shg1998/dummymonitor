#ifndef ESMN_H
#define ESMN_H
#include "types.h"
#include <QObject>

namespace EnumSMN
{
Q_NAMESPACE


struct CentralObject_ECG
{
    QVector<QVector<ECG_DATA_TYPE>> Signal;
    int heartRate;
    int pvc;
    QVector<int> stValue;
    int gain;
    int lead;
    int filter;
    int wire;

};
struct CentralObject_SPO2
{
    QVector<SPO2_DATA_TYPE> Signal;
    int spo2;
    int pr;
    int pi;
    int pvi;
};
struct CentralObject_NIBP
{
    int sys;
    int dia;
    int map;
};
struct CentralObject_RESP
{
    QVector<RESP_DATA_TYPE> Signal;
    int respRate;
    int apnea;

};
struct CentralObject_TEMP
{
    int t1;
    int t2;

};
struct CentralObject_IBP
{
    QVector<IBP_DATA_TYPE> Signal;
    int sys;
    int dia;
    int map;
};



struct CentralObject
{
    CentralObject_ECG ecg;
    CentralObject_SPO2 spo2;
    CentralObject_NIBP nibp;
    CentralObject_RESP resp;
    CentralObject_TEMP temp;
    CentralObject_IBP ibp1;
    CentralObject_IBP ibp2;
    CentralObject_IBP ibp3;
    CentralObject_IBP ibp4;
};
enum SMN_GENERAL
{
    SMN_GENERAL_CHANGE_REQUEST = 100,
    SMN_GENERAL_END_CODE,
    SMN_GENERAL_CHANNEL_NUMBER,
    SMN_GENERAL_ANESTHESIA_GAS_NUMBER,
    SMN_GENERAL_SENDING_DATA_ONE_TIME,
    SMN_GENERAL_SENDING_DATA_PERIODICALLY,
    SMN_GENERAL_STOPPING_PERIODIC,
    SMN_GENERAL_SENDING_ALARM,
    SMN_GENERAL_STOPING_ALARM,
    SMN_GENERAL_NUMBER_SUBSYSTEM,
    SMN_GENERAL_LENGTH_TCP,
    SMN_GENERAL_COUNTER_TCP,
    SMN_GENERAL_RECEIVING,
    SMN_GENERAL_BEDSIDE_ALARM,
    SMN_GENERAL_SIZE
};

enum SMN_SETTING
{
    SMN_SETTING_PATIENT_NAME = 200,
    SMN_SETTING_BED_NO,
    SMN_SETTING_DEVICE_MODEL,
    SMN_SETTING_HOSPITAL_NAME,
    SMN_SETTING_PATIENT_ID,
    SMN_SETTING_WARD_NAME,
    SMN_SETTING_NAME_DOCTOR,
    SMN_SETTING_PATIENT_GENDER,
    SMN_SETTING_PATIENT_WEIGHT,
    SMN_SETTING_PATIENT_HEIGHT,
    SMN_SETTING_DATE,
    SMN_SETTING_TIME,
    SMN_SETTING_ALARM_OCCURRENCE,
    SMN_SETTING_ALARM_ONOFF,
    SMN_SETTING_SYSTEM_MODE,
    SMN_SETTING_BIRTHDAY,
    SMN_SETTING_SENDING_MESSAGE,
    SMN_SETTING_ADJUSTED_ALARM,
    SMN_SETTING_SENDING_FLAG,
    SMN_SETTING_DATE_DISPLAY,
    SMN_SETTING_NETWORK_CONNECTION,
    SMN_SETTING_NAME_ACCESSPOINT,
    SMN_SETTING_TREND_DATE,
    SMN_SETTING_HR_SOURCE,
    SMN_SETTING_NURSE_CALL,
    SMN_SETTING_ST_REQUEST,
    SMN_SETTING_ALARM_RECORD,
    SMN_SETTING_SIGNAL_SPEED,
    SMN_SETTING_ALARM_ONOFF_LEVEL,
    SMN_SETTING_MODULE_ACTIVATION,
    SMN_SETTING_SIZE
};

enum SMN_PARAMETER
{
    SMN_PARAMETER_HR = 300,
    SMN_PARAMETER_PR,
    SMN_PARAMETER_RR,
    SMN_PARAMETER_SPO2,
    SMN_PARAMETER_TEMPERATURE,
    SMN_PARAMETER_NIBP_SYS,
    SMN_PARAMETER_NIBP_DIA,
    SMN_PARAMETER_NIBP_MAP,
    SMN_PARAMETER_NIBP_PULSE,
    SMN_PARAMETER_IBP_SYS,
    SMN_PARAMETER_IBP_DIA,
    SMN_PARAMETER_IBP_MAP,
    SMN_PARAMETER_AWRR,
    SMN_PARAMETER_ETCO2,
    SMN_PARAMETER_FICO2,
    SMN_PARAMETER_ETO2,
    SMN_PARAMETER_FIO2,
    SMN_PARAMETER_ETN2O,
    SMN_PARAMETER_FIN2O,
    SMN_PARAMETER_ETAX,
    SMN_PARAMETER_FIAX,
    SMN_PARAMETER_ATM,
    SMN_PARAMETER_CSI,
    SMN_PARAMETER_BS,
    SMN_PARAMETER_SQI,
    SMN_PARAMETER_EMG,
    SMN_PARAMETER_PVC,
    SMN_PARAMETER_ST,
    SMN_PARAMETER_PI,
    SMN_PARAMETER_PVI,
    SMN_PARAMETER_SPOC,
    SMN_PARAMETER_SPCO,
    SMN_PARAMETER_SPMET,
    SMN_PARAMETER_SPHB,
    SMN_PARAMETER_BLOOD_GLUCOSE,
    SMN_PARAMETER_MULTI_ST_LEAD_I,
    SMN_PARAMETER_MULTI_ST_LEAD_II,
    SMN_PARAMETER_MULTI_ST_LEAD_III,
    SMN_PARAMETER_MULTI_ST_LEAD_AVR,
    SMN_PARAMETER_MULTI_ST_LEAD_AVF,
    SMN_PARAMETER_MULTI_ST_LEAD_AVL,
    SMN_PARAMETER_MULTI_ST_LEAD_V1,
    SMN_PARAMETER_MULTI_ST_LEAD_V2,
    SMN_PARAMETER_MULTI_ST_LEAD_V3,
    SMN_PARAMETER_MULTI_ST_LEAD_V4,
    SMN_PARAMETER_MULTI_ST_LEAD_V5,
    SMN_PARAMETER_MULTI_ST_LEAD_V6,
    SMN_PARAMETERS_SIZE
};

enum SMN_SIGNAL
{
    SMN_SIGNAL_SEQ_NO = 400,
    SMN_SIGNAL_SAMPLE_RATE,
    SMN_SIGNAL_DATE,
    SMN_SIGNAL_START_TIME,
    SMN_SIGNAL_END_TIME,
    SMN_SIGNAL_UPPER_LIMIT,
    SMN_SIGNAL_LOWER_LIMIT,
    SMN_SIGNAL_SPECIFIES_NUMBER_BYTES,
    SMN_SIGNAL_ECG,
    SMN_SIGNAL_RESP,
    SMN_SIGNAL_SPO2,
    SMN_SIGNAL_IBP,
    SMN_SIGNAL_CO2,
    SMN_SIGNAL_O2,
    SMN_SIGNAL_N2O,
    SMN_SIGNAL_ISO,
    SMN_SIGNAL_DES,
    SMN_SIGNAL_HAL,
    SMN_SIGNAL_SEV,
    SMN_SIGNAL_ENF,
    SMN_SIGNAL_EEG,
    SMN_SIGNAL_SIZE
};

enum SMN_ALARM
{
    SMN_ALARM_HR = 500,
    SMN_ALARM_PR,
    SMN_ALARM_RR,
    SMN_ALARM_SPO2,
    SMN_ALARM_APNEA,
    SMN_ALARM_TEMP,
    SMN_ALARM_NIBP_SYS,
    SMN_ALARM_NIBP_DIA,
    SMN_ALARM_NIBP_MAP,
    SMN_ALARM_IBP_SYS,
    SMN_ALARM_IBP_DIA,
    SMN_ALARM_IBP_MAP,
    SMN_ALARM_AWRR,
    SMN_ALARM_ETCO2,
    SMN_ALARM_FICO2,
    SMN_ALARM_ETO2,
    SMN_ALARM_FIO2,
    SMN_ALARM_ETN2O,
    SMN_ALARM_FIN2O,
    SMN_ALARM_ETAX,
    SMN_ALARM_FIAX,
    SMN_ALARM_CSI,
    SMN_ALARM_BS,
    SMN_ALARM_SQI,
    SMN_ALARM_EMG,
    SMN_ALARM_DT,
    SMN_ALARM_SIZE
};

enum SMN_UNIT
{
    SMN_UNIT_MODULE_SELECT = 600,
    SMN_UNIT_MMHG,
    SMN_UNIT_KPA,
    SMN_UNIT_V,
    SMN_UNIT_MBAR,
    SMN_UNIT_C,
    SMN_UNIT_F,
    SMN_UNIT_KG,
    SMN_UNIT_GR,
    SMN_UNIT_POUND,
    SMN_UNIT_BPM,
    SMN_UNIT_BRPM,
    SMN_UNIT_PERCENT,
    SMN_UNIT_M,
    SMN_UNIT_CM,
    SMN_UNIT_MM,
    SMN_UNIT_INCH,
    SMN_UNIT_SEC,
    SMN_UNIT_G_DL,
    SMN_UNIT_ML_DL,
    SMN_UNIT_MG_DL,
    SMN_UNIT_SIZE
};

enum SMN_ECG
{
    SMN_ECG_MODULE = 1000,
    SMN_ECG_LEAD,
    SMN_ECG_FILTER,
    SMN_ECG_GAIN,
    SMN_ECG_HR_AVE,
    SMN_ECG_PACED,
    SMN_ECG_TREND,
    SMN_ECG_GAIN_AUTO,
    SMN_ECG_ERROR_MSG1,
    SMN_ECG_ERROR_MSG2,
    SMN_ECG_LEAD_TYPE,
    SMN_ECG_LEAD_PRIMARY,
    SMN_ECG_LEAD_SECONDARY,
    SMN_ECG_VTRATE,
    SMN_ECG_TACHRATE,
    SMN_ECG_BRDYRATE,
    SMN_ECG_VTCOUNT,
    SMN_ECG_RUNCOUNT,
    SMN_ECG_TACHCOUNT,
    SMN_ECG_BRDYCOUNT,
    SMN_ECG_PVCSCOUNT,
    SMN_ECG_ISO_POS,
    SMN_ECG_ST_POS,
    SMN_ECG_ST_EVENTDURATION,
    SMN_ECG_ST_ALARM_LOW,
    SMN_ECG_ST_ALARM_HIGH,
    SMN_ECG_ARRHYTHMIA,
    SMN_ECG_ARR_ISRELEARN,
    SMN_ECG_ST_ISACTIVE,
    SMN_ECG_ST_ISALMONOFF,
    SMN_ECG_ST_ISRELEARN,
    SMN_ECG_ST_ISALARMMSG,
    SMN_ECG_ARR_ISACTIVE,
    SMN_ECG_ISCALIB,
    SMN_ECG_ISARRASYS,
    SMN_ECG_ISBEAT,
    SMN_ECG_LEADTYPE,
    SMN_ECG_SIZE
};

enum SMN_SPO2
{
    SMN_SPO2_MODULE = 1100,
    SMN_SPO2_RESPONSE,
    SMN_SPO2_SENSITIVITY,
    SMN_SPO2_GAIN,
    SMN_SPO2_AVERAGE_TIME,
    SMN_SPO2_ALARM,
    SMN_SPO2_PI,
    SMN_SPO2_PVI,
    SMN_SPO2_SPOC,
    SMN_SPO2_SPCO,
    SMN_SPO2_SPMET,
    SMN_SPO2_SPHB,
    SMN_SPO2_PRI,
    SMN_SPO2_PULSERATE,
    SMN_SPO2_SIZE
};

enum SMN_RESP
{
    SMN_RESP_MODULE = 1200,
    SMN_RESP_LEAD,
    SMN_RESP_GAIN,
    SMN_RESP_APNEA,
    SMN_RESP_ALARM,
    SMN_RESP_SIZE
};

enum SMN_TEMP
{
    SMN_TEMP_MODULE = 1300,
    SMN_TEMP_SIZE
};

enum SMN_IBP
{
    SMN_IBP_MODULE = 1400,
    SMN_IBP_ZERO,
    SMN_IBP_COF,
    SMN_IBP_LABEL,
    SMN_IBP_SCALE,
    SMN_IBP_FILTER,
    SMN_IBP_PPV_MEASUREMENT,
    SMN_IBP_ART,
    SMN_IBP_ADJUST_SCALE,
    SMN_IBP_SIZE
};

enum SMN_CO2
{
    SMN_CO2_MODULE = 1500,
    SMN_CO2_SCALE,
    SMN_CO2_GAS_UNIT,
    SMN_CO2_WAVE_FORM,
    SMN_CO2_SCALE_UNIT,
    SMN_CO2_FILL_SIGNAL,
    SMN_CO2_WORK_MODE,
    SMN_CO2_GAS_ALARM,
    SMN_CO2_ET_ALARM,
    SMN_CO2_FI_ALARM,
    SMN_CO2_AWRR,
    SMN_CO2_APNEA,
    SMN_CO2_AGENT,
    SMN_CO2_ACTIVATION,
    SMN_CO2_SIZE
};

enum SMN_ARRHYTHMIA
{
    SMN_ARRHYTHMIA_MODULE = 1600,
    SMN_ARRHYTHMIA_MONITOR,
    SMN_ARRHYTHMIA_ANALYSIS,
    SMN_ARRHYTHMIA_ASYSTOLE,
    SMN_ARRHYTHMIA_VFIB,
    SMN_ARRHYTHMIA_VTAC,
    SMN_ARRHYTHMIA_RUN,
    SMN_ARRHYTHMIA_AIVR,
    SMN_ARRHYTHMIA_COUPLET,
    SMN_ARRHYTHMIA_BIGEMINY,
    SMN_ARRHYTHMIA_TRIGEMINY,
    SMN_ARRHYTHMIA_TACHY,
    SMN_ARRHYTHMIA_BRADY,
    SMN_ARRHYTHMIA_AFIB,
    SMN_ARRHYTHMIA_PAUS,
    SMN_ARRHYTHMIA_FREQUENT_PVC,
    SMN_ARRHYTHMIA_R_ON_T,
    SMN_ARRHYTHMIA_MULTIFORM_PVC,
    SMN_ARRHYTHMIA_PNC,
    SMN_ARRHYTHMIA_PNP,
    SMN_ARRHYTHMIA_SIZE
};

enum SMN_ST
{
    SMN_ST_MODULE = 1700,
    SMN_ST_ANALYSIS,
    SMN_ST_EVENT_DURATION,
    SMN_ST_RELEARN_ANALYSIS,
    SMN_ST_MULTI_ST,
    SMN_ST_ALARM,
    SMN_ST_SIZE
};

enum SMN_NIBP
{
    SMN_NIBP_MODULE = 1800,
    SMN_NIBP_COMMAND,
    SMN_NIBP_MANUAL_AUTO,
    SMN_NIBP_SIZE
};

enum SMN_RECORDER
{
    SMN_RECORDER_MODULE = 1900,
    SMN_RECORDER_SIGNAL,
    SMN_RECORDER_PARAMETER,
    SMN_RECORDER_LEN,
    SMN_RECORDER_SIZE
};

enum SMN_BFI
{
    SMN_BFI_MODULE = 2000,
    SMN_BFI_SCALE,
    SMN_BFI_ALARM,
    SMN_BFI_SIZE
};

enum SMN_BEDTOBED
{
    SMN_BEDTOBED_LEN = 3000,
    SMN_BEDTOBED_CENTRAL_TO_BEDSIDE,
    SMN_BEDTOBED_SIZE
};
enum SMN_ECGLEADTYPE
{
    SMN_ECGLEAD_I = 0,
    SMN_ECGLEAD_II,
    SMN_ECGLEAD_III,
    SMN_ECGLEAD_V1,
    SMN_ECGLEAD_AVR,
    SMN_ECGLEAD_AVL,
    SMN_ECGLEAD_AVF,
    SMN_ECGLEAD_V2,
    SMN_ECGLEAD_V3,
    SMN_ECGLEAD_V4,
    SMN_ECGLEAD_V5,
    SMN_ECGLEAD_V6,
    SMN_ECGLEAD_TYPE_SIZE
};

Q_ENUM_NS(SMN_GENERAL);
Q_ENUM_NS(SMN_SETTING);
Q_ENUM_NS(SMN_PARAMETER);
Q_ENUM_NS(SMN_SIGNAL);
Q_ENUM_NS(SMN_ALARM);
Q_ENUM_NS(SMN_UNIT);
Q_ENUM_NS(SMN_ECG);
Q_ENUM_NS(SMN_SPO2);
Q_ENUM_NS(SMN_RESP);
Q_ENUM_NS(SMN_TEMP);
Q_ENUM_NS(SMN_IBP);
Q_ENUM_NS(SMN_CO2);
Q_ENUM_NS(SMN_ARRHYTHMIA);
Q_ENUM_NS(SMN_ST);
Q_ENUM_NS(SMN_NIBP);
Q_ENUM_NS(SMN_RECORDER);
Q_ENUM_NS(SMN_BFI);
Q_ENUM_NS(SMN_BEDTOBED);
Q_ENUM_NS(SMN_ECGLEADTYPE);
}
#endif // ESMN_H



/*

    ECG CHECK LA=1
    ECG CHECK RA
    ECG CHECK LL
    ECG CHECK LEADS
    ECG SIGNAL WEAK
    ECG CHECK C
    ECG CHECK RL
    ECG CHECK RL OR ALL
    ECG CHECK LL OR ALL
    ECG CHECK LA OR ALL
    ECG CHECK RA OR ALL
    ECG NOISE

    ECG ASYSTOLE=51
    ECG NO CABLE
    ECG DEFECT
    HR TOO LOW
    HR TOO HIGH
    HR LOW
    HR HIGH
    ECG CHECK C2
    ECG CHECK C3
    ECG CHECK C4
    ECG CHECK C5
    ECG CHECK C6
    ECG CHECK C?

    ASYSTOLE ARRHYTHMIA=101
    VFIB ARRHYTHMIA
    VTAC ARRHYTHMIA
    RUN ARRHYTHMIA
    AIVR ARRHYTHMIA
    COUPLET ARRHYTHMIA
    BIGEMINY ARRHYTHMIA
    TRIGEMINY ARRHYTHMIA
    TACHY ARRHYTHMIA
    BRADY ARRHYTHMIA
    AFIB ARRHYTHMIA
    PAUS ARRHYTHMIA
    FREQUENT PVCs
    RELEARN
    CAN NOT LEARN
    ECG NOISE
    ST HIGH
    ST LOW
    ST OUT OF RANGE HIGH
    ST OUT OF RANGE LOW

    T1 TOO LOW=201
    T2 TOO LOW
    DT TOO LOW
    T1 TOO HIGH
    T2 TOO HIGH
    DT TOO HIGH
    T1 LOW
    T2 LOW
    DT LOW
    T1 HIGH
    T2 HIGH
    DT HIGH

    SPO2 PROBE DEFECT=301
    SPO2 NO PROBE
    SPO2 PROBE OFF
    SPO2 DEFECT
    SPO2 CHECK PROBE
    SPO2 AMBIENT LIGHT
    SPO2 SEARCH
    SPO2 ASYSTOLE
    SPO2 SIGNAL WEAK
    SPO2 REPLACE CABLE
    SPO2 REPLACE SENSOR
    SPO2 CHECK SENSOR
    RAINBOW HARDWARE FAIL
    SPO2 LOW SIGNAL IQ
    SPO2 LOW PR CONFIDENCE
    SPO2 LOW PI CONFIDENCE
    SPO2 LOW PVI CONFIDENCE
    SPO2 LOW SPCO CONFIDENCE
    SPO2 LOW SPOC CONFIDENCE
    SPO2 LOW SPMET CONFIDENCE
    SPO2 LOW SPHB CONFIDENCE
    SPO2 DEMO MODE RUN
    SPO2 CABLE DEFECT
    SPO2 SENSOR DEFECT
    SPO2 AD SENSOR DEFECT
    SPO2 NO SENSOR
    SPO2 NO AD SENSOR
    SPO2 REPLACE AD SENSOR
    SPO2 ONLY MODE
    SPO2 CABLE NEAR EXPIRE
    SPO2 SENSOR NEAR EXPIRE
    SPO2 AD SENSOR NEAR EXPIRE

    SPO2 VALUE ALARM=351
        %SPO2 TOO LOW
            PR TOO LOW
                PI TOO LOW
                    PVI TOO LOW
                        SPCO TOO LOW
                            SPOC TOO LOW
                                SPMET TOO LOW
                                    SPHB TOO LOW
        %SPO2 TOO HIGH
            PR TOO HIGH
                PI TOO HIGH
                    PVI TOO HIGH
                        SPCO TOO HIGH
                            SPOC TOO HIGH
                                SPMET TOO HIGH
                                    SPHB TOO HIGH
        %SPO2 LOW
            PR LOW
                PI LOW
                    PVI LOW
                        SPCO LOW
                            SPOC LOW
                                SPMET LOW
                                    SPHB LOW
        %SPO2 HIGH
            PR HIGH
                PI HIGH
                    PVI HIGH
                        SPCO HIGH
                            SPOC HIGH
                                SPMET HIGH
                                    SPHB HIGH
                                        ORI TOO LOW
                                            ORI TOO HIGH
                                                ORI LOW
                                                    ORI HIGH
                                                        RESP CHECK LEADS
                                                            RESP DEFECT
                                                                RESP APNEA
                                                                    RR TOO LOW
                                                                        RR TOO HIGH
                                                                            RR LOW
                                                                                RR HIGH
                                                                                    NIBP MODE ERROR
                                                                                        NIBP SELF TEST FALLED
                                                                                            NIBP LOOSE CUFF
                                                                                                NIBP AIR LEAK
                                                                                                    NIBP AIR PRESSURE ERROR
                                                                                                        NIBP SIGNAL WEAK
                                                                                                            NIBP RANGE EXCEED
                                                                                                                NIBP EXCESSIVE MOTION
                                                                                                                    NIBP OVER PRESSURE SENS
                                                                                                                        NIBP SIGNAL SATURATED
                                                                                                                            NIBP PNEUMATIC LEAK
                                                                                                                                NIBP SYSTEM FAILURE
                                                                                                                                    NIBP TIME OUT
                                                                                                                                        NIBP NO MODULE
                                                                                                                                            NIBP LOW BATTERY
                                                                                                                                                NIBP MODULE DEFECT
                                                                                                                                                    NIBP MODULE ERROR
                                                                                                                                                        NIBP PACKET ERROR
                                                                                                                                                            NIBP STOP PRESSED
                                                                                                                                                                NIBP STOP ERROR
                                                                                                                                                                    NIBP LEAKAGE OK
                                                                                                                                                                        NIBP SYS TOO LOW
                                                                                                                                                                            NIBP DIA TOO LOW
                                                                                                                                                                                NIBP MAP TOO LOW
                                                                                                                                                                                    NIBP SYS TOO HIGH
                                                                                                                                                                                        NIBP DIA TOO HIGH
                                                                                                                                                                                            NIBP MAP TOO HIGH
                                                                                                                                                                                                NIBP SYS LOW
                                                                                                                                                                                                    NIBP DIA LOW
                                                                                                                                                                                                        NIBP MAP LOW
                                                                                                                                                                                                            NIBP SYS HIGH
                                                                                                                                                                                                                NIBP DIA HIGH
                                                                                                                                                                                                                    NIBP MAP HIGH
                                                                                                                                                                                                                        WAKEUP AT
                                                                                                                                                                                                                            IBP1 NO SENSOR
                                                                                                                                                                                                                                IBP1 ADJUST SCALE
                                                                                                                                                                                                                                    IBP1 STATIC PRESSURE
                                                                                                                                                                                                                                        IBP1 SEARCH
                                                                                                                                                                                                                                            IBP1 DEFECT
                                                                                                                                                                                                                                                IBP1 SYS TOO LOW
                                                                                                                                                                                                                                                    IBP1 DIA TOO LOW
                                                                                                                                                                                                                                                        IBP1 MEAN TOO LOW
                                                                                                                                                                                                                                                            IBP1 PULSE TOO LOW
                                                                                                                                                                                                                                                                IBP1 SYS TOO HIGH
                                                                                                                                                                                                                                                                    IBP1 DIA TOO HIGH
                                                                                                                                                                                                                                                                        IBP1 MEAN TOO HIGH
                                                                                                                                                                                                                                                                            IBP1 PULSE TOO HIGH
                                                                                                                                                                                                                                                                                IBP1 SYS LOW
                                                                                                                                                                                                                                                                                    IBP1 DIA LOW
                                                                                                                                                                                                                                                                                        IBP1 MEAN LOW
                                                                                                                                                                                                                                                                                            IBP1 PULSE LOW
                                                                                                                                                                                                                                                                                                IBP1 SYS HIGH
                                                                                                                                                                                                                                                                                                    IBP1 DIA HIGH
                                                                                                                                                                                                                                                                                                        IBP1 MEAN HIGH
                                                                                                                                                                                                                                                                                                            IBP1 PULSE HIGH
                                                                                                                                                                                                                                                                                                                IBP1 NO SENSOR UNABLE TO ZERO
                                                                                                                                                                                                                                                                                                                    IBP1 ZERO IN PROGRESS
                                                                                                                                                                                                                                                                                                                        IBP1 UNSTABLE PRESSURE UNABLE TO ZE
                                                                                                                                                                                                                                                                                                                            IBP1 OVER RANGE FAILED ZEROING
                                                                                                                                                                                                                                                                                                                                IBP1 ZERO OK
                                                                                                                                                                                                                                                                                                                                    IBP1 NO SENSOR UNABLE TO CALIB
                                                                                                                                                                                                                                                                                                                                        IBP1 CALIB IN PROGRESS
                                                                                                                                                                                                                                                                                                                                            IBP1 UNSTABLE PRESSURE UNABLE TO CA
                                                                                                                                                                                                                                                                                                                                                IBP1 OVER RANGE FAILED CALIB
                                                                                                                                                                                                                                                                                                                                                    IBP1 CALIB OK
                                                                                                                                                                                                                                                                                                                                                        IBP1 CATHETER DISCONNECT
                                                                                                                                                                                                                                                                                                                                                            IBP2 NO SENSOR
                                                                                                                                                                                                                                                                                                                                                                IBP2 ADJUST SCALE
                                                                                                                                                                                                                                                                                                                                                                    IBP2 STATIC PRESSURE
                                                                                                                                                                                                                                                                                                                                                                        IBP2 SEARCH
                                                                                                                                                                                                                                                                                                                                                                            IBP2 DEFECT
                                                                                                                                                                                                                                                                                                                                                                                IBP2 SYS TOO LOW
                                                                                                                                                                                                                                                                                                                                                                                    IBP2 DIA TOO LOW
                                                                                                                                                                                                                                                                                                                                                                                        IBP2 MEAN TOO LOW
                                                                                                                                                                                                                                                                                                                                                                                            IBP2 PULSE TOO LOW
                                                                                                                                                                                                                                                                                                                                                                                                IBP2 SYS TOO HIGH
                                                                                                                                                                                                                                                                                                                                                                                                    IBP2 DIA TOO HIGH
                                                                                                                                                                                                                                                                                                                                                                                                        IBP2 MEAN TOO HIGH
                                                                                                                                                                                                                                                                                                                                                                                                            IBP2 PULSE TOO HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                IBP2 SYS LOW
                                                                                                                                                                                                                                                                                                                                                                                                                    IBP2 DIA LOW
                                                                                                                                                                                                                                                                                                                                                                                                                        IBP2 MEAN LOW
                                                                                                                                                                                                                                                                                                                                                                                                                            IBP2 PULSE LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                IBP2 SYS HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                    IBP2 DIA HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                        IBP2 MEAN HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                            IBP2 PULSE HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                IBP2 NO SENSOR, UNABLE TO ZERO
        IBP2 ZERO IN PROGRESS
            IBP2 UNSTABLE PRESSURE, UNABLE TO Z
        IBP2 OVER RANGE, FAILED ZEROING
        IBP2 ZERO OK
            IBP2 NO SENSOR, UNABLE TO CALIB
        IBP2 CALIB IN PROGRESS
            IBP2 UNSTABLE PRESSURE, UNABLE TO C
        IBP2 OVER RANGE, FAILED CALIB
        IBP2 CALIB OK
            IBP2 CATHETER DISCONNECT
                IBP3 NO SENSOR
                    IBP3 ADJUST SCALE
                        IBP3 STATIC PRESSURE
                            IBP3 SEARCH
                                IBP3 DEFECT
                                    IBP3 SYS TOO LOW
                                        IBP3 DIA TOO LOW
                                            IBP3 MEAN TOO LOW
                                                IBP3 PULSE TOO LOW
                                                    IBP3 SYS TOO HIGH
                                                        IBP3 DIA TOO HIGH
                                                            IBP3 MEAN TOO HIGH
                                                                IBP3 PULSE TOO HIGH
                                                                    IBP3 SYS LOW
                                                                        IBP3 DIA LOW
                                                                            IBP3 MEAN LOW
                                                                                IBP3 PULSE LOW
                                                                                    IBP3 SYS HIGH
                                                                                        IBP3 DIA HIGH
                                                                                            IBP3 MEAN HIGH
                                                                                                IBP3 PULSE HIGH
                                                                                                    IBP3 NO SENSOR, UNABLE TO ZERO
        IBP3 ZERO IN PROGRESS
            IBP3 UNSTABLE PRESSURE, UNABLE TO Z
        IBP3 OVER RANGE, FAILED ZEROING
        IBP3 ZERO OK
            IBP3 NO SENSOR, UNABLE TO CALIB
        IBP3 CALIB IN PROGRESS
            IBP3 UNSTABLE PRESSURE, UNABLE TO C
        IBP3 OVER RANGE,  FAILED CALIB
        IBP3 CALIB OK
            IBP3 CATHETER DISCONNECT
                IBP4 NO SENSOR
                    IBP4 ADJUST SCALE
                        IBP4 STATIC PRESSURE
                            IBP4 SEARCH
                                IBP4 DEFECT
                                    IBP4 SYS TOO LOW
                                        IBP4 DIA TOO LOW
                                            IBP4 MEAN TOO LOW
                                                IBP4 PULSE TOO LOW
                                                    IBP4 SYS TOO HIGH
                                                        IBP4 DIA TOO HIGH
                                                            IBP4 MEAN TOO HIGH
                                                                IBP4 PULSE TOO HIGH
                                                                    IBP4 SYS LOW
                                                                        IBP4 DIA LOW
                                                                            IBP4 MEAN LOW
                                                                                IBP4 PULSE LOW
                                                                                    IBP4 SYS HIGH
                                                                                        IBP4 DIA HIGH
                                                                                            IBP4 MEAN HIGH
                                                                                                IBP4 PULSE HIGH
                                                                                                    IBP4 NO SENSOR, UNABLE TO ZERO
        IBP4 ZERO IN PROGRESS
            IBP4 UNSTABLE PRESSURE, UNABLE TO Z
        IBP4 OVER RANGE, FAILED ZEROING
        IBP4 ZERO OK
            IBP4 NO SENSOR, UNABLE TO CALIB
        IBP4 CALIB IN PROGRESS
            IBP4 UNSTABLE PRESSURE, UNABLE TO C
        IBP4 OVER RANGE, FAILED CALIB
        IBP4 CALIB OK
            IBP4 CATHETER DISCONNECT
                CO2 SYSTEM FAULT #1
    CO2 SYSTEM FAULT #2
    CO2 SYSTEM FAULT #3
    CO2 SYSTEM FAULT #4
    CO2 COMMUNICATION ERROR
        CO2 INVALID AMBIENT PRESSURE
            CO2 INVALID AMBIENT TEMPERATURE
                CO2 NO SENSOR
                    CO2 SENSOR STANDBY MODE
                        CO2 ZERO REFERENCE CALIB REQUIR
                            CO2 ACCURACY INVALID, PLEASE ZE
        CO2 UNABLE TO ZERO, SENSOR WARM
        CO2 NO ADAPTER
            CO2 REPLACE ADAPTER
                CO2 UNABLE TO ZERO, NO ADAPTER
        CO2 INVALID
            CO2 RESP APNEA
                N2O INVALID
                    AGENT MIXTURE
                        AGENT INVALID
                            AGENT UNRELIABLE
                                AGENT UNRELIABLE, CALIB REQUIRE
            O2 SENSOR LOW
                O2 INVALID
                    O2 PORT FAILURE
                        REPLACE O2 SENSOR
                            ROOM AIR O2 CALIB REQUIRED
                                O2 SENSOR ERROR
                                    SAMPLING LINE CLOGGED
                                        CHECK SAMPLING LINE
                                            ZEROING IN PROGRESS
                                                O2 SPAN CALIB REQUIRED
                                                    FICO2 TOO LOW
                                                        ETCO2 TOO LOW
                                                            FIO2  TOO LOW
                                                                ETO2  TOO LOW
                                                                    FIN2O TOO LOW
                                                                        ETN2O TOO LOW
                                                                            FIAA1 TOO LOW
                                                                                ETAA1 TOO LOW
                                                                                    FIAA2 TOO LOW
                                                                                        ETAA2 TOO LOW
                                                                                            AWRR TOO LOW
                                                                                                FICO2 TOO HIGH
                                                                                                    ETCO2 TOO HIGH
                                                                                                        FIO2  TOO HIGH
                                                                                                            ETO2  TOO HIGH
                                                                                                                FIN2O TOO HIGH
                                                                                                                    ETN2O TOO HIGH
                                                                                                                        FIAA1 TOO HIGH
                                                                                                                            ETAA1 TOO HIGH
                                                                                                                                FIAA2 TOO HIGH
                                                                                                                                    ETAA2 TOO HIGH
                                                                                                                                        AWRR TOO HIGH
                                                                                                                                            FICO2 LOW
                                                                                                                                                ETCO2 LOW
                                                                                                                                                    FIO2  LOW
                                                                                                                                                        ETO2  LOW
                                                                                                                                                            FIN2O LOW
                                                                                                                                                                ETN2O LOW
                                                                                                                                                                    FIAA1 LOW
                                                                                                                                                                        ETAA1 LOW
                                                                                                                                                                            FIAA2 LOW
                                                                                                                                                                                ETAA2 LOW
                                                                                                                                                                                    AWRR LOW
                                                                                                                                                                                        FICO2 HIGH
                                                                                                                                                                                            ETCO2 HIGH
                                                                                                                                                                                                FIO2  HIGH
                                                                                                                                                                                                    ETO2  HIGH
                                                                                                                                                                                                        FIN2O HIGH
                                                                                                                                                                                                            ETN2O HIGH
                                                                                                                                                                                                                FIAA1 HIGH
                                                                                                                                                                                                                    ETAA1 HIGH
                                                                                                                                                                                                                        FIAA2 HIGH
                                                                                                                                                                                                                            ETAA2 HIGH
                                                                                                                                                                                                                                AWRR HIGH
                                                                                                                                                                                                                                    CSM LINK OFF
                                                                                                                                                                                                                                        CSM ELECTRODE ALARM
                                                                                                                                                                                                                                            CSM IMPEDANCE HIGH
                                                                                                                                                                                                                                                CSM SQI LOW
                                                                                                                                                                                                                                                    CSM ARTIFACT
                                                                                                                                                                                                                                                        CSM CSI LOW
                                                                                                                                                                                                                                                            CSM CSI HIGH
                                                                                                                                                                                                                                                                CSM CSI TOO LOW
                                                                                                                                                                                                                                                                    CSM CSI TOO HIGH
                                                                                                                                                                                                                                                                        BFA LINK OFF
                                                                                                                                                                                                                                                                            BFA ELECTRODE ALARM
                                                                                                                                                                                                                                                                                BFA IMPEDANCE HIGH
                                                                                                                                                                                                                                                                                    BFA SQI LOW
                                                                                                                                                                                                                                                                                        BFA ARTIFACT
                                                                                                                                                                                                                                                                                            BFA BFI LOW
                                                                                                                                                                                                                                                                                                BFA BFI HIGH
                                                                                                                                                                                                                                                                                                    BFA BFI TOO LOW
                                                                                                                                                                                                                                                                                                        BFA BFI TOO HIGH
                                                                                                                                                                                                                                                                                                            LOW BATTERY
                                                                                                                                                                                                                                                                                                                BATTERY DEFECT
                                                                                                                                                                                                                                                                                                                    SYSTEM HARDWARE ERROR

                                                                                                                                                                                                                                                                                                                            REC. DOOR OPEN
                                                                                                                                                                                                                                                                                                                                REC. OUT OF PAPER
                                                                                                                                                                                                                                                                                                                                    REC. HEADE TEMP HIGH
                                                                                                                                                                                                                                                                                                                                        REC. HEADER VOLT HIGH
                                                                                                                                                                                                                                                                                                                                            REC. HEADER VOLT LOW
                                                                                                                                                                                                                                                                                                                                                REC. SOFTWARE ERROR
                                                                                                                                                                                                                                                                                                                                                    REC. HARDWARE ERROR

                                                                                                                                                                                                                                                                                                                                                            ASYSTOLE ARRHYTHMIA
                                                                                                                                                                                                                                                                                                                                                                VFIB ARRHYTHMIA
                                                                                                                                                                                                                                                                                                                                                                    VTAC ARRHYTHMIA
                                                                                                                                                                                                                                                                                                                                                                        RUN ARRHYTHMIA
                                                                                                                                                                                                                                                                                                                                                                            AIVR ARRHYTHMIA
                                                                                                                                                                                                                                                                                                                                                                                COUPLET ARRHYTHMIA
                                                                                                                                                                                                                                                                                                                                                                                    BIGEMINY ARRHYTHMIA
                                                                                                                                                                                                                                                                                                                                                                                        TRIGEMINY ARRHYTHMIA
                                                                                                                                                                                                                                                                                                                                                                                            TACHY ARRHYTHMIA
                                                                                                                                                                                                                                                                                                                                                                                                BRADY ARRHYTHMIA
                                                                                                                                                                                                                                                                                                                                                                                                    AFIB ARRHYTHMIA
                                                                                                                                                                                                                                                                                                                                                                                                        PAUS ARRHYTHMIA
                                                                                                                                                                                                                                                                                                                                                                                                            FREQUENT PVCs
                                                                                                                                                                                                                                                                                                                                                                                                                R on T  ARRHYTHMIA
                                                                                                                                                                                                                                                                                                                                                                                                                    MULTIFORM  PVCs
                                                                                                                                                                                                                                                                                                                                                                                                                        PNC  ARRHYTHMIA
                                                                                                                                                                                                                                                                                                                                                                                                                            PNP  ARRHYTHMIA
                                                                                                                                                                                                                                                                                                                                                                                                                                RELEARN
                                                                                                                                                                                                                                                                                                                                                                                                                                    CAN NOT LEARN
                                                                                                                                                                                                                                                                                                                                                                                                                                        ECG NOISE

                                                                                                                                                                                                                                                                                                                                                                                                                                                ST  HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                    ST  LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                        ST  OUT OF RANGE HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                            ST  OUT OF RANGE LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                ST_I HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ST_I LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        ST_I OUT OF RANGE HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ST_I OUT OF RANGE LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                ST_II HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ST_II LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        ST_II OUT OF RANGE HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ST_II OUT OF RANGE LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                ST_III HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ST_III LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        ST_III OUT OF RANGE HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ST_III OUT OF RANGE LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                ST_V HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ST_V LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        ST_V OUT OF RANGE HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ST_V OUT OF RANGE LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                ST_aVR HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ST_aVR LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        ST_aVR OUT OF RANGE HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ST_aVR OUT OF RANGE LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                ST_aVF HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ST_aVF LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        ST_aVF OUT OF RANGE HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ST_aVF OUT OF RANGE LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                ST_aVL HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ST_aVL LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        ST_aVL OUT OF RANGE HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ST_aVL OUT OF RANGE LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                ST_V2 HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ST_V2 LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        ST_V2 OUT OF RANGE HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ST_V2 OUT OF RANGE LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                ST_V3 HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ST_V3 LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        ST_V3 OUT OF RANGE HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ST_V3 OUT OF RANGE LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                ST_V4 HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ST_V4 LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        ST_V4 OUT OF RANGE HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ST_V4 OUT OF RANGE LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                ST_V5 HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ST_V5 LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        ST_V5 OUT OF RANGE HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ST_V5 OUT OF RANGE LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                ST_V6 HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ST_V6 LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        ST_V6 OUT OF RANGE HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ST_V6 OUT OF RANGE LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                ST_V1 HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ST_V1 LOW
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        ST_V1 OUT OF RANGE HIGH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ST_V1 OUT OF RANGE LOW

                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    EXT SPO2 PROBE DEFECT
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        EXT SPO2 NO PROBE
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            EXT SPO2 PROBE OFF
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                EXT SPO2 DEFECT
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    EXT SPO2 CHECK PROBE
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        EXT SPO2 AMBIENT LIGHT
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            EXT SPO2 SEARCH
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                EXT SPO2 ASYSTOLE
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    EXT SPO2 SIGNAL WEAK
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        EXT SPO2 REPLACE CABLE
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            EXT SPO2 REPLACE SENSOR
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                EXT SPO2 CHECK SENSOR
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    EXT RAINBOW HARDWARE FAIL
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        EXT SPO2 LOW SIGNAL IQ
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            EXT SPO2 LOW PR CONFIDENCE
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                EXT SPO2 LOW PI CONFIDENCE
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    EXT SPO2 LOW PVI CONFIDENCE
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        EXT SPO2 LOW SPCO CONFIDENCE
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            EXT SPO2 LOW SPOC CONFIDENCE
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                EXT SPO2 LOW SPMET CONFIDENCE
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    EXT SPO2 LOW SPHB CONFIDENCE
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        EXT SPO2 DEMO MODE RUN
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            EXT SPO2 CABLE DEFECT
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                EXT SPO2 SENSOR DEFECT
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    EXT SPO2 AD SENSOR DEFECT
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        EXT SPO2 NO SENSOR
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            EXT SPO2 NO AD SENSOR
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                EXT SPO2 REPLACE AD SENSOR
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    EXT SPO2 ONLY MODE
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        EXT SPO2 CABLE NEAR EXPIRE
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            EXT SPO2 SENSOR NEAR EXPIRE
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                EXT SPO2 AD SENSOR NEAR EXPIRE

                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        EXT SPO2 VALUE ALARM
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            EXT %SPO2 TOO LOW
            EXT PR TOO LOW
                EXT PI TOO LOW
                    EXT PVI TOO LOW
                        EXT SPCO TOO LOW
                            EXT SPOC TOO LOW
                                EXT SPMET TOO LOW
                                    EXT SPHB TOO LOW
                                        EXT %SPO2 TOO HIGH
            EXT PR TOO HIGH
                EXT PI TOO HIGH
                    EXT PVI TOO HIGH
                        EXT SPCO TOO HIGH
                            EXT SPOC TOO HIGH
                                EXT SPMET TOO HIGH
                                    EXT SPHB TOO HIGH
                                        EXT %SPO2 LOW
            EXT PR LOW
                EXT PI LOW
                    EXT PVI LOW
                        EXT SPCO LOW
                            EXT SPOC LOW
                                EXT SPMET LOW
                                    EXT SPHB LOW
                                        EXT %SPO2 HIGH
            EXT PR HIGH
                EXT PI HIGH
                    EXT PVI HIGH
                        EXT SPCO HIGH
                            EXT SPOC HIGH
                                EXT SPMET HIGH
                                    EXT SPHB HIGH
                                        EXT ORI TOO LOW
                                            EXT ORI TOO HIGH
                                                EXT ORI HIGH
                                                    EXT ORI LOW

*/
