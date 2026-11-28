#include "settingmanager.h"


void SettingsManager::initializeDefaultSettings() {

    settings->beginGroup("General");
    bool isFirstRun = settings->value("FirstRun", true).toBool();
    settings->endGroup();
    if (isFirstRun) {

        settings->beginGroup("General");
        settings->setValue("Version", applicationVersion);
        settings->setValue("FirstRun", false);
        settings->setValue("Language", "English");
        settings->endGroup();

//        settings->beginGroup("Patient");
//        settings->setValue("patient/firstName", "");
//        settings->setValue("patient/lastName", "");
//        settings->setValue("patient/dOB", "");
//        settings->setValue("patient/blod", "");
//        settings->setValue("patient/roomNo", "");
//        settings->setValue("patient/bedNo", 0);
//        settings->setValue("patient/weight", "");
//        settings->setValue("patient/height", "");
//        settings->setValue("patient/category", "");
//        settings->setValue("patient/gender", "");
//        settings->setValue("patient/patient", "");
//        settings->endGroup();

        settings->beginGroup("Ecg");
        settings->setValue("ecg/gain", ECG_GAIN_AUTO);
        settings->setValue("ecg/sweep", ECG_SWEEP_12_5);
        settings->setValue("ecg/source", ECG_SOURCE_AUTO);
        settings->setValue("ecg/filter", ECG_FILTER_NORMAL);
        settings->setValue("ecg/wire", ECG_WIRE_3);
        settings->setValue("ecg/lead", ECG_LEAD_II);
        settings->setValue("ecg/paceDetect", false);
        settings->setValue("ecg/noiseDetect", false);
        settings->setValue("ecg/smartLead", false);
        settings->setValue("ecg/analysisMode", ECG_WIRE_3);
        settings->setValue("ecg/sd/stAnalyze", false);
        settings->setValue("ecg/sd/jShift", 50);
        settings->setValue("ecg/sd/isoShift", -80);
        settings->setValue("ecg/sd/stOffset", ECG_ST_POINT_J_60);
        settings->setValue("ecg/sd/stAdjust", false);
        settings->endGroup();

        settings->beginGroup("Spo2");
        settings->setValue("spo2/averageTime", SPO2_AVERAGETIME_2_4);
        settings->setValue("spo2/sensivityMode", SPO2_SENSIVITYMODE_MAXIMUM);
       // settings->setValue("spo2/displayModeId", SPO2_DISPLAYMODE_PI_PR_PVI);
        settings->setValue("spo2/plethSweep", SPO2_SWEEP_12_5);
        settings->setValue("spo2/prSource", SPO2_PRSOURCE_AUTO);
       // settings->setValue("spo2/startModeID", 0);
       // settings->setValue("spo2/fastMode", SPO2_ALGORITHM_FAST_OFF);
        settings->endGroup();

        settings->beginGroup("Resp");
        settings->setValue("resp/lead", RESP_LEAD_RA_LA);
        settings->setValue("resp/gain", RESP_GAIN_1);
        settings->setValue("resp/sweep", RESP_SWEEP_12_5);
        settings->endGroup();

        settings->beginGroup("Temp");
        settings->setValue("temp/unit", TEMP_UNIT_C);
        settings->setValue("temp/t1Label", TEMP_T1_LABEL_T1);
        settings->setValue("temp/t2Label", TEMP_T2_LABEL_T2);
        settings->endGroup();

        settings->beginGroup("IBP");
        settings->setValue("ibp/label", IBP_LABEL_IBP);
        settings->setValue("ibp/highScale", 0);
        settings->setValue("ibp/filter", IBP_FILTER_22);
        settings->setValue("ibp/lowScale", 3);
        settings->setValue("ibp/unit", IBP_UNIT_mmHg);
        settings->setValue("ibp/alwaysAutoScale", false);
        settings->setValue("ibp/sweep", IBP_SWEEP_3);
        settings->setValue("ibp/artCathDisconnectALM", false);
        settings->setValue("ibp/grid", false);
        settings->setValue("ibp/ppvMeasurement", false);
        settings->endGroup();

        settings->beginGroup("Nibp");
        settings->setValue("nibp/unit", NIBP_UNIT_mmHg);
        settings->setValue("nibp/initialPressure", NIBP_INITIALPRESSURE_ADULT_80);
        settings->setValue("nibp/interval", NIBP_INTERVL_MANUAL);
        settings->setValue("nibp/intervalAutoTime", NIBP_INTERVAL_AUTO_TIME_5_MIN);
        settings->setValue("nibp/showPr", false);
        settings->setValue("nibp/startMode", NIBP_STARTMODE_INTERVAL);
        settings->endGroup();

        settings->beginGroup("Record");
        settings->endGroup();

        settings->beginGroup("Network");
        settings->endGroup();




    }

    settings->sync(); // Ensure all changes are saved
}
