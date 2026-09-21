#include "ecg.h"

Ecg::Ecg(QObject *parent)
{

    _ECG.Signal.resize (12);

}

void Ecg::getEcgResult(RepEcgResult value)
{
    // qDebug() <<"RepEcgResult";
    if(!value.ecgSignal ().isEmpty ()){
        if(!value.ecgSignal().at(ECG_LEAD_I).isEmpty() ){
            _ECG.Signal[ECG_LEAD_I]  .append(value.ecgSignal().at(ECG_LEAD_I));
            _ECG.Signal[ECG_LEAD_II] .append(value.ecgSignal().at(ECG_LEAD_II));
            _ECG.Signal[ECG_LEAD_V1] .append(value.ecgSignal().at(ECG_LEAD_V1));

            _ECG.Signal[ECG_LEAD_III].append(value.ecgSignal().at(ECG_LEAD_III));
            _ECG.Signal[ECG_LEAD_aVR].append(value.ecgSignal().at(ECG_LEAD_aVR));
            _ECG.Signal[ECG_LEAD_aVL].append(value.ecgSignal().at(ECG_LEAD_aVL));
            _ECG.Signal[ECG_LEAD_aVF].append(value.ecgSignal().at(ECG_LEAD_aVF));
        }
        if(!value.ecgSignal().at(ECG_LEAD_V2).isEmpty ()){

            _ECG.Signal[ECG_LEAD_V2] .append(value.ecgSignal().at(ECG_LEAD_V2));
            _ECG.Signal[ECG_LEAD_V3] .append(value.ecgSignal().at(ECG_LEAD_V3));
            _ECG.Signal[ECG_LEAD_V4] .append(value.ecgSignal().at(ECG_LEAD_V4));
            _ECG.Signal[ECG_LEAD_V5] .append(value.ecgSignal().at(ECG_LEAD_V5));
            _ECG.Signal[ECG_LEAD_V6] .append(value.ecgSignal().at(ECG_LEAD_V6));
        }

        getSMN_ECG(_ECG);

        for (qint16 i=0;i<ECG_LEAD_NUM_SIZE ;i++) {
            _ECG.Signal[i].clear();

        }
        _ECG.stValue.clear ();

    }
}
void Ecg::getEcgResultParam(RepEcgParamResult value)
{
    // qDebug() <<"RepEcgParamResult"<<thread()->currentThreadId();
    value.heartRate()>0?_ECG.heartRate = value.heartRate():_ECG.heartRate=0;
    _ECG.pvc = 0;//value.pvc();
   // _ECG.stValue.append(value.stValue());

}

void Ecg::getECGSettingData(RepEcgSetting value)
{
    // qDebug() <<"RepEcgSetting";

    _ECG.gain = value.gain ();
    switch (value.lead ()) {
    case ECG_LEAD_I:
        _ECG.lead = SMN_ECGLEAD_I;
        break;
    case ECG_LEAD_II:
        _ECG.lead = SMN_ECGLEAD_II;
        break;
    case ECG_LEAD_III:
        _ECG.lead = SMN_ECGLEAD_III;
        break;
    case ECG_LEAD_aVR:
        _ECG.lead = SMN_ECGLEAD_AVR;
        break;
    case ECG_LEAD_aVL:
        _ECG.lead = SMN_ECGLEAD_AVL;
        break;
    case ECG_LEAD_aVF:
        _ECG.lead = SMN_ECGLEAD_AVF;
        break;
    case ECG_LEAD_V1:
        _ECG.lead = SMN_ECGLEAD_V1;
        break;
    case ECG_LEAD_V2:
        _ECG.lead = SMN_ECGLEAD_V2;
        break;
    case ECG_LEAD_V3:
        _ECG.lead = SMN_ECGLEAD_V3;
        break;
    case ECG_LEAD_V4:
        _ECG.lead = SMN_ECGLEAD_V4;
        break;
    case ECG_LEAD_V5:
        _ECG.lead = SMN_ECGLEAD_V5;
        break;
    case ECG_LEAD_V6:
        _ECG.lead = SMN_ECGLEAD_V6;
        break;
    }
    _ECG.filter = value.filter ();
    _ECG.wire = value.wire ();

}

