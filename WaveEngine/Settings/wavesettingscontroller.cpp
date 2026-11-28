#include "wavesettingscontroller.h"

// ─── ECG ───────────────────────────────────────────────

void WaveSettingsController::sweepCallbackEcg(int value)
{
    WaveChannel &ecg = m_registry.ecg();

    switch (value) {
    case ECG_SWEEP_12_5:
        ecg.sweep().setSweepMM(12.5);
        ecg.t_sweep.text = "12.5 mm/s";
        for(auto &lead : m_registry.ecgFullScreenChannels())
            lead.sweep().setSweepMM(12.5);
        break;
    case ECG_SWEEP_25:
        ecg.sweep().setSweepMM(25);
        ecg.t_sweep.text = "25 mm/s";
        for(auto &lead : m_registry.ecgFullScreenChannels())
            lead.sweep().setSweepMM(25);
        break;
    case ECG_SWEEP_50:
        ecg.sweep().setSweepMM(50);
        ecg.t_sweep.text = "50 mm/s";
        for(auto &lead : m_registry.ecgFullScreenChannels())
            lead.sweep().setSweepMM(50);
        break;
    }

    m_registry.resetAll();
}

void WaveSettingsController::gainCallbackEcg(int value)
{
    WaveChannel &ecg = m_registry.ecg();

    m_ecgGainSetting = value;
    updateGainText();

    constexpr float kMmPerMvAtGain1 = 10.0f;   // ← این عدد رو تأیید کنید

    float gainMultiplier = 1.0f;

    switch(value) {
    case ECG_GAIN_0_25:
        gainMultiplier = 0.5f; //2 mv
        ecg.t_mv.text = "2mV";
        ecg.t_mv.color = QColor(Qt::yellow).darker(150);
        for(auto &lead : m_registry.ecgFullScreenChannels()){
            lead.t_mv.text = "2mV";
            lead.t_mv.color = QColor(Qt::yellow).darker(150);
        }

        break;
    case ECG_GAIN_0_5:
        gainMultiplier = 0.5f;  //1 mv
        ecg.t_mv.text = "1mV";
        ecg.t_mv.color = QColor(Qt::white).darker(150);
        for(auto &lead : m_registry.ecgFullScreenChannels()){
            lead.t_mv.text = "1mV";
            lead.t_mv.color = QColor(Qt::white).darker(150);
        }
        break;
    case ECG_GAIN_1:
        gainMultiplier = 1.0f;  //1 mv
        ecg.t_mv.text = "1mV";
        ecg.t_mv.color = QColor(Qt::white).darker(150);
        for(auto &lead : m_registry.ecgFullScreenChannels()){
            lead.t_mv.text = "1mV";
            lead.t_mv.color = QColor(Qt::white).darker(150);
        }
        break;
    case ECG_GAIN_2:
        gainMultiplier = 2.0f;  //1 mv
        ecg.t_mv.text = "1mV";
        ecg.t_mv.color = QColor(Qt::white).darker(150);
        for(auto &lead : m_registry.ecgFullScreenChannels()){
            lead.t_mv.text = "1mV";
            lead.t_mv.color = QColor(Qt::white).darker(150);
        }
        break;
    case ECG_GAIN_4:
        gainMultiplier = 2.0f;  //0.5 mv
        ecg.t_mv.text = "0.5mV";
        ecg.t_mv.color = QColor(Qt::yellow).darker(150);
        for(auto &lead : m_registry.ecgFullScreenChannels()){
            lead.t_mv.text = "0.5mV";
            lead.t_mv.color = QColor(Qt::yellow).darker(150);
        }
        break;
    }

    float heightMm = kMmPerMvAtGain1 * gainMultiplier;

    m_registry.ecg().setCalibrationTickHeightMm(heightMm);

    for(auto &lead : m_registry.ecgFullScreenChannels())
        lead.setCalibrationTickHeightMm(heightMm);




}

void WaveSettingsController::reportMeasuredEcgGain(int gain)
{
    if(gain >= ECG_GAIN_AUTO && gain < ECG_GAIN_NUM_SIZE)
    {
        if(m_ecgGain != gain)
        {
            m_ecgGain = gain;
            updateGainText();
        }
    }
}

void WaveSettingsController::updateGainText()
{
    WaveChannel &ecg = m_registry.ecg();

    QString gain = QString::number(m_ecgGain);

    switch (m_ecgGain) {
    case ECG_GAIN_0_25: gain = "0.25"; break;
    case ECG_GAIN_0_5:  gain = "0.5";  break;
    case ECG_GAIN_1:    gain = "1";    break;
    case ECG_GAIN_2:    gain = "2";    break;
    case ECG_GAIN_4:    gain = "4";    break;
    }

    ecg.t_gain.text = "X" + gain;

    if(m_ecgGainSetting == ECG_GAIN_AUTO)
        ecg.t_gain.text = "X" + gain + " (Auto)";
}

void WaveSettingsController::leadCallbackEcg(int value)
{
    m_ingestor.setSelectedEcgLead(value);

    static constexpr const char *leadNames[] = {
        "I", "II", "III", "aVR", "aVL", "aVF",
        "V1", "V2", "V3", "V4", "V5", "V6"
    };

    WaveChannel &ecg = m_registry.ecg();

    if(value >= 0 && value < ECG_LEAD_NUM_SIZE)
        ecg.t_lead.text = leadNames[value];
    else
        ecg.t_lead.text.clear();
}

void WaveSettingsController::filterCallbackEcg(int value)
{
    static constexpr const char *filterNames[] = {
        "Normal", "Diagnosis", "Extended", "Monitor"
    };

    WaveChannel &ecg = m_registry.ecg();

    if(value >= 0 && value < ECG_FILTER_NUM_SIZE)
        ecg.t_filter.text = filterNames[value];
    else
        ecg.t_filter.text.clear();
}

void WaveSettingsController::paceDetectCallbackEcg(bool value)
{
    m_ingestor.setPaceDetectEnabled(value);
}

void WaveSettingsController::isActiveCallbackEcg(bool value)
{
    m_isActiveEcg = value;
}

void WaveSettingsController::setEcgSignalValid(bool valid)
{
    m_registry.ecg().setDashed(!valid);
}

void WaveSettingsController::setEcg12SignalValid(int lead, bool valid)
{
    m_registry.ecgFullScreen(lead).setDashed(!valid);
}

// ─── SPO2 ──────────────────────────────────────────────

void WaveSettingsController::sweepCallbackSpo2(int value)
{
    WaveChannel &spo2 = m_registry.spo2();

    switch (value) {
    case SPO2_SWEEP_12_5:
        spo2.sweep().setSweepMM(12.5);
        spo2.t_sweep.text = "12.5 mm/s";
        break;
    case SPO2_SWEEP_25:
        spo2.sweep().setSweepMM(25);
        spo2.t_sweep.text = "25 mm/s";
        break;
    }

    m_registry.resetAll();
}

void WaveSettingsController::sensivityCallbackSpo2(int value)
{
    static constexpr const char *sensitivityNames[] = {
        "Maximum", "Normal", "APOD"
    };

    WaveChannel &spo2 = m_registry.spo2();

    if(value >= 0 && value < SPO2_SENSIVITYMODE_NUM_SIZE)
        spo2.t_sensivity.text = sensitivityNames[value];
    else
        spo2.t_sensivity.text.clear();
}

void WaveSettingsController::isActiveCallbackSpo2(bool value)
{
    m_isActiveSpo2 = value;
}

void WaveSettingsController::setSpo2SignalValid(bool valid)
{
    m_registry.spo2().setDashed(!valid);
}

// ─── RESP ──────────────────────────────────────────────

void WaveSettingsController::sweepCallbackResp(int value)
{
    WaveChannel &resp = m_registry.resp();

    switch (value) {
    case RESP_SWEEP_3:
        resp.sweep().setSweepMM(3.125);
        resp.t_sweep.text = "3 mm/s";
        break;
    case RESP_SWEEP_6:
        resp.sweep().setSweepMM(6.25);
        resp.t_sweep.text = "6 mm/s";
        break;
    case RESP_SWEEP_12_5:
        resp.sweep().setSweepMM(12.5);
        resp.t_sweep.text = "12.5 mm/s";
        break;
    case RESP_SWEEP_25:
        resp.sweep().setSweepMM(25);
        resp.t_sweep.text = "25 mm/s";
        break;
    }

    m_registry.resetAll();
}

void WaveSettingsController::gainCallbackResp(int value)
{
    static constexpr const char *gainNames[] = {
        "X0.25", "X0.5", "X1", "X2", "X4"
    };

    WaveChannel &resp = m_registry.resp();

    if(value >= 0 && value < RESP_GAIN_NUM_SIZE)
        resp.t_gain.text = gainNames[value];
    else
        resp.t_gain.text.clear();
}

void WaveSettingsController::leadCallbackResp(int value)
{
    static constexpr const char *leadNames[] = {
        "RA-LA", "RA-LL"
    };

    WaveChannel &resp = m_registry.resp();

    if(value >= 0 && value < RESP_LEAD_NUM_SIZE)
        resp.t_lead.text = leadNames[value];
    else
        resp.t_lead.text.clear();
}

void WaveSettingsController::isActiveCallbackResp(bool value)
{
    m_isActiveResp = value;
    m_registry.resp().setVisible(value);
}

void WaveSettingsController::setRespSignalValid(bool valid)
{
    m_registry.resp().setDashed(!valid);
}

// ─── IBP1 ──────────────────────────────────────────────

void WaveSettingsController::sweepCallbackIbp(int value)
{
    WaveChannel &ibp1 = m_registry.ibp1();

    switch (value) {
    case IBP_SWEEP_3:
        ibp1.sweep().setSweepMM(3.125);
        ibp1.t_sweep.text = "3 mm/s";
        break;
    case IBP_SWEEP_6:
        ibp1.sweep().setSweepMM(6.25);
        ibp1.t_sweep.text = "6 mm/s";
        break;
    case IBP_SWEEP_12_5:
        ibp1.sweep().setSweepMM(12.5);
        ibp1.t_sweep.text = "12.5 mm/s";
        break;
    case IBP_SWEEP_25:
        ibp1.sweep().setSweepMM(25);
        ibp1.t_sweep.text = "25 mm/s";
        break;
    }

    m_registry.resetAll();
}

void WaveSettingsController::labelCallbackIbp(int value)
{
    static constexpr const char *labelNames[] = {
        "IBP", "ART", "PAP", "CVP", "LAP", "RAP", "LVP", "RVP", "ICP"
    };

    WaveChannel &ibp1 = m_registry.ibp1();

    if(value >= 0 && value < IBP_LABEL_NUM_SIZE)
        ibp1.t_title.text = labelNames[value];
    else
        ibp1.t_title.text.clear();
}

void WaveSettingsController::rengeCallbackIbp(int highScale, int lowScale)
{
    WaveChannel &ibp1 = m_registry.ibp1();

    ibp1.t_highScale.text = QString::number(highScale);
    ibp1.t_midScale.text  = QString::number((highScale + lowScale) / 2);
    ibp1.t_lowScale.text  = QString::number(lowScale);
}

void WaveSettingsController::isActiveCallbackIbp(bool value)
{
    m_isActiveIbp1 = value;
}

void WaveSettingsController::setIbp1SignalValid(bool valid)
{
    m_registry.ibp1().setDashed(!valid);
}

// ─── IBP2 ──────────────────────────────────────────────

void WaveSettingsController::sweepCallbackIbp2(int value)
{
    WaveChannel &ibp2 = m_registry.ibp2();

    switch (value) {
    case IBP_SWEEP_3:
        ibp2.sweep().setSweepMM(3.125);
        ibp2.t_sweep.text = "3 mm/s";
        break;
    case IBP_SWEEP_6:
        ibp2.sweep().setSweepMM(6.25);
        ibp2.t_sweep.text = "6 mm/s";
        break;
    case IBP_SWEEP_12_5:
        ibp2.sweep().setSweepMM(12.5);
        ibp2.t_sweep.text = "12.5 mm/s";
        break;
    case IBP_SWEEP_25:
        ibp2.sweep().setSweepMM(25);
        ibp2.t_sweep.text = "25 mm/s";
        break;
    }

    m_registry.resetAll();
}

void WaveSettingsController::labelCallbackIbp2(int value)
{
    static constexpr const char *labelNames[] = {
        "IBP", "ART", "PAP", "CVP", "LAP", "RAP", "LVP", "RVP", "ICP"
    };

    WaveChannel &ibp2 = m_registry.ibp2();

    if(value >= 0 && value < IBP_LABEL_NUM_SIZE)
        ibp2.t_title.text = labelNames[value];
    else
        ibp2.t_title.text.clear();
}

void WaveSettingsController::rengeCallbackIbp2(int highScale, int lowScale)
{
    WaveChannel &ibp2 = m_registry.ibp2();

    ibp2.t_highScale.text = QString::number(highScale);
    ibp2.t_midScale.text  = QString::number((highScale + lowScale) / 2);
    ibp2.t_lowScale.text  = QString::number(lowScale);
}

void WaveSettingsController::isActiveCallbackIbp2(bool value)
{
    m_isActiveIbp2 = value;
}

void WaveSettingsController::setIbp2SignalValid(bool valid)
{
    m_registry.ibp2().setDashed(!valid);
}

// ─── GAS ───────────────────────────────────────────────

void WaveSettingsController::sweepCallbackGas(int value)
{
    WaveChannel &gas = m_registry.gas();

    switch (value) {
    case GAS_SWEEP_3:
        gas.sweep().setSweepMM(3.125);
        gas.t_sweep.text = "3 mm/s";
        break;
    case GAS_SWEEP_6:
        gas.sweep().setSweepMM(6.25);
        gas.t_sweep.text = "6 mm/s";
        break;
    case GAS_SWEEP_12_5:
        gas.sweep().setSweepMM(12.5);
        gas.t_sweep.text = "12.5 mm/s";
        break;
    case GAS_SWEEP_25:
        gas.sweep().setSweepMM(25);
        gas.t_sweep.text = "25 mm/s";
        break;
    }

    m_registry.resetAll();
}

void WaveSettingsController::isActiveCallbackGas(bool value)
{
    m_isActiveGas = value;
    m_registry.gas().setVisible(value);
}

void WaveSettingsController::scaleCallbackIGas(int scale, int unit)
{
    WaveChannel &gas = m_registry.gas();

    // پایین سیگنال CO2 همیشه از صفر شروع می‌شه؛ بالای سیگنال همون Scale انتخابیه
    gas.t_lowScale.text = "0";

    switch (unit)
    {
    case GAS_CO2_UNIT_V:
        switch (scale)
        {
        case GAS_SCALE_V_Auto: gas.t_highScale.text = "Auto"; break;
        case GAS_SCALE_V_6:    gas.t_highScale.text = "6";    break;
        case GAS_SCALE_V_10:   gas.t_highScale.text = "10";   break;
        case GAS_SCALE_V_20:   gas.t_highScale.text = "20";   break;
        default:               gas.t_highScale.text = "";     break;
        }
        break;

    case GAS_CO2_UNIT_mmHg:
        switch (scale)
        {
        case GAS_SCALE_mmHg_Auto: gas.t_highScale.text = "Auto"; break;
        case GAS_SCALE_mmHg_50:   gas.t_highScale.text = "50";    break;
        case GAS_SCALE_mmHg_100:  gas.t_highScale.text = "100";   break;
        case GAS_SCALE_mmHg_200:  gas.t_highScale.text = "200";   break;
        default:                  gas.t_highScale.text = "";      break;
        }
        break;

    case GAS_CO2_UNIT_KPa:
        switch (scale)
        {
        case GAS_SCALE_KPa_Auto: gas.t_highScale.text = "Auto"; break;
        case GAS_SCALE_KPa_6:    gas.t_highScale.text = "6";    break;
        case GAS_SCALE_KPa_10:   gas.t_highScale.text = "10";   break;
        case GAS_SCALE_KPa_20:   gas.t_highScale.text = "20";   break;
        default:                 gas.t_highScale.text = "";     break;
        }
        break;

    default:
        gas.t_highScale.text = "";
        break;
    }
}

void WaveSettingsController::fillCallbackGas(bool value)
{
    m_registry.gas().setFillEnabled(value);
}

void WaveSettingsController::sidestreamCallbackGas(bool value)
{
    m_registry.gas().t_gain.text = value ? "SideStream" : "MainStream";
}

void WaveSettingsController::autoScaleCallbackGas(int value)
{
    m_registry.gas().t_highScale.text = QString::number(value);
}

void WaveSettingsController::setGasSignalValid(bool valid)
{
    m_registry.gas().setDashed(!valid);
}
