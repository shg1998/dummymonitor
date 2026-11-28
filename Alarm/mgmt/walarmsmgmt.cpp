#include "walarmsmgmt.h"
#define METHOD1

WAlarmsMgmt::WAlarmsMgmt(QObject *parent):
    QObject(parent)
{


    for (int iii = 0; iii < ALARM_CONDITIONS_NUM_SIZE; iii++)
    {
        alarmsBoard.append(moduleAlarm::nullOutput);
    }

    alarmsBoard_Latched = alarmsBoard;


    //alarmPauseObject.alarmMsg = "Alarm Pause";
    alarmPauseObject.alarmColor = ALARM_COLOR_RED;
    alarmPauseObject.alarmLevel = ALARM_LEVEL_1;

    //audioPauseObject.alarmMsg = "Audio Pause";
    audioPauseObject.alarmColor = ALARM_COLOR_RED;
    audioPauseObject.alarmLevel = ALARM_LEVEL_1;



    // TODO complete this
    // using: enum ALARM_CONDITIONS  +  enum SMN_Alarm
    SMN =
    {
        {ECG_TECH_DEFECT,EnumSMN::ECG_DEFECT},
        {ECG_TECH_SIGNAL_WEAK,EnumSMN::ECG_SIGNAL_WEAK},
        {ECG_TECH_CHECK_R_OR_ALL,EnumSMN::ECG_CHECK_RA_OR_ALL},
        {ECG_TECH_CHECK_L_OR_ALL,EnumSMN::ECG_CHECK_LA_OR_ALL},
        {ECG_TECH_CHECK_F_OR_ALL,EnumSMN::ECG_CHECK_LL_OR_ALL},
        {ECG_TECH_CHECK_F,EnumSMN::ECG_CHECK_LL},
        {ECG_TECH_CHECK_R,EnumSMN::ECG_CHECK_RA},
        {ECG_TECH_CHECK_L,EnumSMN::ECG_CHECK_LA},
        {ECG_TECH_CHECK_C,EnumSMN::ECG_CHECK_C},
        {ECG_TECH_CHECK_C1,EnumSMN::ECG_CHECK_C_},
        {ECG_TECH_CHECK_C2,EnumSMN::ECG_CHECK_C2},
        {ECG_TECH_CHECK_C3,EnumSMN::ECG_CHECK_C3},
        {ECG_TECH_CHECK_C4,EnumSMN::ECG_CHECK_C4},
        {ECG_TECH_CHECK_C5,EnumSMN::ECG_CHECK_C5},
        {ECG_TECH_CHECK_C6,EnumSMN::ECG_CHECK_C6},
        {ECG_TECH_CHECK_ALL,EnumSMN::ECG_CHECK_RL},
        {ECG_TECH_NO_CABLE,EnumSMN::ECG_NO_CABLE},
        {ECG_TECH_LEARNING,EnumSMN::RELEARN},

        {NIBP_TECH_USER_STOP,EnumSMN::NIBP_STOP_PRESSED},
        {NIBP_TECH_SYSTEM_FAILURE,EnumSMN::NIBP_SYSTEM_FAILURE},
        {NIBP_TECH_TIMEOUT,EnumSMN::NIBP_TIME_OUT},
        {NIBP_TECH_PNEUMATIC_LEAK,EnumSMN::NIBP_PNEUMATIC_LEAK},
        {NIBP_TECH_OVERPRESSURE,EnumSMN::NIBP_OVER_PRESSURE_SENS},
        {NIBP_TECH_EXCESSIVE_MOTION,EnumSMN::NIBP_EXCESSIVE_MOTION},
        {NIBP_TECH_RANGE_EXCEEDED,EnumSMN::NIBP_RANGE_EXCEED},
        {NIBP_TECH_WEAK_SIGNAL,EnumSMN::NIBP_SIGNAL_WEAK},
        {NIBP_TECH_AIR_PRESSURE_ERROR,EnumSMN::NIBP_AIR_PRESSURE_ERROR},
        {NIBP_TECH_AIR_LEAK,EnumSMN::NIBP_AIR_LEAK},
        {NIBP_TECH_MODE_ERROR,EnumSMN::NIBP_MODE_ERROR},
        {NIBP_TECH_LOOSE_CUFF,EnumSMN::NIBP_LOOSE_CUFF},
        {NIBP_TECH_SELFTEST_FAILED,EnumSMN::NIBP_SELF_TEST_FALLED},

        {MASIMO_TECH_AMBIENT_LIGHT,EnumSMN::SPO2_AMBIENT_LIGHT},
        {MASIMO_TECH_LOW_SIG_IQ,EnumSMN::SPO2_LOW_SIGNAL_IQ},

        {MASIMO_TECH_NO_CABLE,EnumSMN::SPO2_NO_PROBE},
        // {MASIMO_TECH_CABLE_EXPIRED,},
        // {MASIMO_TECH_INCOMPATIBLE_CABLE,},
        // {MASIMO_TECH_UNRECOGNIZED_CABLE,},
        {MASIMO_TECH_DEFECTIVE_CABLE,EnumSMN::SPO2_CABLE_DEFECT},
        {MASIMO_TECH_CABLE_NEAR_EXPIRATION,EnumSMN::SPO2_CABLE_NEAR_EXPIRE},
        {MASIMO_TECH_NO_SENSOR,EnumSMN::SPO2_NO_SENSOR},
        // {MASIMO_TECH_SENSOR_EXPIRED,},
        // {MASIMO_TECH_INCOMPATIBLE_SENSOR,},
        // {MASIMO_TECH_UNRECOGNIZED_SENSOR,},
        {MASIMO_TECH_DEFECTIVE_SENSOR,EnumSMN::SPO2_DEFECT},
        // {MASIMO_TECH_CHECK_CABLE_or_SENSOR_FAULT,},
        {MASIMO_TECH_SENSOR_NEAR_EXPIRATION,EnumSMN::SPO2_SENSOR_NEAR_EXPIRE},
        {MASIMO_TECH_NO_ADHESIVE_SENSOR,EnumSMN::SPO2_NO_AD_SENSOR},

        // {MASIMO_TECH_ADHESIVE_SENSOR_EXPIRED,},
        // {MASIMO_TECH_INCOMPATIBLE_ADHESIVE_SENSOR,},
        // {MASIMO_TECH_UNRECOGNIZED_ADHESIVE_SENSOR,},
        {MASIMO_TECH_DEFECTIVE_ADHESIVE_SENSOR,EnumSMN::SPO2_AD_SENSOR_DEFECT},
        {MASIMO_TECH_SENSOR_OFF,EnumSMN::SPO2_PROBE_OFF},
        {MASIMO_TECH_PULSE_SEARCH,EnumSMN::SPO2_SEARCH},
        // {MASIMO_TECH_INTERFERECE_DETECTED,},
        {MASIMO_TECH_LOW_PERFUSION_INDEX,EnumSMN::SPO2_LOW_PI_CONFIDENCE},
        {MASIMO_TECH_DEMO,EnumSMN::SPO2_DEMO_MODE_RUN},
        {MASIMO_TECH_ADHESIVE_SENSOR_NEAR_EXPIRATION,EnumSMN::SPO2_AD_SENSOR_NEAR_EXPIRE},
        {MASIMO_TECH_CHECK_SENSOR_CONNECTION,EnumSMN::SPO2_CHECK_SENSOR},
        {MASIMO_TECH_ONLY_MODE,EnumSMN::SPO2_ONLY_MODE},

        {RESP_TECH_CHECK_LEADS,EnumSMN::RESP_CHECK_LEADS},

        {BATTERY_TECH_LOW_BATTERY,EnumSMN::LOW_BATTERY},

        {IBP1_TECH_NO_SENSOR,EnumSMN::IBP1_NO_SENSOR},
        {IBP1_TECH_STATIC_PRESSURE,EnumSMN::IBP1_STATIC_PRESSURE},
        {IBP1_TECH_ADJUST_SCALE,EnumSMN::IBP1_ADJUST_SCALE},
        {IBP1_TECH_SEARCH,EnumSMN::IBP1_SEARCH},
        {IBP1_TECH_NO_SENSOR_UNABLE_CALIBRATE,EnumSMN::IBP1_NO_SENSOR_UNABLE_TO_CALIB},
        {IBP1_TECH_OVERRANGE_UNABLE_CALIBRATE,EnumSMN::IBP1_OVER_RANGE_FAILED_CALIB},
        {IBP1_TECH_UNSTABLE_PRESSURE_UNABLE_CALIBRATE,EnumSMN::IBP1_UNSTABLE_PRESSURE_UNABLE_TO_CA},
        {IBP1_TECH_NO_SENSOR_UNABLE_ZERO,EnumSMN::IBP1_NO_SENSOR_UNABLE_TO_ZERO},
        {IBP1_TECH_OVERRANGE_FAILED_ZEROING,EnumSMN::IBP1_OVER_RANGE_FAILED_ZEROING},
        {IBP1_TECH_UNSTABLE_PRESSURE_UNABLE_ZERO,EnumSMN::IBP1_UNSTABLE_PRESSURE_UNABLE_TO_ZE},
        {IBP1_TECH_CATH_DISCON,EnumSMN::IBP1_CATHETER_DISCONNECT},


        {ECG_PHYS_ASYSTOLE,EnumSMN::ASYSTOLE_ARRHYTHMIA_},
        {ECG_PHYS_HR_HIGH,EnumSMN::HR_HIGH},
        {ECG_PHYS_HR_LOW,EnumSMN::HR_LOW},
        {ECG_PHYS_EXT_TACHY,EnumSMN::HR_TOO_HIGH},
        {ECG_PHYS_EXT_BRADY,EnumSMN::HR_TOO_LOW},

        {NIBP_PHYS_DIA_HIGH,EnumSMN::NIBP_DIA_HIGH},
        {NIBP_PHYS_DIA_LOW,EnumSMN::NIBP_DIA_LOW},
        {NIBP_PHYS_SYS_LOW,EnumSMN::NIBP_SYS_LOW},
        {NIBP_PHYS_SYS_HIGH,EnumSMN::NIBP_SYS_HIGH},
        {NIBP_PHYS_MAP_LOW,EnumSMN::NIBP_MAP_LOW},
        {NIBP_PHYS_MAP_HIGH,EnumSMN::NIBP_MAP_HIGH},

        // {MASIMO_PHYS_ASYSTOLE,},
        {MASIMO_PHYS_SPO2_LOW,EnumSMN::SPO2_LOW},
        {MASIMO_PHYS_SPO2_HIGH,EnumSMN::SPO2_HIGH},
        {MASIMO_PHYS_PR_LOW,EnumSMN::PR_LOW},
        {MASIMO_PHYS_PR_HIGH,EnumSMN::PR_HIGH},
        {MASIMO_PHYS_PVI_LOW,EnumSMN::PVI_LOW},
        {MASIMO_PHYS_PI_LOW,EnumSMN::PI_LOW},
        {MASIMO_PHYS_SPCO_LOW,EnumSMN::SPCO_LOW},
        {MASIMO_PHYS_SPOC_LOW,EnumSMN::SPOC_LOW},
        {MASIMO_PHYS_SPMET_LOW,EnumSMN::SPMET_LOW},
        {MASIMO_PHYS_SPHB_LOW,EnumSMN::SPHB_LOW},
        {MASIMO_PHYS_SIGNAL_WEAK,EnumSMN::SPO2_SIGNAL_WEAK},

        {RESP_PHYS_RATE_HIGH,EnumSMN::RR_HIGH},
        {RESP_PHYS_RATE_LOW,EnumSMN::RR_LOW},
        {RESP_PHYS_APNEA,EnumSMN::RESP_APNEA},

        {TEMP_PHYS_T1_HIGH,EnumSMN::T1_HIGH},
        {TEMP_PHYS_T2_HIGH,EnumSMN::T2_HIGH},
        {TEMP_PHYS_T1_LOW,EnumSMN::T1_LOW},
        {TEMP_PHYS_T2_LOW,EnumSMN::T2_LOW},
        {TEMP_PHYS_DT_HIGH,EnumSMN::DT_HIGH},
        {TEMP_PHYS_DT_LOW,EnumSMN::DT_LOW},

        {IBP1_PHYS_SYS_HIGH,EnumSMN::IBP1_SYS_HIGH},
        {IBP1_PHYS_SYS_LOW,EnumSMN::IBP1_SYS_LOW},
        {IBP1_PHYS_DIA_HIGH,EnumSMN::IBP1_DIA_HIGH},
        {IBP1_PHYS_DIA_LOW,EnumSMN::IBP1_DIA_LOW},
        {IBP1_PHYS_MEAN_HIGH,EnumSMN::IBP1_MEAN_HIGH},
        {IBP1_PHYS_MEAN_LOW,EnumSMN::IBP1_MEAN_LOW},

        {ARR_PHYS_ASYSTOLE,EnumSMN::ASYSTOLE_ARRHYTHMIA},
        {ARR_PHYS_VFIB_VTACH,EnumSMN::VFIB_ARRHYTHMIA},
        {ARR_PHYS_VTACH,EnumSMN::VTAC_ARRHYTHMIA},
        // {ARR_PHYS_VENT_BRADY,},
        // {ARR_PHYS_EXTREME_TACHY,},
        // {ARR_PHYS_EXTREME_BRADY,},
        {ARR_PHYS_RonT,EnumSMN::R_on_T_ARRHYTHMIA},
        {ARR_PHYS_Run_PVCs,EnumSMN::RUN_ARRHYTHMIA},
        {ARR_PHYS_Couplet,EnumSMN::COUPLET_ARRHYTHMIA},
        {ARR_PHYS_Multiform_PVC,EnumSMN::MULTIFORM_PVCs},
        // {ARR_PHYS_PVC,},
        {ARR_PHYS_Bigeminy,EnumSMN::BIGEMINY_ARRHYTHMIA},
        {ARR_PHYS_Trigeminy,EnumSMN::TRIGEMINY_ARRHYTHMIA},
        {ARR_PHYS_Tachy,EnumSMN::TACHY_ARRHYTHMIA},
        {ARR_PHYS_Brady,EnumSMN::BRADY_ARRHYTHMIA},
        {ARR_PHYS_Pacer_Not_Capture,EnumSMN::PNC_ARRHYTHMIA},
        {ARR_PHYS_Pacer_Not_Pacing,EnumSMN::PNP_ARRHYTHMIA},
        // {ARR_PHYS_Missed_Beat,},
        // {ARR_PHYS_NonsusVtach,},
        // {ARR_PHYS_VentRhythm,},
        {ARR_PHYS_Pause,EnumSMN::PAUS_ARRHYTHMIA},
        // {ARR_PHYS_IrrRhythm,},
        // {ARR_PHYS_IrrRhythm_End,},
        {ARR_PHYS_AFib,EnumSMN::AFIB_ARRHYTHMIA},
        // {ARR_PHYS_AFib_End,},
        // {ARR_PHYS_PVCsPerMin,},
        // {ARR_PHYS_PausesPerMin,},

        {ST_PHYS_I_HIGH,EnumSMN::ST_I_HIGH},
        {ST_PHYS_I_LOW,EnumSMN::ST_I_LOW},
        {ST_PHYS_II_HIGH,EnumSMN::ST_II_HIGH},
        {ST_PHYS_II_LOW,EnumSMN::ST_II_LOW},
        {ST_PHYS_III_HIGH,EnumSMN::ST_III_HIGH},
        {ST_PHYS_III_LOW,EnumSMN::ST_III_LOW},
        {ST_PHYS_AVR_HIGH,EnumSMN::ST_aVR_HIGH},
        {ST_PHYS_AVR_LOW,EnumSMN::ST_aVR_LOW},
        {ST_PHYS_AVL_HIGH,EnumSMN::ST_aVL_HIGH},
        {ST_PHYS_AVL_LOW,EnumSMN::ST_aVL_LOW},
        {ST_PHYS_AVF_HIGH,EnumSMN::ST_aVF_HIGH},
        {ST_PHYS_AVF_LOW,EnumSMN::ST_aVF_LOW},
        {ST_PHYS_V1_HIGH,EnumSMN::ST_V1_HIGH},
        {ST_PHYS_V1_LOW,EnumSMN::ST_V1_LOW},
        {ST_PHYS_V2_HIGH,EnumSMN::ST_V2_HIGH},
        {ST_PHYS_V2_LOW,EnumSMN::ST_V2_LOW},
        {ST_PHYS_V3_HIGH,EnumSMN::ST_V3_HIGH},
        {ST_PHYS_V3_LOW,EnumSMN::ST_V3_LOW},
        {ST_PHYS_V4_HIGH,EnumSMN::ST_V4_HIGH},
        {ST_PHYS_V4_LOW,EnumSMN::ST_V4_LOW},
        {ST_PHYS_V5_HIGH,EnumSMN::ST_V5_HIGH},
        {ST_PHYS_V5_LOW,EnumSMN::ST_V5_LOW},
        {ST_PHYS_V6_HIGH,EnumSMN::ST_V6_HIGH},
        {ST_PHYS_V6_LOW,EnumSMN::ST_V6_LOW},

        // IBP2
        {IBP2_TECH_NO_SENSOR,EnumSMN::IBP2_NO_SENSOR},
        {IBP2_TECH_STATIC_PRESSURE,EnumSMN::IBP2_STATIC_PRESSURE},
        {IBP2_TECH_ADJUST_SCALE,EnumSMN::IBP2_ADJUST_SCALE},
        {IBP2_TECH_SEARCH,EnumSMN::IBP2_SEARCH},
        {IBP2_TECH_NO_SENSOR_UNABLE_CALIBRATE,EnumSMN::IBP2_NO_SENSOR_UNABLE_TO_CALIB},
        {IBP2_TECH_OVERRANGE_UNABLE_CALIBRATE,EnumSMN::IBP2_OVER_RANGE_FAILED_CALIB},
        {IBP2_TECH_UNSTABLE_PRESSURE_UNABLE_CALIBRATE,EnumSMN::IBP2_UNSTABLE_PRESSURE_UNABLE_TO_C},
        {IBP2_TECH_NO_SENSOR_UNABLE_ZERO,EnumSMN::IBP2_NO_SENSOR_UNABLE_TO_ZERO},
        {IBP2_TECH_OVERRANGE_FAILED_ZEROING,EnumSMN::IBP2_OVER_RANGE_FAILED_ZEROING},
        {IBP2_TECH_UNSTABLE_PRESSURE_UNABLE_ZERO,EnumSMN::IBP2_UNSTABLE_PRESSURE_UNABLE_TO_Z},
        {IBP2_TECH_CATH_DISCON,EnumSMN::IBP2_CATHETER_DISCONNECT},
        {IBP2_PHYS_SYS_HIGH,EnumSMN::IBP2_SYS_HIGH},
        {IBP2_PHYS_SYS_LOW,EnumSMN::IBP2_SYS_LOW},
        {IBP2_PHYS_DIA_HIGH,EnumSMN::IBP2_DIA_HIGH},
        {IBP2_PHYS_DIA_LOW,EnumSMN::IBP2_DIA_LOW},
        {IBP2_PHYS_MEAN_HIGH,EnumSMN::IBP2_MEAN_HIGH},
        {IBP2_PHYS_MEAN_LOW,EnumSMN::IBP2_MEAN_LOW},

        // Gas / CO2
        {GAS_TECH_SYSTEM_FAULT1,EnumSMN::CO2_SYSTEM_FAULT_1},
        {GAS_TECH_SYSTEM_FAULT2,EnumSMN::CO2_SYSTEM_FAULT_2},
        {GAS_TECH_SYSTEM_FAULT3,EnumSMN::CO2_SYSTEM_FAULT_3},
        {GAS_TECH_SYSTEM_FAULT4,EnumSMN::CO2_SYSTEM_FAULT_4},
        {GAS_TECH_CO2_INVALID,1016},   // "CO2 INVALID" : the name is a macro in module/gas.h
        {GAS_TECH_REPLACE_ADAPTER,EnumSMN::CO2_REPLACE_ADAPTER},
        {GAS_TECH_INVALID_AMBI_PRESSURE,EnumSMN::CO2_INVALID_AMBIENT_PRESSURE},
        {GAS_TECH_INVALID_INTERNAL_TEMP,EnumSMN::CO2_INVALID_AMBIENT_TEMPERATURE},
        {GAS_TECH_ZERO_REF_CALIB_REQ,EnumSMN::CO2_ZERO_REFERENCE_CALIB_REQUIR},
        {GAS_TECH_CO2_NO_ADAPTER,EnumSMN::CO2_NO_ADAPTER},
        {GAS_TECH_CO2_NO_SENSOR,EnumSMN::CO2_NO_SENSOR},
        {GAS_TECH_CO2_STANDBY,EnumSMN::CO2_SENSOR_STANDBY_MODE},
        {GAS_TECH_UNABLE_ZERO_WARMUP,EnumSMN::CO2_UNABLE_TO_ZERO_SENSOR_WARM},
        {GAS_TECH_ZERO_IN_PROGRESS,EnumSMN::ZEROING_IN_PROGRESS},
        {GAS_PHYS_AWRR_HIGH,EnumSMN::AWRR_HIGH},
        {GAS_PHYS_AWRR_LOW,EnumSMN::AWRR_LOW},
        {GAS_PHYS_EtCO2_HIGH,EnumSMN::ETCO2_HIGH},
        {GAS_PHYS_EtCO2_LOW,EnumSMN::ETCO2_LOW},
        {GAS_PHYS_FiCO2_HIGH,EnumSMN::FICO2_HIGH},
        {GAS_PHYS_CO2_APNEA,EnumSMN::CO2_RESP_APNEA},

        // BFA
        {BFA_TECH_ELECTRODE_ALM,EnumSMN::BFA_ELECTRODE_ALARM},
        {BFA_TECH_SQI_LOW,EnumSMN::BFA_SQI_LOW},
        {BFA_TECH_IMPEDANCE_HIGH,EnumSMN::BFA_IMPEDANCE_HIGH},
        {BFA_TECH_LINK_OFF,EnumSMN::BFA_LINK_OFF},
        {BFA_TECH_ARTIFACT,EnumSMN::BFA_ARTIFACT},
        {BFA_PHYS_BFI_HIGH,EnumSMN::BFA_BFI_HIGH},
        {BFA_PHYS_BFI_LOW,EnumSMN::BFA_BFI_LOW}
    };

}

WAlarmsMgmt::~WAlarmsMgmt()
{

}

void WAlarmsMgmt::stopWorker()
{

    if (!m_running) {
        qWarning() << "Worker is already stopped!";
        return;
    }

    m_running = false;

}

void WAlarmsMgmt::preciseTimer() // NOTE: executes in every second
{
    if (m_running)
    {
        if (!periphInit.soundTest && !periphInit.ledTest)   // initial test for led and sound isn'n done yet.
        {
            initializePeripheral();
        }
        else
        {
            BroadcastAlarms(); // ready for operation ;)
        }
    }
}

void WAlarmsMgmt::startWorker() // as constructor for the thread
{
    reminderTimer = new QTimer(this);
    reminderTimer->setSingleShot(true);
    connect(reminderTimer, &QTimer::timeout, this, &WAlarmsMgmt::clearAcknowledge);

    if (m_running) {
        qWarning() << "Worker is already running!";
        return;
    }

    m_running = true;




    // for initial 2 min alarm pause (alarm off)
    pauseTimer = new QTimer(this);
    connect(pauseTimer, &QTimer::timeout, this, &WAlarmsMgmt::pauseHandler);
    initialAlarmPausePeriod = 2 * 60; // 2 MINS
    pauseTimer->start(1000);
}

void WAlarmsMgmt::BroadcastAlarms()
{
    collectAllModuleOutputs();

    RepAlarmResult myAlarmResult;
    myAlarmResult.setTagColor (ALARM_COLOR_GRAY);
    myAlarmResult.setIsPauseButton (false);
    PAUSE_ICON icon = PAUSE_ICON_NO_PAUSE;

    if (alarmPause)
    {
        if (!initialAlarmOff)
        {
            icon = PAUSE_ICON_ALARM_PAUSE_TIMED;
        }
        else
        {
            icon = timedPause ? PAUSE_ICON_ALARM_PAUSE_TIMED : PAUSE_ICON_ALARM_PAUSE_PERMANENT;
        }
    }
    else if (audioPause)
    {
        icon = timedPause ? PAUSE_ICON_AUDIO_PAUSE_TIMED : PAUSE_ICON_AUDIO_PAUSE_PERMANENT;
    }

    myAlarmResult.setPauseIcon(icon);

    myAlarmResult.setIsPauseButton(!(alarmPause || audioPause));

    boxItems.clear();
    for (int iii = 0; iii < 4; iii++) // number of boxes
    {
        boxItems.append(toQmap(moduleAlarm::nullOutput));
    }

    if (!currentList_Phys1.isEmpty())
    {
        boxItems.replace(ALARM_BOX_1, toQmap(currentList_Phys1[index_box1]));

        // item displayed
        output p = currentList_Phys1[index_box1];
        p.displayed = true;
        currentList_Phys1.replace (index_box1, p);
        myAlarmResult.setTagColor (ALARM_COLOR_RED);
    }
    //------------------------------------------------------------------------
    if (!currentList_Tech.isEmpty())
    {
        if (index_box2 >= currentList_Tech.size())  // control: necessary, cuz this list isn't controlled by cleanList() and maybe shortened than the NEXT index.
            index_box2 = 0;

        boxItems.replace(ALARM_BOX_2, toQmap(currentList_Tech[index_box2]));

        // item displayed
        output p = currentList_Tech[index_box2];
        p.displayed = true;
        currentList_Tech.replace (index_box2, p);
    }
    //------------------------------------------------------------------------
    if (!currentList_Phys.isEmpty())
    {
        boxItems.replace(ALARM_BOX_3, toQmap(currentList_Phys[index_box3]));

        // item displayed
        output p = currentList_Phys[index_box3];
        p.displayed = true;
        currentList_Phys.replace (index_box3, p);

        if (currentList_Phys1.isEmpty())
        {
            myAlarmResult.setTagColor (highestLevelInList (currentList_Phys));
        }
    }
    //------------------------------------------------------------------------
    if (!currentList_MSG.isEmpty())
    {
        if (index_box4 >= currentList_MSG.size())  // control: necessary, cuz this list isn't controlled by cleanList() and maybe shortened than the NEXT index.
            index_box4 = 0;

        boxItems.replace(ALARM_BOX_4, toQmap(currentList_MSG[index_box4]));

        // item displayed
        output p = currentList_MSG[index_box4];
        p.displayed = true;
        currentList_MSG.replace (index_box4, p);
    }



    QMap<int,QVariant> loops;
    loops.insert (ALARM_BOX_1,currentList_Phys1.length() > 1 ? true : false);
    loops.insert (ALARM_BOX_2,currentList_Tech.length() > 1 ? true : false);
    loops.insert (ALARM_BOX_3,currentList_Phys.length() > 1 ? true : false);
    loops.insert (ALARM_BOX_4,currentList_MSG.length() > 1 ? true : false);

    boxItems.insert (ALARM_BOX_LOOP,loops);


    myAlarmResult.setBoxItem(boxItems);

    // qDebug() << "\nLatching items:";
    // foreach (output M, alarmsBoard_Latched)
    // {
    //     if (isActive (M))
    //         qDebug() << M.alarmMsg << "\tindex: " << M.conditionIndex << "\ttime:" << M.alarmEndTime << "\tblink:" << M.blinking;
    // }



//    qDebug() << "\nList active alarms:";
//    foreach (output M, currentActiveAlarms)
//    {
//        if (isActive (M))
//            qDebug() << M.alarmMsg.leftJustified (20, ' ') << "\tstart time:" << M.alarmStartTime << /*"\tindex: " << M.conditionIndex <<*/ "\tEnd time:" << M.alarmEndTime << "\t\tACK time:" << M.ackTime << "\tlatched: " << M.latched/*"\tSMN code:" << M.smnCode */<< "\tdisplayed:" << M.displayed;
//    }
//    qDebug() << "\n\n\n\n";




    // TODO: preparing service output before broadcast:
    //                                  1- markNewAlarms
    //                                  2- set the End time for alarm params
    markNewAlarms(currentActiveAlarms, oldActiveAlarms);



    ListActiveAlarms.clear();
    if (!currentActiveAlarms.isEmpty()) {
        for (int i = 0; i < currentActiveAlarms.length(); i++) {
            ListActiveAlarms.append(toQmap(currentActiveAlarms[i]));
        }
    }
    myAlarmResult.setActiveAlarm(ListActiveAlarms);
    myAlarmResult.setTimestamp(QDateTime::currentMSecsSinceEpoch());
    Q_EMIT sendOutAlarmData(myAlarmResult);


    handleAlarmSignals();
    nextIndex();
}

void WAlarmsMgmt::collectAllModuleOutputs()
{
    if (alarmPause /*|| alarmOff*/)
    {
        currentList_Phys.clear();
        currentList_Phys1.clear();
        // other lists are cleared below
    }

    oldActiveAlarms = currentActiveAlarms;

    currentList_Tech.clear();
    currentList_MSG.clear();

    currentActiveAlarms.clear();
    mapActiveAlarms.clear();
    removeDeactivatedFromLatchingList();




    // all NIBPs should be cleared ---------------------------------------------------------------------
    if (Nibp::NIBP_STATE != NIBP_STATE_START)
        NIBP_Alarms_Cleared = false;
    if (Nibp::NIBP_STATE == NIBP_STATE_START
            && !NIBP_Alarms_Cleared)
    {
        alarmsBoard[NIBP_PHYS_SYS_HIGH] = nullOutput;
        alarmsBoard[NIBP_PHYS_DIA_HIGH] = nullOutput;
        alarmsBoard[NIBP_PHYS_MAP_HIGH] = nullOutput;
        alarmsBoard[NIBP_TECH_USER_STOP] = nullOutput;
        alarmsBoard[NIBP_TECH_OVERPRESSURE] = nullOutput;
        alarmsBoard[NIBP_TECH_RANGE_EXCEEDED] = nullOutput;
        alarmsBoard[NIBP_TECH_AIR_PRESSURE_ERROR] = nullOutput;
        alarmsBoard[NIBP_TECH_SYSTEM_FAILURE] = nullOutput;
        alarmsBoard[NIBP_TECH_MODE_ERROR] = nullOutput;
        alarmsBoard[NIBP_TECH_SELFTEST_FAILED] = nullOutput;
        alarmsBoard[NIBP_PHYS_SYS_LOW] = nullOutput;
        alarmsBoard[NIBP_PHYS_DIA_LOW] = nullOutput;
        alarmsBoard[NIBP_PHYS_MAP_LOW] = nullOutput;
        alarmsBoard[NIBP_TECH_TIMEOUT] = nullOutput;
        alarmsBoard[NIBP_TECH_EXCESSIVE_MOTION] = nullOutput;
        alarmsBoard[NIBP_TECH_WEAK_SIGNAL] = nullOutput;
        alarmsBoard[NIBP_TECH_AIR_LEAK] = nullOutput;
        alarmsBoard[NIBP_TECH_PNEUMATIC_LEAK] = nullOutput;
        alarmsBoard[NIBP_TECH_LOOSE_CUFF] = nullOutput;

        NIBP_Alarms_Cleared = true;
    }
    // -----------------------------------------------------------------------------------------

    // reading from board
    if (!alarmPause)
    {
        foreach (output M, alarmsBoard)
        {
            int M_index = alarmsBoard.indexOf (M);

            if (!isActive(M) /*|| alarmOff || alarmPause*/)
            {
                M.acknowledged = ACKNOWLEDGED_NONE;
                M.blinking = false;
                alarmsBoard.replace(M_index, M);

                if (latching) //picking up the Latched alarm condition for issuing alarm signal
                    addLatchedItem2Lists(M_index);

            }
            else // alarm condition is Active
            {
                // remove any latched duplicate from display lists (when it's been latched before & is active again now)
                //-----------------------------------------------------------
                auto removeLatchedFromList = [&](QList<output>& list, int conditionIndex) {
                    for (int i = 0; i < list.size(); ++i) {
                        if (list[i].conditionIndex == conditionIndex && list[i].latched) {
                            list.removeAt(i);
                            --i;
                        }
                    }
                };
                removeLatchedFromList(currentList_Phys1, M.conditionIndex);
                removeLatchedFromList(currentList_Phys, M.conditionIndex);
                //-----------------------------------------------------------

                if (M.acknowledged != ACKNOWLEDGED_NONE)
                {
                    M.blinking = false;

                    //-----------------------------------------------------------------
                    // DE-ESCALATION      NOT NECESSARY in 60601-1-8
                    //-----------------------------------------------------------------
                    if (M.conditionIndex > ALARM_CONDITIONS_TECH_START && M.conditionIndex < ALARM_CONDITIONS_TECH_END)
                        M = deEscalation (M);
                }
                else
                {
                    if (M.alarmLevel == ALARM_LEVEL_3)
                    {
                        M.blinking = false;
                    }
                    else
                    {
                        M.blinking = true;
                    }

                    // NOTE Latching: saving alarm condition in its board
                    // always the last time is recorded.
                    // (physiologicals only - non-acknowledged). start & end time is handled by getAlarmsBoard ;)
                    if (latching && M.conditionIndex > ALARM_CONDITIONS_PHYS_START && M.conditionIndex < ALARM_CONDITIONS_PHYS_END)
                    {
                        alarmsBoard_Latched.replace (M_index, M);
                    }

                }



                //-----------------------------------------------------------------
                // filling BOX1
                // physiologicals (level = 1)
                //-----------------------------------------------------------------
                if ((M.alarmLevel == ALARM_LEVEL_1)
                        && (M.conditionIndex > ALARM_CONDITIONS_PHYS_START && M.conditionIndex < ALARM_CONDITIONS_PHYS_END)
                        )
                {
                    if (!existInList (M, currentList_Phys1)
                            && !existInList (M, currentList_Phys) // avoiding same object in 2 lists. occures when one item in cycling list is moving to the other queue.
                            )
                    {currentList_Phys1.append(M);}
                }

                //-----------------------------------------------------------------
                // filling BOX2
                // technicals & not message
                //-----------------------------------------------------------------
                if ((M.alarmLevel != ALARM_LEVEL_4 /*&& M.alarmLevel != -1*/)
                        && (M.conditionIndex > ALARM_CONDITIONS_TECH_START && M.conditionIndex < ALARM_CONDITIONS_TECH_END)
                   )
                {
                    if (!existInList (M, currentList_Tech)) {currentList_Tech.append(M);}
                }

                //-----------------------------------------------------------------
                // filling BOX3
                // physiologicals (level > 1 except messages)
                //-----------------------------------------------------------------
                if ((M.conditionIndex > ALARM_CONDITIONS_PHYS_START && M.conditionIndex < ALARM_CONDITIONS_PHYS_END)
                        &&
                        (M.alarmLevel == ALARM_LEVEL_2 || M.alarmLevel == ALARM_LEVEL_3 || M.alarmLevel == ALARM_LEVEL_4))
                {
                    if (!existInList (M, currentList_Phys)
                            && !existInList (M, currentList_Phys1) // avoiding same object in 2 lists. occures when one item in cycling list is moving to the other queue.
                            )
                    {currentList_Phys.append(M);}
                }

                //-----------------------------------------------------------------
                // filling BOX4
                // MSGs
                //-----------------------------------------------------------------
                if (M.alarmLevel == ALARM_LEVEL_4
                        && (M.conditionIndex > ALARM_CONDITIONS_TECH_START && M.conditionIndex < ALARM_CONDITIONS_TECH_END))
                {
                    if (!existInList (M, currentList_MSG)) {currentList_MSG.append(M);}

                }
            }
        }


        // no alarm signals when NIBP phys alarm off----------------------------------------------------------------
        // sys
        if (!Nibp::NIBPSysAlarmActivated)
        {
            foreach (output M, currentList_Phys1)
            {
                if (M.conditionIndex == NIBP_PHYS_SYS_HIGH || M.conditionIndex == NIBP_PHYS_SYS_LOW)
                {
                    currentList_Phys1.removeOne (M);
                    if (Nibp::counter == 0) // invalid nibp measurement data must be cleared when the alarm is disabled.
                    {
                        alarmsBoard.replace (NIBP_PHYS_SYS_HIGH, nullOutput);
                        alarmsBoard.replace (NIBP_PHYS_SYS_LOW, nullOutput);
                    }
                }
            }

            foreach (output M, currentList_Phys)
            {
                if (M.conditionIndex == NIBP_PHYS_SYS_HIGH || M.conditionIndex == NIBP_PHYS_SYS_LOW)
                {
                    currentList_Phys.removeOne (M);
                    if (Nibp::counter == 0) // invalid nibp measurement data must be cleared when the alarm is disabled.
                    {
                        alarmsBoard.replace (NIBP_PHYS_SYS_HIGH, nullOutput);
                        alarmsBoard.replace (NIBP_PHYS_SYS_LOW, nullOutput);
                    }
                }
            }
        }

        // dia
        if (!Nibp::NIBPDiaAlarmActivated)
        {
            foreach (output M, currentList_Phys1)
            {
                if (M.conditionIndex == NIBP_PHYS_DIA_HIGH || M.conditionIndex == NIBP_PHYS_DIA_LOW)
                {
                    currentList_Phys1.removeOne (M);
                    if (Nibp::counter == 0) // invalid nibp measurement data must be cleared when the alarm is disabled.
                    {
                        alarmsBoard.replace (NIBP_PHYS_DIA_HIGH, nullOutput);
                        alarmsBoard.replace (NIBP_PHYS_DIA_LOW, nullOutput);
                    }
                }
            }

            foreach (output M, currentList_Phys)
            {
                if (M.conditionIndex == NIBP_PHYS_DIA_HIGH || M.conditionIndex == NIBP_PHYS_DIA_LOW)
                {
                    currentList_Phys.removeOne (M);
                    if (Nibp::counter == 0) // invalid nibp measurement data must be cleared when the alarm is disabled.
                    {
                        alarmsBoard.replace (NIBP_PHYS_DIA_HIGH, nullOutput);
                        alarmsBoard.replace (NIBP_PHYS_DIA_LOW, nullOutput);
                    }
                }
            }
        }

        // map
        if (!Nibp::NIBPMapAlarmActivated)
        {
            foreach (output M, currentList_Phys1)
            {
                if (M.conditionIndex == NIBP_PHYS_MAP_LOW || M.conditionIndex == NIBP_PHYS_MAP_HIGH)
                {
                    currentList_Phys1.removeOne (M);
                    if (Nibp::counter == 0) // invalid nibp measurement data must be cleared when the alarm is disabled.
                    {
                        alarmsBoard.replace (NIBP_PHYS_MAP_LOW, nullOutput);
                        alarmsBoard.replace (NIBP_PHYS_MAP_HIGH, nullOutput);
                    }
                }
            }

            foreach (output M, currentList_Phys)
            {
                if (M.conditionIndex == NIBP_PHYS_MAP_LOW || M.conditionIndex == NIBP_PHYS_MAP_HIGH)
                {
                    currentList_Phys.removeOne (M);
                    if (Nibp::counter == 0) // invalid nibp measurement data must be cleared when the alarm is disabled.
                    {
                        alarmsBoard.replace (NIBP_PHYS_MAP_LOW, nullOutput);
                        alarmsBoard.replace (NIBP_PHYS_MAP_HIGH, nullOutput);
                    }
                }
            }
        }

    }
    if (alarmPause) // alarm pause state
    {

        for (output &M : alarmsBoard)
        {
            if (isActive(M))
            {
                M.acknowledged = ACKNOWLEDGED_NONE;
                M.blinking = false;
            }
        }
        currentList_MSG.append(alarmPauseObject);
    }
    if (!alarmPause && audioPause)
    {
        currentList_MSG.append(audioPauseObject);
    }

    currentActiveAlarms = currentList_Phys1 + currentList_Phys + currentList_Tech + currentList_MSG;
    for (output &alarm : currentActiveAlarms)
    {
        alarm.smnCode = SMN.value(alarm.conditionIndex, -1);
    }
}

QMap<int, QVariant> WAlarmsMgmt::toQmap(output O)
{

    QMap<int, QVariant> param;
    param.insert(ALARM_PARAM_ACKNOWLEDGED, O.acknowledged);
    param.insert(ALARM_PARAM_CONDITION_INDEX, O.conditionIndex);
    param.insert(ALARM_PARAM_VALUE, O.alarmParameterValue);
    param.insert(ALARM_PARAM_LIM_LOW, O.alarmParameterLimLow);
    param.insert(ALARM_PARAM_LIM_HIGH, O.alarmParameterLimHigh);
    param.insert(ALARM_PARAM_SITUATION, O.physioAlarmSituation);
    param.insert(ALARM_PARAM_TEXT, O.alarmMsg);
    param.insert(ALARM_PARAM_LEVEL, O.alarmLevel);
    param.insert(ALARM_PARAM_END_TIME, O.alarmEndTime);
    param.insert(ALARM_PARAM_START_TIME, O.alarmStartTime);
    param.insert(ALARM_PARAM_ACK_TIME, O.ackTime);
    param.insert(ALARM_PARAM_COLOR, O.alarmColor);
    param.insert(ALARM_PARAM_BLINK, O.blinking);
    param.insert(ALARM_PARAM_SMN, O.smnCode);
    param.insert(ALARM_PARAM_ISNEW, O.isNew);

    return param;
}

void WAlarmsMgmt::handleAlarmSignals() // considering alarm signal termination states...
{
    non_acknowledged_alarms.clear();
    acknowledged_alarms.clear();
    RepNotifier myNotifier;
    myNotifier.setTimestamp (QDateTime::currentMSecsSinceEpoch());
    myNotifier.setAlarmRemnderStatus (REMINDER_OFF); // default for ACK
    myNotifier.setAlarmInterval (30);
    myNotifier.setTarget (EnumPERIPH::SOUND_TARGET_ALARM);

    if (!currentActiveAlarms.isEmpty() && !alarmPause)
    {
            foreach (output M, currentActiveAlarms)
            {
                if (M.acknowledged == false)
                    non_acknowledged_alarms.append(M);
                if (M.acknowledged == true)
                    acknowledged_alarms.append(M);
            }

            if (non_acknowledged_alarms.isEmpty())
            {
                if (!acknowledged_alarms.isEmpty())
                {
                    myNotifier.setAlarmSound (AUDIO_OFF);
                    myNotifier.setAlarmLed (LED_OFF);

                    if (reminderStatus == NOTIFICATION)
                    {
                        if (!(audioOff || audioPause))
                        {
                            myNotifier.setAlarmSound(highestLevelInList(acknowledged_alarms));
                            myNotifier.setAlarmRemnderStatus (reminderStatus);
                            myNotifier.setAlarmInterval (reminderInterval);
                        }
                    }
                    if (reminderStatus == RE_ALARM && !reminderTimer->isActive ())
                    {
                        reminderTimer->start (reminderInterval * 1000); // calls clearAcknowledge()
                    }
                }
            }

            else
            {
                myNotifier.setAlarmLed(highestLevelInList(non_acknowledged_alarms));

                if (!(audioOff || audioPause))
                {
                    myNotifier.setAlarmSound(highestLevelInList(non_acknowledged_alarms));
                    switch (highestLevelInList(non_acknowledged_alarms))
                    {
                    case ALARM_LEVEL_1:
                        myNotifier.setAlarmInterval(INTER_BURST_INTV_HIGH);
                        break;

                    case ALARM_LEVEL_2:
                        myNotifier.setAlarmInterval (INTER_BURST_INTV_MEDIUM);
                        break;

                    case ALARM_LEVEL_3:
                        myNotifier.setAlarmInterval (INTER_BURST_INTV_LOW);
                        break;

                    default:
                        myNotifier.setAlarmInterval (AUDIO_OFF);
                        break;
                    }
                }
                else
                    myNotifier.setAlarmSound (AUDIO_OFF);
            }
    }
    else
    {
        myNotifier.setAlarmLed (LED_OFF);
        myNotifier.setAlarmSound (AUDIO_OFF);
    }
    //Q_EMIT setAlarmSignals(myNotifier);
    sendAlarmSignalsIfChanged(myNotifier);


    // TODO check this condtion. when ALARM OFF, not only the alarm signs
    // are inactivated, but also ????? the active alarms is cleared.
    // refer to collect(). ----- NO!


    // TODO audio OFF should be checked.

}

void WAlarmsMgmt::sendAlarmSignalsIfChanged(RepNotifier currentNotifier)
{
    const bool notifierChanged =
            !hasPreviousNotifier ||
            currentNotifier.target() != previousNotifier.target() ||
            currentNotifier.alarmSound() != previousNotifier.alarmSound() ||
            currentNotifier.alarmLed() != previousNotifier.alarmLed() ||
            currentNotifier.alarmRemnderStatus() != previousNotifier.alarmRemnderStatus() ||
            currentNotifier.alarmInterval() != previousNotifier.alarmInterval();

    if (!notifierChanged)
        return;

    //currentNotifier.setTimestamp(QDateTime::currentMSecsSinceEpoch());
    previousNotifier = currentNotifier;
    hasPreviousNotifier = true;
    Q_EMIT setAlarmSignals(currentNotifier);
}

void WAlarmsMgmt::nextIndex()
{
    if (!currentList_Phys1.isEmpty())
    {
        index_box1 = index_box1 + 1;
        updatedList temporary = cleanList (currentList_Phys1);
        currentList_Phys1= temporary.list;
        index_box1 = index_box1 - temporary.numberOfRemovedItems;
        if (index_box1 >= currentList_Phys1.length())
        {
            index_box1 = 0;
        }
    }
    else
        index_box1 = 0;

    if (!currentList_Tech.isEmpty())
    {
        index_box2 = index_box2 + 1;
        if (index_box2 >= currentList_Tech.length())
        {
            index_box2 = 0;
        }
    }
    else
        index_box2 = 0;

    if (!currentList_Phys.isEmpty())
    {
        index_box3 = index_box3 + 1;
        updatedList temporary = cleanList (currentList_Phys);
        currentList_Phys= temporary.list;
        index_box3 -= temporary.numberOfRemovedItems;
        if (index_box3 >= currentList_Phys.length())
        {
            index_box3 = 0;
        }
    }
    else
        index_box3 = 0;

    if (!currentList_MSG.isEmpty())
    {
        index_box4 = index_box4 + 1;
        if (index_box4 >= currentList_MSG.length())
        {
            index_box4 = 0;
        }
    }
    else
        index_box4 = 0;

}

void WAlarmsMgmt::removeDeactivatedFromLatchingList()
{

    //ECG & ARR oveRlaps --------------------------------------------------
    if (!Ecg::isEcgHrAlarmActivated())
    {
        if (alarmsBoard_Latched.at (ECG_PHYS_HR_HIGH).alarmMsg == "HR HIGH")
            alarmsBoard_Latched.replace (ECG_PHYS_HR_HIGH, nullOutput);

        if (alarmsBoard_Latched.at (ECG_PHYS_HR_LOW).alarmMsg == "HR LOW")
            alarmsBoard_Latched.replace (ECG_PHYS_HR_LOW, nullOutput);
    }
    if (!Ecg::arrCS.TachyAlarmActivated)
    {
        if (alarmsBoard_Latched.at (ECG_PHYS_HR_HIGH).alarmMsg == "TACHY")
            alarmsBoard_Latched.replace (ECG_PHYS_HR_HIGH, nullOutput);
    }
    if (!Ecg::arrCS.BradyAlarmActivated)
    {
        if (alarmsBoard_Latched.at (ECG_PHYS_HR_LOW).alarmMsg == "BRADY")
            alarmsBoard_Latched.replace (ECG_PHYS_HR_LOW, nullOutput);
    }
    if (!Ecg::arrCS.ExtremeTachyAlarmActivated)
    {
        if (alarmsBoard_Latched.at (ECG_PHYS_HR_HIGH).alarmMsg == "EXT TACHY")
            alarmsBoard_Latched.replace (ECG_PHYS_HR_HIGH, nullOutput);
    }
    if (!Ecg::arrCS.ExtremeBradyAlarmActivated)
    {
        if (alarmsBoard_Latched.at (ECG_PHYS_HR_LOW).alarmMsg == "EXT BRADY")
            alarmsBoard_Latched.replace (ECG_PHYS_HR_LOW, nullOutput);
    }


    //ARR --------------------------------------------------
    if (!Ecg::arrCS.ASYSAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_ASYSTOLE, nullOutput);
    }
    if (!Ecg::arrCS.VFibVTachAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_VFIB_VTACH, nullOutput);
    }
    if (!Ecg::arrCS.VTachAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_VTACH, nullOutput);
    }
    if (!Ecg::arrCS.VentBradyAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_VENT_BRADY, nullOutput);
    }
    if (!Ecg::arrCS.RonTAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_RonT, nullOutput);
    }
    if (!Ecg::arrCS.RunPVCAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_Run_PVCs, nullOutput);
    }
    if (!Ecg::arrCS.CoupletAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_Couplet, nullOutput);
    }
    if (!Ecg::arrCS.MultiformPVCAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_Multiform_PVC, nullOutput);
    }
    if (!Ecg::arrCS.PVCAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_PVC, nullOutput);
    }
    if (!Ecg::arrCS.BigeminyAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_Bigeminy, nullOutput);
    }
    if (!Ecg::arrCS.TrigeminyAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_Trigeminy, nullOutput);
    }
    if (!Ecg::arrCS.PacerNotCaptureAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_Pacer_Not_Capture, nullOutput);
    }
    if (!Ecg::arrCS.PacerNotPacingAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_Pacer_Not_Pacing, nullOutput);
    }
    if (!Ecg::arrCS.MissedBeatAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_Missed_Beat, nullOutput);
    }
    if (!Ecg::arrCS.NonsusVTachAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_NonsusVtach, nullOutput);
    }
    if (!Ecg::arrCS.VentRhythmAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_VentRhythm, nullOutput);
    }
    if (!Ecg::arrCS.PauseAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_Pause, nullOutput);
    }
    if (!Ecg::arrCS.IrrRhythmAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_IrrRhythm, nullOutput);
    }
    if (!Ecg::arrCS.AFibAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_AFib, nullOutput);
    }
    if (!Ecg::arrCS.PVCperMinAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_PVCsPerMin, nullOutput);
    }
    if (!Ecg::arrCS.PauseperMinAlarmActivated)
    {
        alarmsBoard_Latched.replace (ARR_PHYS_PausesPerMin, nullOutput);
    }



    //RESP --------------------------------------------------
    if (!Gas::RESPRateAlarmActivated)
    {
        alarmsBoard_Latched.replace (RESP_PHYS_RATE_HIGH, nullOutput);
        alarmsBoard_Latched.replace (RESP_PHYS_RATE_LOW, nullOutput);
    }
    if (!Gas::RESPApneaAlarmActivated)
    {
        alarmsBoard_Latched.replace (RESP_PHYS_APNEA, nullOutput);
    }
    //GAS --------------------------------------------------
    if (!Gas::EtCO2AlarmActivated)
    {
        alarmsBoard_Latched.replace (GAS_PHYS_EtCO2_HIGH, nullOutput);
        alarmsBoard_Latched.replace (GAS_PHYS_EtCO2_LOW, nullOutput);
    }
    if (!Gas::FiCO2AlarmActivated)
    {
        alarmsBoard_Latched.replace (GAS_PHYS_FiCO2_HIGH, nullOutput);
    }
    if (!Gas::AWRRAlarmActivated)
    {
        alarmsBoard_Latched.replace (GAS_PHYS_AWRR_HIGH, nullOutput);
        alarmsBoard_Latched.replace (GAS_PHYS_AWRR_LOW, nullOutput);
    }
    if (!Gas::ApneaGasAlarmActivated)
    {
        alarmsBoard_Latched.replace (GAS_PHYS_CO2_APNEA, nullOutput);
    }



    //SPO2 --------------------------------------------------
    if (!Spo2::SPO2AlarmActivated)
    {
        alarmsBoard_Latched.replace (MASIMO_PHYS_SPO2_HIGH, nullOutput);
        alarmsBoard_Latched.replace (MASIMO_PHYS_SPO2_LOW, nullOutput);
    }



    //NIBP --------------------------------------------------
    if (!Nibp::NIBPSysAlarmActivated)
    {
        alarmsBoard_Latched.replace (NIBP_PHYS_SYS_LOW, nullOutput);
        alarmsBoard_Latched.replace (NIBP_PHYS_SYS_HIGH, nullOutput);
    }
    if (!Nibp::NIBPDiaAlarmActivated)
    {
        alarmsBoard_Latched.replace (NIBP_PHYS_DIA_HIGH, nullOutput);
        alarmsBoard_Latched.replace (NIBP_PHYS_DIA_LOW, nullOutput);
    }
    if (!Nibp::NIBPMapAlarmActivated)
    {
        alarmsBoard_Latched.replace (NIBP_PHYS_MAP_LOW, nullOutput);
        alarmsBoard_Latched.replace (NIBP_PHYS_MAP_HIGH, nullOutput);
    }



    //IBP1 --------------------------------------------------
    if (!Ibp::CS1.IBP_ALARM_SYS_ACTIVATED)
    {
        alarmsBoard_Latched.replace (IBP1_PHYS_SYS_HIGH, nullOutput);
        alarmsBoard_Latched.replace (IBP1_PHYS_SYS_LOW, nullOutput);
    }
    if (!Ibp::CS1.IBP_ALARM_DIA_ACTIVATED)
    {
        alarmsBoard_Latched.replace (IBP1_PHYS_DIA_HIGH, nullOutput);
        alarmsBoard_Latched.replace (IBP1_PHYS_DIA_LOW, nullOutput);
    }
    if (!Ibp::CS1.IBP_ALARM_MEAN_ACTIVATED)
    {
        alarmsBoard_Latched.replace (IBP1_PHYS_MEAN_HIGH, nullOutput);
        alarmsBoard_Latched.replace (IBP1_PHYS_MEAN_LOW, nullOutput);
    }



    //TEMP --------------------------------------------------

    if (!Temp::TEMP1AlarmActivated)
    {
        alarmsBoard_Latched.replace (TEMP_PHYS_T1_HIGH, nullOutput);
        alarmsBoard_Latched.replace (TEMP_PHYS_T1_LOW, nullOutput);
    }
    if (!Temp::TEMP2AlarmActivated)
    {
        alarmsBoard_Latched.replace (TEMP_PHYS_T2_HIGH, nullOutput);
        alarmsBoard_Latched.replace (TEMP_PHYS_T2_LOW, nullOutput);
    }
    if (!Temp::DELTAtAlarmActivated)
    {
        alarmsBoard_Latched.replace (TEMP_PHYS_DT_HIGH, nullOutput);
        alarmsBoard_Latched.replace (TEMP_PHYS_DT_LOW, nullOutput);
    }




    // TODO complete this list to remove deactivated alarms from latching list.
    // careful about conditions which are redundant or not used.
}

void WAlarmsMgmt::addLatchedItem2Lists(int p)
{
    output latchedItem = alarmsBoard_Latched.at (p);
    latchedItem.displayed = false; // we ned it ;)
    latchedItem.latched = true;
    if ((p > ALARM_CONDITIONS_PHYS_START && p < ALARM_CONDITIONS_PHYS_END) && !(latchedItem == nullOutput) && !alarmPause)
    {
        latchedItem.alarmMsg =  QDateTime::fromString (latchedItem.alarmEndTime, "dd.MM.yyyy hh:mm:ss").toString ("hh:mm") + "  " + latchedItem.alarmMsg;
        if (latchedItem.alarmLevel == ALARM_LEVEL_1)
        {
            if (!existInList (latchedItem, currentList_Phys1)) {currentList_Phys1.append(latchedItem);}
        }
        if (latchedItem.alarmLevel == ALARM_LEVEL_2 || latchedItem.alarmLevel == ALARM_LEVEL_3)
        {
            if (!existInList (latchedItem, currentList_Phys))  {currentList_Phys.append(latchedItem);}
        }
    }
}

bool WAlarmsMgmt::existInList(output O, QList<output> list)
{
    bool result = false;
    foreach (output M, list)
    {
        if (M.conditionIndex == O.conditionIndex && M.displayed == O.displayed) // literally, checking the displayed attribute is not useful,
            // Cuz the item with displayed = true, has been removed in cleanList().
        {
            result = true;
        }
    }
    return result;
}

void WAlarmsMgmt::acknowledgement()
{
    if (isDemoActive.load())
    {
        return;
    }

    if (!alarmPause)
    {
        foreach (output M, alarmsBoard) {
            if (isActive(M))
            {
                int M_index = alarmsBoard.indexOf(M);
                M.acknowledged = true;
                M.blinking = false;
                if (M.ackTime == "")
                {
                    M.ackTime = M.alarmEndTime;
                }
                alarmsBoard.replace(M_index, M);
            }
        }


        //----------------------------------------------
        // acknowledge the box list items (queued)
        foreach (output M, currentList_Phys1)
        {
            int M_index = currentList_Phys1.indexOf(M);
            if (M.latched) {currentList_Phys1.removeAt (M_index);}
            else
            {
                M.acknowledged = true;
                M.blinking = false;
                currentList_Phys1.replace(M_index, M);
            }
        }
        foreach (output M, currentList_Phys)
        {
            int M_index = currentList_Phys.indexOf(M);
            if (M.latched) {currentList_Phys.removeAt (M_index);}
            else
            {
                M.acknowledged = true;
                M.blinking = false;
                currentList_Phys.replace(M_index, M);
            }
        }
        foreach (output M, currentList_Tech)
        {
            int M_index = currentList_Tech.indexOf(M);
            M.acknowledged = true;
            M.blinking = false;
            currentList_Tech.replace(M_index, M);
        }
        //----------------------------------------------






        // clearing Latched alarms when acknowledged.
        clearAllLatched ();
    }
}

void WAlarmsMgmt::getalarmsBoard(int alarmCondition, const output alarmParam)
{
    if (isDemoActive.load() || currentDischarge || currentStandby)
    {
        return;
    }
    WAlarmsMgmt::alarmsBoard[alarmCondition].conditionIndex = alarmCondition;
    WAlarmsMgmt::alarmsBoard[alarmCondition].alarmParameterValue = alarmParam.alarmParameterValue;
    WAlarmsMgmt::alarmsBoard[alarmCondition].alarmParameterLimLow = alarmParam.alarmParameterLimLow;
    WAlarmsMgmt::alarmsBoard[alarmCondition].alarmParameterLimHigh = alarmParam.alarmParameterLimHigh;
    WAlarmsMgmt::alarmsBoard[alarmCondition].physioAlarmSituation = alarmParam.physioAlarmSituation;
    WAlarmsMgmt::alarmsBoard[alarmCondition].alarmLevel = alarmParam.alarmLevel;
    WAlarmsMgmt::alarmsBoard[alarmCondition].alarmColor = setAlarmColor (alarmParam.alarmLevel);
    WAlarmsMgmt::alarmsBoard[alarmCondition].alarmEndTime = alarmParam.alarmEndTime;
    WAlarmsMgmt::alarmsBoard[alarmCondition].alarmMsg = alarmParam.alarmMsg;

    if (WAlarmsMgmt::alarmsBoard[alarmCondition].alarmStartTime == "" || alarmParam.alarmEndTime == "") // filled once when is active - whether it's null to be filled or it should be filled as null.
    {
        WAlarmsMgmt::alarmsBoard[alarmCondition].alarmStartTime = alarmParam.alarmEndTime;
    }

    if ((WAlarmsMgmt::alarmsBoard[alarmCondition].acknowledged && WAlarmsMgmt::alarmsBoard[alarmCondition].ackTime == "") || alarmParam.alarmEndTime == "")// filled once when is acknowledged - whether it's null to be filled or it should be filled as null.
    {
        WAlarmsMgmt::alarmsBoard[alarmCondition].ackTime = alarmParam.alarmEndTime;
    }
}

void WAlarmsMgmt::clearAcknowledge()
{
    output P;
    foreach (output M, acknowledged_alarms)
    {
        P = M;
        P.acknowledged = false;
        P.blinking     = true;
        alarmsBoard.replace (P.conditionIndex, P);
    }
}

void WAlarmsMgmt::pauseHandler()
{
    //-----------------------------------------------------------------
    // 1. Initial Alarm Pause
    //-----------------------------------------------------------------

    if (!initialAlarmOff)
    {
        if (initialAlarmPausePeriod >= 0)
        {
            int minutes = initialAlarmPausePeriod / 60;
            int seconds = initialAlarmPausePeriod % 60;
            alarmPauseObject.alarmMsg =
                    QString("Alarm Pause  %1:%2")
                    .arg(minutes)
                    .arg(seconds, 2, 10, QLatin1Char('0'));
            --initialAlarmPausePeriod;
            return;
        }
        else
        {
            alarmPauseObject.alarmMsg = "Alarm Pause";
            initialAlarmPausePeriod = 0;
            initialAlarmOff = true;
            alarmPause = false;
            return;
        }
    }

    //-----------------------------------------------------------------
    // 2. User-Set Pause (Alarm/Audio)
    //-----------------------------------------------------------------

    if (timedPause)
    {
        if (alarmPause && pauseInterval > 0)
        {
            --pauseInterval;
            int minutes = pauseInterval / 60;
            int seconds = pauseInterval % 60;
            alarmPauseObject.alarmMsg =
                    QString("Alarm Pause  %1:%2")
                    .arg(minutes)
                    .arg(seconds, 2, 10, QLatin1Char('0'));    }
        else if (!alarmPause && audioPause && pauseInterval > 0)
        {
            --pauseInterval;
            int minutes = pauseInterval / 60;
            int seconds = pauseInterval % 60;
            audioPauseObject.alarmMsg =
                    QString("Audio Pause  %1:%2")
                    .arg(minutes)
                    .arg(seconds, 2, 10, QLatin1Char('0'));    }
        else if (pauseInterval <= 0)
        {
            alarmPause = false;
            audioPause = false;
        }
    }
}

void WAlarmsMgmt::getAlarmSettingData(RepAlarmSetting value)
{
    dischargeRep = value;

    if (value.acknowledge())
    {
        WAlarmsMgmt::acknowledgement();
    }

    switch (value.reminderInterval ())
    {
    case REMINDER_INTERVAL_1MIN:
        reminderInterval = 60;
        break;

    case REMINDER_INTERVAL_2MIN:
        reminderInterval = 120;

        break;

    case REMINDER_INTERVAL_3MIN:
        reminderInterval = 180;

        break;

    case REMINDER_INTERVAL_5MIN:
        reminderInterval = 300;

        break;

    case REMINDER_INTERVAL_10MIN:
        reminderInterval = 600;

        break;

    default:
        reminderInterval = 30;
        break;
    }

    switch (value.reminderStatus ())
    {
    case REMINDER_STATE_OFF:
        reminderStatus = REMINDER_OFF;
        break;

    case REMINDER_STATE_REALARM:
        reminderStatus = RE_ALARM;
        break;

    case REMINDER_STATE_NOTIFICATION:
        reminderStatus = NOTIFICATION;
        break;

    default:
        reminderStatus = REMINDER_OFF;
        break;
    }

    timedPause =  (value.pauseInterval () == PAUSE_INTERVAL_PERMANENT ? false : true);

    switch (value.pauseInterval ())
    {
    case PAUSE_INTERVAL_1MIN:
        pauseInterval = 60;
        break;

    case PAUSE_INTERVAL_2MIN:
        pauseInterval = 2 * 60;
        break;

    case PAUSE_INTERVAL_3MIN:
        pauseInterval = 3 * 60;
        break;

    case PAUSE_INTERVAL_PERMANENT:
        alarmPauseObject.alarmMsg =
                    initialAlarmOff && value.pauseState() == PAUSE_STATE_ALARM
                    ? "Alarm Off"
                    : "Alarm Pause";
        audioPauseObject.alarmMsg = "Audio Off";
        break;

    default:
        break;
    }


    if (value.alarmPause () && (initialAlarmOff || (!currentDischarge && previousDischarge) || (!currentStandby && previousStandby))) // clicked on or coming out from discharge/standby
    {
        if (value.pauseState () == PAUSE_STATE_AUDIO)
        {
            desiredAlarm = false;
            desiredAudio = true;
        }
        else
        {
            desiredAlarm = true;
            desiredAudio = false;
        }
    }
    if (!value.alarmPause ()) // clicked off
    {
        desiredAlarm = false;
        desiredAudio = false;
    }




    const bool stateChanged = alarmPause != desiredAlarm || audioPause != desiredAudio;

    alarmPause = desiredAlarm;
    audioPause = desiredAudio;

    // Preserve the existing cancellation behavior.
    if (stateChanged && !alarmPause && !audioPause)
    {
        if (!initialAlarmOff && initialAlarmPausePeriod > 0)
        {
            initialAlarmOff = true;
            initialAlarmPausePeriod = 0;
        }
    }

    auto timedText = [](const QString& title, int seconds) -> QString
    {
        seconds = qMax(0, seconds);

        return QString("%1  %2:%3")
                .arg(title)
                .arg(seconds / 60)
                .arg(seconds % 60, 2, 10, QLatin1Char('0'));
    };

    // Refresh text on every settings message, including repeated settings.
    // The initial pause always takes priority over the user pause interval.
    if (!initialAlarmOff)
    {
        alarmPauseObject.alarmMsg =
                timedText("Alarm Pause", initialAlarmPausePeriod);
    }
    else if (timedPause)
    {
        alarmPauseObject.alarmMsg =
                timedText("Alarm Pause", pauseInterval);

        audioPauseObject.alarmMsg =
                timedText("Audio Pause", pauseInterval);
    }
    else
    {
        alarmPauseObject.alarmMsg = "Alarm Off";
        audioPauseObject.alarmMsg = "Audio Off";
    }

}



WAlarmsMgmt::updatedList WAlarmsMgmt::cleanList(QList<output> list)
{
    updatedList F;
    int cntr = 0;
    foreach (output M, list)
    {
        if (M.displayed == false)
        {
            F.list.append (M);
            cntr ++;
        }
    }
    F.numberOfRemovedItems = list.length () - cntr;
    return F;
}

moduleAlarm::output WAlarmsMgmt::deEscalation(output z)
{
    // A: to be cleared
       if (
               z.conditionIndex == ECG_TECH_SIGNAL_WEAK                        ||
               z.conditionIndex == NIBP_TECH_USER_STOP                         ||
               z.conditionIndex == NIBP_TECH_LOOSE_CUFF                        ||
               z.conditionIndex == NIBP_TECH_AIR_LEAK                          ||
               z.conditionIndex == NIBP_TECH_AIR_PRESSURE_ERROR                ||
               z.conditionIndex == NIBP_TECH_WEAK_SIGNAL                       ||
               z.conditionIndex == NIBP_TECH_PNEUMATIC_LEAK                    ||
               z.conditionIndex == NIBP_TECH_RANGE_EXCEEDED                    ||
               z.conditionIndex == NIBP_TECH_EXCESSIVE_MOTION                  ||
               z.conditionIndex == NIBP_TECH_OVERPRESSURE                      ||
               z.conditionIndex == NIBP_TECH_TIMEOUT                           ||
               z.conditionIndex == NIBP_TECH_MODE_ERROR                        ||
               z.conditionIndex == MASIMO_TECH_NO_SENSOR                       ||
               z.conditionIndex == MASIMO_TECH_NO_CABLE                        ||
               z.conditionIndex == MASIMO_TECH_NO_ADHESIVE_SENSOR              ||
               z.conditionIndex == IBP1_TECH_NO_SENSOR                         ||
               z.conditionIndex == IBP1_TECH_NO_SENSOR_UNABLE_CALIBRATE        ||
               z.conditionIndex == IBP1_TECH_OVERRANGE_UNABLE_CALIBRATE        ||
               z.conditionIndex == IBP1_TECH_UNSTABLE_PRESSURE_UNABLE_CALIBRATE||
               z.conditionIndex == IBP1_TECH_NO_SENSOR_UNABLE_ZERO             ||
               z.conditionIndex == IBP1_TECH_OVERRANGE_FAILED_ZEROING          ||
               z.conditionIndex == IBP1_TECH_UNSTABLE_PRESSURE_UNABLE_ZERO     ||
               z.conditionIndex == IBP2_TECH_NO_SENSOR                         ||
               z.conditionIndex == IBP2_TECH_NO_SENSOR_UNABLE_CALIBRATE        ||
               z.conditionIndex == IBP2_TECH_OVERRANGE_UNABLE_CALIBRATE        ||
               z.conditionIndex == IBP2_TECH_UNSTABLE_PRESSURE_UNABLE_CALIBRATE||
               z.conditionIndex == IBP2_TECH_NO_SENSOR_UNABLE_ZERO             ||
               z.conditionIndex == IBP2_TECH_OVERRANGE_FAILED_ZEROING          ||
               z.conditionIndex == IBP2_TECH_UNSTABLE_PRESSURE_UNABLE_ZERO     ||
               z.conditionIndex == GAS_TECH_CO2_NO_ADAPTER                     ||
               z.conditionIndex == GAS_TECH_CO2_NO_SENSOR                      ||
               z.conditionIndex == GAS_TECH_CO2_STANDBY                        ||
               z.conditionIndex == GAS_TECH_UNABLE_ZERO_WARMUP                 ||
               z.conditionIndex == GAS_TECH_ZERO_IN_PROGRESS                   ||
               z.conditionIndex == BFA_TECH_LINK_OFF
               // TODO complete IBP channels
               )
           z = nullOutput;

       // B: to be prompt
       if (
               z.conditionIndex == ECG_TECH_NO_CABLE                            ||
               z.conditionIndex == ECG_TECH_CHECK_R_OR_ALL                      ||
               z.conditionIndex == ECG_TECH_CHECK_L_OR_ALL                      ||
               z.conditionIndex == ECG_TECH_CHECK_F_OR_ALL                      ||
               z.conditionIndex == ECG_TECH_CHECK_F                             ||
               z.conditionIndex == ECG_TECH_CHECK_R                             ||
               z.conditionIndex == ECG_TECH_CHECK_L                             ||
               z.conditionIndex == ECG_TECH_CHECK_C                             ||
               z.conditionIndex == ECG_TECH_CHECK_C1                            ||
               z.conditionIndex == ECG_TECH_CHECK_C2                            ||
               z.conditionIndex == ECG_TECH_CHECK_C3                            ||
               z.conditionIndex == ECG_TECH_CHECK_C4                            ||
               z.conditionIndex == ECG_TECH_CHECK_C5                            ||
               z.conditionIndex == ECG_TECH_CHECK_C6                            ||
               z.conditionIndex == ECG_TECH_CHECK_ALL                           ||
               z.conditionIndex == NIBP_TECH_SELFTEST_FAILED                    ||
               z.conditionIndex == MASIMO_TECH_CABLE_NEAR_EXPIRATION            ||
               z.conditionIndex == MASIMO_TECH_SENSOR_EXPIRED                   ||
               z.conditionIndex == MASIMO_TECH_SENSOR_NEAR_EXPIRATION           ||
               z.conditionIndex == MASIMO_TECH_SENSOR_OFF                       ||
               z.conditionIndex == MASIMO_TECH_ADHESIVE_SENSOR_NEAR_EXPIRATION  ||
               z.conditionIndex == RESP_TECH_CHECK_LEADS                        ||
               z.conditionIndex == IBP1_TECH_STATIC_PRESSURE                    ||
               z.conditionIndex == IBP2_TECH_STATIC_PRESSURE                    ||
               z.conditionIndex == GAS_TECH_CO2_INVALID                         ||
               z.conditionIndex == GAS_TECH_REPLACE_ADAPTER                     ||
               z.conditionIndex == GAS_TECH_CO2_STANDBY                         ||
               z.conditionIndex == BFA_TECH_ELECTRODE_ALM                       ||
               z.conditionIndex == BFA_TECH_SQI_LOW                             ||
               z.conditionIndex == BFA_TECH_IMPEDANCE_HIGH                      ||
               z.conditionIndex == BFA_TECH_ARTIFACT

               )
       {
           z.alarmLevel = ALARM_LEVEL_4;
           z.alarmColor = ALARM_COLOR_GRAY;
       }


       // C: others, just remain acknowledged.
       // nothing to do with them.
       return z;
}

void WAlarmsMgmt::getDemoStatus(bool status)
{
    if (status)
    {
        isDemoActive.store (true);

        QList <output> tempBoard;
        for (int iii = 0; iii < ALARM_CONDITIONS_NUM_SIZE; iii++)
        {
            tempBoard.append(moduleAlarm::nullOutput);
        }

        output O;
        QDateTime date = QDateTime::currentDateTime ();
        QString formattedTime = date.toString ("dd.MM.yyyy hh:mm:ss");
        //-------------------------------------- TACHY
        O.alarmEndTime = formattedTime;
        O.conditionIndex = ECG_PHYS_HR_HIGH;
        O.alarmParameterValue = 80;
        O.alarmMsg = "TACHY";
        O.alarmLevel = ALARM_LEVEL_1;
        O.alarmColor = ALARM_COLOR_RED;
        O.alarmParameterLimLow = -1;
        O.alarmParameterLimHigh = -1;
        O.physioAlarmSituation = -1;
        O.acknowledged = true;
        tempBoard.replace(O.conditionIndex, O);

        //-------------------------------------- IBP SYS HIGH
        O.conditionIndex = IBP1_PHYS_SYS_HIGH;
        O.alarmParameterValue = 120;
        O.alarmMsg = "IBP 1 SYS HIGH";
        O.alarmLevel = ALARM_LEVEL_1;
        O.alarmColor = ALARM_COLOR_RED;
        O.alarmParameterLimLow = 90;
        O.alarmParameterLimHigh = 110;
        O.physioAlarmSituation = ALARM_SITUATION_HIGH;
        O.acknowledged = false;
        tempBoard.replace(O.conditionIndex, O);

        //-------------------------------------- SPO2 LOW
        O.conditionIndex = MASIMO_PHYS_SPO2_LOW;
        O.alarmParameterValue = 60;
        O.alarmMsg = "SPO2 LOW";
        O.alarmLevel = ALARM_LEVEL_2;
        O.alarmColor = ALARM_COLOR_YELLOW;
        O.alarmParameterLimLow = 96;
        O.alarmParameterLimHigh = 98;
        O.physioAlarmSituation = ALARM_SITUATION_LOW;
        O.acknowledged = false;
        tempBoard.replace(O.conditionIndex, O);

        //-------------------------------------- RESP RATE LOW
        O.conditionIndex = RESP_PHYS_RATE_LOW;
        O.alarmParameterValue = 20;
        O.alarmMsg = "RESP RATE LOW";
        O.alarmLevel = ALARM_LEVEL_3;
        O.alarmColor = ALARM_COLOR_CYAN;
        O.alarmParameterLimLow = 30;
        O.alarmParameterLimHigh = 40;
        O.physioAlarmSituation = ALARM_SITUATION_LOW;
        O.acknowledged = false;
        tempBoard.replace(O.conditionIndex, O);

        //-------------------------------------- CHECK C4
        O.conditionIndex = ECG_TECH_CHECK_C4;
        O.alarmParameterValue = -1;
        O.alarmMsg = "ECG CHECK C4";
        O.alarmLevel = ALARM_LEVEL_2;
        O.alarmColor = ALARM_COLOR_YELLOW;
        O.alarmParameterLimLow = -1;
        O.alarmParameterLimHigh = -1;
        O.physioAlarmSituation = -1;
        O.acknowledged = false;
        tempBoard.replace(O.conditionIndex, O);

        //-------------------------------------- CHECK C3
        O.conditionIndex = ECG_TECH_CHECK_C3;
        O.alarmParameterValue = -1;
        O.alarmMsg = "ECG CHECK C3";
        O.alarmLevel = ALARM_LEVEL_4;
        O.alarmColor = ALARM_COLOR_GRAY;
        O.alarmParameterLimLow = -1;
        O.alarmParameterLimHigh = -1;
        O.physioAlarmSituation = -1;
        O.acknowledged = true;
        tempBoard.replace(O.conditionIndex, O);

        //-------------------------------------- FAKE: LOW BATTERY
        O.conditionIndex = NIBP_TECH_SELFTEST_FAILED;
        O.alarmParameterValue = -1;
        O.alarmMsg = "NETWORK DISCONNECT";
        O.alarmLevel = ALARM_LEVEL_4;
        O.alarmColor = ALARM_COLOR_GRAY;
        O.alarmParameterLimLow = -1;
        O.alarmParameterLimHigh = -1;
        O.physioAlarmSituation = -1;
        O.acknowledged = true;
        tempBoard.replace(O.conditionIndex, O);



        {
            alarmsBoard.clear ();
            alarmsBoard = tempBoard;
        }
    }
    else
    {
        isDemoActive.store (false);
    }
}

int WAlarmsMgmt::highestLevelInList(QList<output> list)
{
    int localMax = 5;
    foreach (output M, list)
    {
        if (localMax > M.alarmLevel && !M.alarmMsg.contains ("Audio")) // ignore audio pause/off ;(
            localMax = M.alarmLevel;
    }
    return localMax;
}

int WAlarmsMgmt::setAlarmColor(int P)
{
    int alarmColor;

    switch (P)
    {


    case ALARM_LEVEL_1:
        alarmColor = ALARM_COLOR_RED;
        break;

    case ALARM_LEVEL_2:
        alarmColor = ALARM_COLOR_YELLOW;
        break;

    case ALARM_LEVEL_3:
        alarmColor = ALARM_COLOR_CYAN;
        break;

    case ALARM_LEVEL_4:
        alarmColor = ALARM_COLOR_GRAY;
        break;

    default:
        alarmColor = -1;
    }
    return alarmColor;
}

void WAlarmsMgmt::initializePeripheral()
{
    RepNotifier myNotifier;
    myNotifier.setAlarmLed(PERIPHERAL_TEST);
    myNotifier.setAlarmSound(PERIPHERAL_TEST);
    myNotifier.setAlarmRemnderStatus(-1);
    myNotifier.setTarget (EnumPERIPH::SOUND_TARGET_ALARM);
    //Q_EMIT setAlarmSignals(myNotifier);
    sendAlarmSignalsIfChanged(myNotifier);



    periphInit.soundTest = true;
    periphInit.ledTest  = true;
}

void WAlarmsMgmt::handleDischarge (bool DischargeStatus)
{
    currentDischarge = DischargeStatus;
    if (currentDischarge && !previousDischarge) // patient discharged
    {
        QList <output> tempBoard;
        for (int iii = 0; iii < ALARM_CONDITIONS_NUM_SIZE; iii++)
        {
            tempBoard.append(moduleAlarm::nullOutput);
        }
        alarmsBoard = tempBoard;
        currentList_Phys1.clear ();
        currentList_Phys.clear ();
        currentList_MSG.clear ();
        currentList_Tech.clear ();
        // JUST MAKE A SITUATION WHICH DIFFERS FROM
        // THE "NEW PATIENT" STATE FOR BEING ABLE
        // TO BE DETECTED IN getAlarmSettingData

        timedPause = false;
        alarmPause = false;
        audioPause = false;
        previousDischarge = currentDischarge;
    }
    if (!currentDischarge && previousDischarge) // re-starting Alarm for New patient
    {
        // making new alarm state different from dischrge state
        // to start over the initial ALARM OFF.
        QTimer::singleShot(0, this, [this]() {

            dischargeRep.setAlarmPause (true);
            dischargeRep.setPauseState (PAUSE_STATE_ALARM);

            initialAlarmOff = false;
            initialAlarmPausePeriod = 2 * 60;
            getAlarmSettingData(dischargeRep);
        });

        QTimer::singleShot(0, this, [this]() {
            previousDischarge = currentDischarge;
        });
    }
}

void WAlarmsMgmt::handleStandby(bool StandbyStatus)
{
    currentStandby = StandbyStatus;

    if (currentStandby && !previousStandby)
    {
        QList<output> tempBoard;
        for (int i = 0; i < ALARM_CONDITIONS_NUM_SIZE; ++i)
            tempBoard.append(moduleAlarm::nullOutput);

        alarmsBoard = tempBoard;

        currentList_Phys1.clear();
        currentList_Phys.clear();
        currentList_MSG.clear();
        currentList_Tech.clear();

        timedPause = false;
        alarmPause = false;
        audioPause = false;
    }
    else if (!currentStandby && previousStandby)
    {
        RepAlarmSetting standbyRep = dischargeRep;
        standbyRep.setAlarmPause(true);
        standbyRep.setPauseState(PAUSE_STATE_ALARM);

        initialAlarmOff = false;
        initialAlarmPausePeriod = 2 * 60;

        getAlarmSettingData(standbyRep);
    }

    previousStandby = currentStandby;
}

void WAlarmsMgmt::markNewAlarms(QList<output>& currentList, const QList<output>& oldList)
{
    if (currentList.isEmpty())
        return;

    for (output& item : currentList)
    {
        if (!(item.conditionIndex> ALARM_CONDITIONS_PHYS_START && item.conditionIndex < ALARM_CONDITIONS_PHYS_END))
        {
            item.isNew = false;
            continue;
        }

        bool found = false;

        for (const output& oldItem : oldList)
        {
            if (item.conditionIndex == oldItem.conditionIndex)
            {
                found = true;
                break;
            }
        }
        item.isNew = !found;
    }
}

void WAlarmsMgmt::clearAllLatched() // TODO: called when latching is off
{
    for (int i = ALARM_CONDITIONS_PHYS_START; i < ALARM_CONDITIONS_PHYS_END; ++i)
        alarmsBoard_Latched.replace(i, moduleAlarm::nullOutput);

    auto removeLatched = [](QList<output>& list) {
        for (int i = 0; i < list.size(); ++i) {
            if (list[i].latched)
                list.removeAt(i--);
        }
    };
    removeLatched(currentList_Phys1);
    removeLatched(currentList_Phys);
}
