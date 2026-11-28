#include "ecg.h"

Ecg::Ecg(QObject *parent) : QObject(parent)
{
    ecgInitWriteToFile();
    stBeatTemplate.resize (12);

    ECG.EcgAlgInit(&EcgAlgIn, &EcgAlgOut);
}

void Ecg::getRawEcgData(RepEcgRaw value)
{
    EcgRaw = value ;
    if (ECGSetting.wire ()!=ECG_WIRE_3)         //TODO Remove this rule when Raw-III lead will be OK
    {
        Q_EMIT sendOutEcgParamData(mainECG());

        // emit Replica only when we have change
        /*
        RepEcgParamResult temp = mainECG();

        if(temp!=previous_EcgParamResult)
        {
            previous_EcgParamResult = temp;
            Q_EMIT sendOutEcgParamData(temp);
        }
        */
    }
}

void Ecg::getRawEcgChosenData(RepEcgRawChosen value)
{
   EcgRawChosen = value ;
   if (ECGSetting.wire ()==ECG_WIRE_3)          //TODO Remove this rule when Raw-III lead will be OK
   {
       Q_EMIT sendOutEcgParamData(mainECG());   //TODO All of analysis should be in getRawEcgData(), NOT here

       /*
       RepEcgParamResult temp = mainECG();

       if(temp!=previous_EcgParamResult)
       {
           previous_EcgParamResult = temp;
           Q_EMIT sendOutEcgParamData(temp);   //TODO All of analysis should be in getRawEcgData(), NOT here
       }
       */
   }
}

void Ecg::getECGSettingData(RepEcgSetting value)
{
    ECGSetting = value ;

    qDebug()<<"\n\n"<<QDateTime::currentDateTime ().time ().toString ()<<"\n------------------";

    qDebug()<<"timestamp:"<<ECGSetting.timestamp ();
    qDebug()<<ECG_WIRE_TYPE(ECGSetting.wire ());
    qDebug()<<ECG_LEAD_TYPE(ECGSetting.lead ());
    qDebug()<<ECG_GAIN_TYPE(ECGSetting.gain ());
    qDebug()<<ECG_SWEEP_TYPE(ECGSetting.sweep ());
    qDebug()<<ECG_FILTER_TYPE(ECGSetting.filter ());
    qDebug()<<ECG_PACE_TYPE(ECGSetting.paceDetect ());
    qDebug()<<ECG_RELEARN(ECGSetting.relearn ());
    qDebug()<<ECG_ANALYSIS_MDOE(ECGSetting.analysisMode ());
    qDebug()<<"calib:\t\t"<<ECGSetting.calib ();
    qDebug()<<"smartLead:\t"<<ECGSetting.smartLead ();
    qDebug()<<"stAnalyze:\t"<<ECGSetting.stAnalyze ();
    qDebug()<<"jShift:  \t"<<ECGSetting.jShift ();
    qDebug()<<"isoShift:\t"<<ECGSetting.isoShift ();
    qDebug()<<"stOffset:\t"<<ECGSetting.stOffset ();
    qDebug()<<"stAdjust:\t"<<ECGSetting.stAdjust ();
}

void Ecg::getECGFlagData(RepEcgFlag value)
{
    EcgFlag = value ;
}

void Ecg::getPatientSettingData(RepPatientSetting value)
{
    PatientSetting = value ;
}

void Ecg::getIDeviceSettingData(RepDeviceSetting value)
{
    DeviceSetting = value;
}

void Ecg::getAlarmEcgSettingData(RepAlarmEcgSetting value)
{
    AlarmECGSetting = value;

    AlarmECGSetting.setAsystoleDelay   (_qConst.ASYSTOLE_DELAY[AlarmECGSetting.asystoleDelay ()].toInt ());
    AlarmECGSetting.setMultiformWindow (_qConst.MULTI_PVCS[AlarmECGSetting.multiformWindow ()].toInt ());
    AlarmECGSetting.setPvcPerMinCount  (_qConst.PVCS_MIN[AlarmECGSetting.pvcPerMinCount ()].toInt ());
    AlarmECGSetting.setPausePerMinCount(_qConst.PAUSE[AlarmECGSetting.pausePerMinCount ()].toInt ());
    AlarmECGSetting.setPauseThreshold  (_qConst.PAUSE_THRESHOLD[AlarmECGSetting.pauseThreshold ()].toFloat ());
    AlarmECGSetting.setAFibIrrEndTime  (_qConst.AF_IRR[AlarmECGSetting.aFibIrrEndTime ()].toInt ());



    qDebug()<<"\n\n"<<QDateTime::currentDateTime ().time ().toString ()<<"\n------------------";

    qDebug()<<"timestamp:\t\t\t"<<AlarmECGSetting.timestamp ();
    qDebug()<<"asystoleDelay:\t\t\t"<<AlarmECGSetting.asystoleDelay ();
    qDebug()<<"vTachPvcs:\t\t\t"<<AlarmECGSetting.vTachPvcs ();
    qDebug()<<"vTachRate:\t\t\t"<<AlarmECGSetting.vTachRate ();
    qDebug()<<"vBradyPvcs:\t\t\t"<<AlarmECGSetting.vBradyPvcs ();
    qDebug()<<"vBradyRate:\t\t\t"<<AlarmECGSetting.vBradyRate ();
    qDebug()<<"multiformWindow:\t\t\t"<<AlarmECGSetting.multiformWindow ();
    qDebug()<<"pvcPerMinCount:\t\t\t"<<AlarmECGSetting.pvcPerMinCount ();
    qDebug()<<"extremeTachyRate:\t\t"<<AlarmECGSetting.extremeTachyRate ();
    qDebug()<<"extremeBradyRate:\t\t"<<AlarmECGSetting.extremeBradyRate ();
    qDebug()<<"tachyRate:\t\t\t"<<AlarmECGSetting.tachyRate ();
    qDebug()<<"bradyRate:\t\t\t"<<AlarmECGSetting.bradyRate ();
    qDebug()<<"pausePerMinCount:\t\t"<<AlarmECGSetting.pausePerMinCount ();
    qDebug()<<"pauseThreshold:\t\t\t"<<AlarmECGSetting.pauseThreshold ();
    qDebug()<<"aFibIrrEndTime:\t\t\t"<<AlarmECGSetting.aFibIrrEndTime ();

}

void Ecg::ecgExtractSignal(void)
{
    for (quint16 i=ECG_LEAD_I;i<ECG_LEAD_NUM_SIZE;i++)
    {
        ecgProcessingSignal[i].clear();
    }

    switch(ECGSetting.wire ())
    {
    case ECG_WIRE_3:
        for(int sampleCount=0;sampleCount<EcgRawChosen.ecgRawSignal().size();sampleCount++)
        {
            if(ECGSetting.lead ()==ECG_LEAD_I)
            {
                ecgProcessingSignal[ECG_LEAD_I ].append  (ecgPaceOffsetRemove(EcgRawChosen.ecgRawSignal().at(sampleCount),ECG_LEAD_I));
                ecgProcessingSignal[ECG_LEAD_II].append  (0);
                ecgProcessingSignal[ECG_LEAD_III].append (0);
            }
            else if(ECGSetting.lead ()==ECG_LEAD_II)
            {
                ecgProcessingSignal[ECG_LEAD_I ].append  (0);
                ecgProcessingSignal[ECG_LEAD_II].append  (ecgPaceOffsetRemove(EcgRawChosen.ecgRawSignal().at(sampleCount),ECG_LEAD_II));
                ecgProcessingSignal[ECG_LEAD_III].append (0);
            }
            else if(ECGSetting.lead ()==ECG_LEAD_III)
            {
                ecgProcessingSignal[ECG_LEAD_I ].append  (0);
                ecgProcessingSignal[ECG_LEAD_II].append  (0);
                ecgProcessingSignal[ECG_LEAD_III].append (ecgPaceOffsetRemove(EcgRawChosen.ecgRawSignal().at(sampleCount),ECG_LEAD_III));
            }


            ecgProcessingSignal[ECG_LEAD_aVR].append(0);
            ecgProcessingSignal[ECG_LEAD_aVL].append(0);
            ecgProcessingSignal[ECG_LEAD_aVF].append(0);

            ecgProcessingSignal[ECG_LEAD_V1].append (0);
            ecgProcessingSignal[ECG_LEAD_V2].append (0);
            ecgProcessingSignal[ECG_LEAD_V3].append (0);
            ecgProcessingSignal[ECG_LEAD_V4].append (0);
            ecgProcessingSignal[ECG_LEAD_V5].append (0);
            ecgProcessingSignal[ECG_LEAD_V6].append (0);
        }

        break;
    case ECG_WIRE_5:
        for(int sampleCount=0;sampleCount<EcgRaw.ecgRawSignal().at(0).size ();sampleCount++)
        {
            ecgProcessingSignal[ECG_LEAD_I ].append (ecgPaceOffsetRemove(EcgRaw.ecgRawSignal().at(ECG_RAW_LEAD_I ).at(sampleCount),ECG_LEAD_I ));
            ecgProcessingSignal[ECG_LEAD_II].append (ecgPaceOffsetRemove(EcgRaw.ecgRawSignal().at(ECG_RAW_LEAD_II).at(sampleCount),ECG_LEAD_II));
            ecgProcessingSignal[ECG_LEAD_V1].append (ecgPaceOffsetRemove(EcgRaw.ecgRawSignal().at(ECG_RAW_LEAD_V1).at(sampleCount),ECG_LEAD_V1));
            ecgProcessingSignal[ECG_LEAD_V2].append (0);
            ecgProcessingSignal[ECG_LEAD_V3].append (0);
            ecgProcessingSignal[ECG_LEAD_V4].append (0);
            ecgProcessingSignal[ECG_LEAD_V5].append (0);
            ecgProcessingSignal[ECG_LEAD_V6].append (0);

            ecgProcessingSignal[ECG_LEAD_III].append(ecgProcessingSignal[ECG_LEAD_II].last () - ecgProcessingSignal[ECG_LEAD_I].last () );
            ecgProcessingSignal[ECG_LEAD_aVR].append(-(ecgProcessingSignal[ECG_LEAD_II].last () + ecgProcessingSignal[ECG_LEAD_I].last ())/2 );
            ecgProcessingSignal[ECG_LEAD_aVL].append(ecgProcessingSignal[ECG_LEAD_I].last () - ecgProcessingSignal[ECG_LEAD_II].last ()/2 );
            ecgProcessingSignal[ECG_LEAD_aVF].append(ecgProcessingSignal[ECG_LEAD_II].last () - ecgProcessingSignal[ECG_LEAD_I].last ()/2 );
        }
        break;
    case ECG_WIRE_10:
        for(int sampleCount=0;sampleCount<EcgRaw.ecgRawSignal().at(0).size ();sampleCount++)
        {
            ecgProcessingSignal[ECG_LEAD_I ].append (ecgPaceOffsetRemove(EcgRaw.ecgRawSignal().at(ECG_RAW_LEAD_I ).at(sampleCount),ECG_LEAD_I ));
            ecgProcessingSignal[ECG_LEAD_II].append (ecgPaceOffsetRemove(EcgRaw.ecgRawSignal().at(ECG_RAW_LEAD_II).at(sampleCount),ECG_LEAD_II));
            ecgProcessingSignal[ECG_LEAD_V1].append (ecgPaceOffsetRemove(EcgRaw.ecgRawSignal().at(ECG_RAW_LEAD_V1).at(sampleCount),ECG_LEAD_V1));
            ecgProcessingSignal[ECG_LEAD_V2].append (ecgPaceOffsetRemove(EcgRaw.ecgRawSignal().at(ECG_RAW_LEAD_V2).at(sampleCount),ECG_LEAD_V2));
            ecgProcessingSignal[ECG_LEAD_V3].append (ecgPaceOffsetRemove(EcgRaw.ecgRawSignal().at(ECG_RAW_LEAD_V3).at(sampleCount),ECG_LEAD_V3));
            ecgProcessingSignal[ECG_LEAD_V4].append (ecgPaceOffsetRemove(EcgRaw.ecgRawSignal().at(ECG_RAW_LEAD_V4).at(sampleCount),ECG_LEAD_V4));
            ecgProcessingSignal[ECG_LEAD_V5].append (ecgPaceOffsetRemove(EcgRaw.ecgRawSignal().at(ECG_RAW_LEAD_V5).at(sampleCount),ECG_LEAD_V5));
            ecgProcessingSignal[ECG_LEAD_V6].append (ecgPaceOffsetRemove(EcgRaw.ecgRawSignal().at(ECG_RAW_LEAD_V6).at(sampleCount),ECG_LEAD_V6));

            ecgProcessingSignal[ECG_LEAD_III].append(ecgProcessingSignal[ECG_LEAD_II].last () - ecgProcessingSignal[ECG_LEAD_I].last () );
            ecgProcessingSignal[ECG_LEAD_aVR].append(-(ecgProcessingSignal[ECG_LEAD_II].last () + ecgProcessingSignal[ECG_LEAD_I].last ())/2 );
            ecgProcessingSignal[ECG_LEAD_aVL].append(ecgProcessingSignal[ECG_LEAD_I].last () - ecgProcessingSignal[ECG_LEAD_II].last ()/2 );
            ecgProcessingSignal[ECG_LEAD_aVF].append(ecgProcessingSignal[ECG_LEAD_II].last () - ecgProcessingSignal[ECG_LEAD_I].last ()/2 );
        }
        break;
    }




}

int Ecg::ecgPaceOffsetRemove(quint16 sample,int lead)
{
    if(sample!=PACE_CODE)
    {
        lastValidData[lead] = sample - 32768 ;
    }
    return lastValidData[lead] ;
}


void Ecg::ecgExtractSetting(void)
{
    switch(PatientSetting.category())
    {
    case PATIENT_MODE_NEONATE:
    case PATIENT_MODE_PEDIATRIC:
        EcgAlgIn.patientType = 0 ;
        break ;
    case PATIENT_MODE_ADULT:
        EcgAlgIn.patientType = 1 ;
        break ;
    default:
        EcgAlgIn.patientType = 1 ;
        break ;
    }

    switch(ECGSetting.paceDetect())
    {
    case ECG_PACE_OFF:
        EcgAlgIn.paceDetectSetting  = false;
        break ;
    case ECG_PACE_ON:
        EcgAlgIn.paceDetectSetting  = true;
        break ;
    default:
        EcgAlgIn.paceDetectSetting  = false;
        break ;
    }

    // TODO fix confliction of two enum in eecg.h and ealarm.h
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_ASYSTOLE				] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_ASYSTOLE);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_VFIB					] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VFIB_VTACH);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_VTACH                  ] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VTACH);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_VENT_BRADY             ] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VENT_BRADY);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_NON_SUS_VTACH          ] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_NonsusVtach);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_VENT_RHYTHM			] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_VentRhythm);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_RUN_PVCS				] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Run_PVCs);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_RONT					] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_RonT);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_COUPLET				] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Couplet);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_MULTIFORM_PVC          ] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Multiform_PVC);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_BIGEMINY				] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Bigeminy);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_TRIGEMINY              ] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Trigeminy);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_PVC					] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVC);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_PVC_PER_MINUTE         ] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PVCsPerMin);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_PAUSE                  ] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pause);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_MISSED_BEAT			] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Missed_Beat);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_PAUSE_PER_MINUTE		] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_PausesPerMin);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_IRREGULAR              ] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_IrrRhythm);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_AFIB					] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_AFib);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_IRREGULAR_END          ] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_IrrRhythm);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_AFIB_END				] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_AFib);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_EXTREME_TACHY          ] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_TACHY);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_EXTREME_BRADY          ] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_EXTREME_BRADY);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_TACHY                  ] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Tachy);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_BRADY                  ] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Brady);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_PACER_NOT_CAPTURE      ] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Capture);
    EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_PACER_NOT_PACING		] = AlarmECGSetting.enable().value (EnumALARM::ALARM_ECG_ITEM_SETTING_ARRHYTHMIA_Pacer_Not_Pacing);


    EcgAlgIn.asystoleDelay          = AlarmECGSetting.asystoleDelay();
    EcgAlgIn.vTachPvcs              = AlarmECGSetting.vTachPvcs();
    EcgAlgIn.vTachRate              = AlarmECGSetting.vTachRate();
    EcgAlgIn.vBradyPvcs             = AlarmECGSetting.vBradyPvcs();
    EcgAlgIn.vBradyRate             = AlarmECGSetting.vBradyRate();
    EcgAlgIn.multiformWindow        = AlarmECGSetting.multiformWindow();
    EcgAlgIn.pvcPerMinCount         = AlarmECGSetting.pvcPerMinCount();
    EcgAlgIn.extremeTachyRate       = AlarmECGSetting.extremeTachyRate();
    EcgAlgIn.extremeBradyRate       = AlarmECGSetting.extremeBradyRate();
    EcgAlgIn.tachyRate              = AlarmECGSetting.tachyRate();
    EcgAlgIn.bradyRate              = AlarmECGSetting.bradyRate();
    EcgAlgIn.pausePerMinCount       = AlarmECGSetting.pausePerMinCount();
    EcgAlgIn.pauseThreshold         = AlarmECGSetting.pauseThreshold();
    EcgAlgIn.aFibIrrEndTime         = AlarmECGSetting.aFibIrrEndTime();

    EcgAlgIn.stAutoAdjust           = ECGSetting.stAdjust ();
    EcgAlgIn.stOffset               = ECGSetting.stOffset ();           // EnumECG::ECG_ST_POINT index == ECG_ST_OFFSET index
    EcgAlgIn.jShift                 = ECGSetting.jShift ();
    EcgAlgIn.isoShift               = ECGSetting.isoShift () * (-1);    //Negative value in UI based on Mindray
    EcgAlgIn.stAnalyze              = ECGSetting.stAnalyze ();

    EcgAlgIn.noiseDetect            = ECGSetting.noiseDetect();

    for (int i = ECG_LEAD_I; i <= ECG_LEAD_V6; i++)
    {
        EcgAlgIn.ecgLeadOff[i] = ecgLeadOff[i]; //TODO ensure check every time
    }
}

void Ecg::ecgCheckLeads(void)
{
    if(EcgFlag.noCable ())
    {
        for(quint8 i =ECG_LEAD_I;i<=ECG_LEAD_V6;i++)
        {
            ecgLeadOff[i] = true;
        }
    }
    else
    {
        switch(ECGSetting.wire ())
        {
        case ECG_WIRE_3:
            for(quint8 i =ECG_LEAD_aVR;i<=ECG_LEAD_V6;i++)
            {
                ecgLeadOff[i] = true;
            }

            if(EcgFlag.check_LL () || EcgFlag.check_LA () ||EcgFlag.check_RA ())
            {
                ecgLeadOff[ECG_LEAD_I  ] = true;
                ecgLeadOff[ECG_LEAD_II ] = true;
                ecgLeadOff[ECG_LEAD_III] = true;
            }
            else
            {
                if(ECGSetting.lead ()==ECG_LEAD_I)
                {
                    if(!EcgFlag.check_RA () && !EcgFlag.check_LA ())
                    {
                       ecgLeadOff[ECG_LEAD_I] = false;
                    }
                    else
                    {
                        ecgLeadOff[ECG_LEAD_I] = true;
                    }
                    ecgLeadOff[ECG_LEAD_II] = true;
                    ecgLeadOff[ECG_LEAD_III] = true;
                }
                else if(ECGSetting.lead ()==ECG_LEAD_II)
                {
                    if(!EcgFlag.check_RA () && !EcgFlag.check_LL ())
                    {
                       ecgLeadOff[ECG_LEAD_II] = false;
                    }
                    else
                    {
                        ecgLeadOff[ECG_LEAD_II] = true;
                    }
                    ecgLeadOff[ECG_LEAD_I] = true;
                    ecgLeadOff[ECG_LEAD_III] = true;
                }
                else if(ECGSetting.lead ()==ECG_LEAD_III)
                {
                    if(!EcgFlag.check_LA () && !EcgFlag.check_LL ())
                    {
                       ecgLeadOff[ECG_LEAD_III] = false;
                    }
                    else
                    {
                        ecgLeadOff[ECG_LEAD_III] = true;
                    }
                    ecgLeadOff[ECG_LEAD_I] = true;
                    ecgLeadOff[ECG_LEAD_II] = true;
                }
                else
                {
                    ecgLeadOff[ECG_LEAD_I  ] = true;
                    ecgLeadOff[ECG_LEAD_II ] = true;
                    ecgLeadOff[ECG_LEAD_III] = true;
                }
            }
            break;
        case ECG_WIRE_5:
            for(quint8 i =ECG_LEAD_V2;i<=ECG_LEAD_V6;i++)
            {
                ecgLeadOff[i] = true;
            }

            if(EcgFlag.check_RA ())
            {
                ecgLeadOff[ECG_LEAD_I] = true;
                ecgLeadOff[ECG_LEAD_II] = true;
            }
            else
            {
                if(EcgFlag.check_LA ())
                {
                    ecgLeadOff[ECG_LEAD_I] = true;
                }
                else
                {
                    ecgLeadOff[ECG_LEAD_I] = false;
                }

                if(EcgFlag.check_LL ())
                {
                    ecgLeadOff[ECG_LEAD_II] = true;
                }
                else
                {
                    ecgLeadOff[ECG_LEAD_II] = false;
                }
            }

            ecgLeadOff[ECG_LEAD_V1] = EcgFlag.check_C1 ();

            if(EcgFlag.check_RA () || EcgFlag.check_LA () || EcgFlag.check_LL ())
            {
                for(quint8 i =ECG_LEAD_III;i<=ECG_LEAD_V1;i++)
                {
                    ecgLeadOff[i] = true;
                }
            }
            else
            {
                for(quint8 i =ECG_LEAD_III;i<=ECG_LEAD_aVF;i++)
                {
                    ecgLeadOff[i] = false;
                }
            }


            break;
        case ECG_WIRE_10:
            if(EcgFlag.check_RA ())
            {
                ecgLeadOff[ECG_LEAD_I] = true;
                ecgLeadOff[ECG_LEAD_II] = true;
            }
            else
            {
                if(EcgFlag.check_LA ())
                {
                    ecgLeadOff[ECG_LEAD_I] = true;
                }
                else
                {
                    ecgLeadOff[ECG_LEAD_I] = false;
                }

                if(EcgFlag.check_LL ())
                {
                    ecgLeadOff[ECG_LEAD_II] = true;
                }
                else
                {
                    ecgLeadOff[ECG_LEAD_II] = false;
                }
            }

            ecgLeadOff[ECG_LEAD_V1] = EcgFlag.check_C1 ();
            ecgLeadOff[ECG_LEAD_V2] = EcgFlag.check_C2 ();
            ecgLeadOff[ECG_LEAD_V3] = EcgFlag.check_C3 ();
            ecgLeadOff[ECG_LEAD_V4] = EcgFlag.check_C4 ();
            ecgLeadOff[ECG_LEAD_V5] = EcgFlag.check_C5 ();
            ecgLeadOff[ECG_LEAD_V6] = EcgFlag.check_C6 ();

            if(EcgFlag.check_RA () || EcgFlag.check_LA () || EcgFlag.check_LL ())
            {
                for(quint8 i =ECG_LEAD_III;i<=ECG_LEAD_V6;i++)
                {
                    ecgLeadOff[i] = true;
                }
            }
            else
            {
                for(quint8 i =ECG_LEAD_III;i<=ECG_LEAD_aVF;i++)
                {
                    ecgLeadOff[i] = false;
                }
            }

            break;
        default:
            for(quint8 i =ECG_LEAD_I;i<=ECG_LEAD_V6;i++)
            {
                ecgLeadOff[i] = true;
            }

            break;
        }
    }


    // zero ecgProcessingSignal when corresponding lead is off
    for(quint8 i =ECG_LEAD_I;i<=ECG_LEAD_V6;i++)
    {
        if(ecgLeadOff[i])
        {
            for(int j =0;j<ecgProcessingSignal[i].size ();j++)
            {
                ecgProcessingSignal[i][j]=0;
            }
        }
    }



    //for test
    //qDebug()<<ECG_WIRE_TYPE(ECGSetting.wire ())<<ECG_LEAD_TYPE(ECGSetting.lead ());
    //qDebug()<<"RF:"<<EcgFlag.check_RF ();
    //qDebug()<<"LL:"<<EcgFlag.check_LL ();
    //qDebug()<<"RA:"<<EcgFlag.check_RA ();
    //qDebug()<<"LA:"<<EcgFlag.check_LA ();
    //qDebug()<<"C1:"<<EcgFlag.check_C1 ();
    //qDebug()<<"C2:"<<EcgFlag.check_C2 ();
    //qDebug()<<"C3:"<<EcgFlag.check_C3 ();
    //qDebug()<<"C4:"<<EcgFlag.check_C4 ();
    //qDebug()<<"C5:"<<EcgFlag.check_C5 ();
    //qDebug()<<"C6:"<<EcgFlag.check_C6 ();

    //qDebug()<<"  I:"<<QString::number(ecgLeadOff[ECG_LEAD_I])<<" II:"<<QString::number(ecgLeadOff[ECG_LEAD_II])<<"III:"<<QString::number(ecgLeadOff[ECG_LEAD_III]);
    //qDebug()<<"aVR:"<<QString::number(ecgLeadOff[ECG_LEAD_AVR])<<"aVL:"<<QString::number(ecgLeadOff[ECG_LEAD_AVL])<<"aVF:"<<QString::number(ecgLeadOff[ECG_LEAD_AVF]);
    //qDebug()<<" V1:"<<QString::number(ecgLeadOff[ECG_LEAD_V1])<<" V2:"<<QString::number(ecgLeadOff[ECG_LEAD_V2])<<" V3:"<<QString::number(ecgLeadOff[ECG_LEAD_V3]);
    //qDebug()<<" V4:"<<QString::number(ecgLeadOff[ECG_LEAD_V4])<<" V5:"<<QString::number(ecgLeadOff[ECG_LEAD_V5])<<" V6:"<<QString::number(ecgLeadOff[ECG_LEAD_V6]);
    //qDebug()<<"------------------------------------"<<Qt::endl;
}

void Ecg::ecgExecuteAlg()
{
    ecgHeartBeat = false ;

    if(algResetFlag==ECG_RESET_FLAG_NONE)
    {
        for(int i=0;i<ecgProcessingSignal[analysisLead].size ();i+=2) //400->200 sample //TODO make sure size is always even, if size is odd data will be lost and algorithm is not match with signal
        {
            if(ecgPaceLocation.at(i) || ecgPaceLocation.at(i+1))  //TODO i+1 be in range
            {
                EcgAlgIn.paceLabel = true;
            }
            else
            {
                EcgAlgIn.paceLabel = false;
            }

            EcgAlgIn.ecgSample=(Int)(ecgProcessingSignal[analysisLead].at(i) *0.049);  // 1mV===4096 -> 1mV === 200 (5uV/LSB)

            for (int j = ECG_LEAD_I; j <= ECG_LEAD_V6; j++)
            {
                EcgAlgIn.ecgSample12Lead[j] = (Int)(ecgProcessingSignal[j].at(i)*0.049);  // 1mV===4096 -> 1mV === 200 (5uV/LSB)
            }

            ECG.EcgAlgMain(&EcgAlgIn, &EcgAlgOut);

            if(EcgAlgOut.heartBeat)
            {
                ecgHeartBeat = true ;
            }
        }
    }
    else
    {
        ECG.EcgAlgInit(&EcgAlgIn, &EcgAlgOut);

        for (quint16 i=ECG_RAW_LEAD_I;i<ECG_RAW_LEAD_NUM_SIZE;i++)
        {
            lastValidData[i] = 0 ;
        }

        if(algResetFlag==ECG_RESET_FLAG_RELEARN)
        {
            EcgAlgOut.ecgLearning = true;
        }

        algResetFlag = ECG_RESET_FLAG_NONE;     //Important --- don't remove
    }

    /*
    static int uu = 0 ;
    uu += ecgProcessingSignal[analysisLead].size ();

    if(uu>=400)
    {
        uu = 0 ;

        qDebug()<<"\n\n"<<QDateTime::currentDateTime ().time ().toString ()<<"\n------------------";

        qDebug()<<"ECG_ARRHYTHMIA_ASYSTOLE				\t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_ASYSTOLE				];
        qDebug()<<"ECG_ARRHYTHMIA_VFIB					\t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_VFIB					];
        qDebug()<<"ECG_ARRHYTHMIA_VTACH                 \t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_VTACH                  ];
        qDebug()<<"ECG_ARRHYTHMIA_VENT_BRADY			\t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_VENT_BRADY             ];
        qDebug()<<"ECG_ARRHYTHMIA_NON_SUS_VTACH         \t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_NON_SUS_VTACH          ];
        qDebug()<<"ECG_ARRHYTHMIA_VENT_RHYTHM			\t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_VENT_RHYTHM			];
        qDebug()<<"ECG_ARRHYTHMIA_RUN_PVCS				\t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_RUN_PVCS				];
        qDebug()<<"ECG_ARRHYTHMIA_RONT					\t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_RONT					];
        qDebug()<<"ECG_ARRHYTHMIA_COUPLET				\t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_COUPLET				];
        qDebug()<<"ECG_ARRHYTHMIA_MULTIFORM_PVC         \t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_MULTIFORM_PVC          ];
        qDebug()<<"ECG_ARRHYTHMIA_BIGEMINY				\t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_BIGEMINY				];
        qDebug()<<"ECG_ARRHYTHMIA_TRIGEMINY             \t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_TRIGEMINY              ];
        qDebug()<<"ECG_ARRHYTHMIA_PVC					\t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_PVC					];
        qDebug()<<"ECG_ARRHYTHMIA_PVC_PER_MINUTE		\t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_PVC_PER_MINUTE         ];
        qDebug()<<"ECG_ARRHYTHMIA_PAUSE                 \t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_PAUSE                  ];
        qDebug()<<"ECG_ARRHYTHMIA_MISSED_BEAT			\t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_MISSED_BEAT			];
        qDebug()<<"ECG_ARRHYTHMIA_PAUSE_PER_MINUTE		\t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_PAUSE_PER_MINUTE		];
        qDebug()<<"ECG_ARRHYTHMIA_IRREGULAR             \t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_IRREGULAR              ];
        qDebug()<<"ECG_ARRHYTHMIA_AFIB					\t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_AFIB					];
        qDebug()<<"ECG_ARRHYTHMIA_IRREGULAR_END         \t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_IRREGULAR_END          ];
        qDebug()<<"ECG_ARRHYTHMIA_AFIB_END				\t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_AFIB_END				];
        qDebug()<<"ECG_ARRHYTHMIA_EXTREME_TACHY         \t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_EXTREME_TACHY          ];
        qDebug()<<"ECG_ARRHYTHMIA_EXTREME_BRADY         \t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_EXTREME_BRADY          ];
        qDebug()<<"ECG_ARRHYTHMIA_TACHY                 \t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_TACHY                  ];
        qDebug()<<"ECG_ARRHYTHMIA_BRADY                 \t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_BRADY                  ];
        qDebug()<<"ECG_ARRHYTHMIA_PACER_NOT_CAPTURE     \t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_PACER_NOT_CAPTURE      ];
        qDebug()<<"ECG_ARRHYTHMIA_PACER_NOT_PACING		\t:"<<EcgAlgIn.arrhythmiaOnOff[EnumECG::ECG_ARRHYTHMIA_PACER_NOT_PACING		];
    }
    */
}

void Ecg::ecgCollectResult()
{

    ECGParamResult.setHeartRate (EcgAlgOut.hrValue);//qDebug()<<"hrValue: "<<EcgAlgOut.hrValue;
    ECGParamResult.setBeatSet (ecgHeartBeat);
    ECGParamResult.setLearningEcg(EcgAlgOut.ecgLearning);
    ECGParamResult.setCanNotAnalyzeECG(EcgAlgOut.noisyFlag[0]);
    ECGParamResult.setAnalysisLead (analysisLead);

    /*
    static bool temp_noisyFlag = false;

    if(temp_noisyFlag != EcgAlgOut.noisyFlag[1])
    {
        temp_noisyFlag = EcgAlgOut.noisyFlag;
        qDebug()<<QDateTime::currentDateTime ().time ().toString ()<<" \tnoisyFlag: "<<EcgAlgOut.noisyFlag[1];
    }

    qDebug()<<"noisyFlag: "<<EcgAlgOut.noisyFlag[1];
    qDebug()<<"lowFreqNoise: "<<EcgAlgOut.lowFreqNoise[1];
    qDebug()<<"mismatchBlockValue: "<<EcgAlgOut.mismatchBlockValue[1];
    qDebug()<<"\n\n";
    */


    QMap<int,bool> tempLeadOff;
    for (int i = ECG_LEAD_I; i <= ECG_LEAD_V6; i++)
    {
        tempLeadOff.insert(i,ecgLeadOff[i]);
    }
    ECGParamResult.setLeadOff(tempLeadOff);

    //Fill Arrhythmia flags into QMap
    QMap<int,bool> tempArrhythmia;
    for(int i = 0;i<EnumECG::ECG_ARRHYTHMIA_SIZE;i++)
    {
        tempArrhythmia.insert(i,EcgAlgOut.arrhythmiaList[i]);   //TODO use arrhythmiaListSorted + BedAlarm modify
    }
    ECGParamResult.setArrhythmia(tempArrhythmia);

    QMap<int,int> tempArrPerMinValue;
    for(int i = 0;i<EnumECG::ECG_ARR_PER_MIN_VALUE_SIZE;i++)
    {
        tempArrPerMinValue.insert(i,EcgAlgOut.arrPerMinValue[i]);
    }
    ECGParamResult.setArrPerMinValue(tempArrPerMinValue);

    QMap<int,float> tempStValue;
    for(int j =ECG_LEAD_I;j<=ECG_LEAD_V6;j++)
    {
        tempStValue.insert(j,EcgAlgOut.stValue[j]);
        stBeatTemplate[j].clear ();
        for(int k=0;k<BEAT_TEMPLATE_LENGTH;k++)
        {
            stBeatTemplate[j].append (EcgAlgOut.beatTemplate[j][k]);
        }
    }
    ECGParamResult.setStValue (tempStValue);
    ECGParamResult.setStBeatTemplate (stBeatTemplate);

    ECGParamResult.setIsoShift (EcgAlgOut.isoShift * (-1));         //Negative value in UI based on Mindray
    ECGParamResult.setJShift   (EcgAlgOut.jShift);
    ECGParamResult.setStShift  (EcgAlgOut.stShift);





//    int ii= 1 ;
//    for(int i = ECG_ARRHYTHMIA_ASYSTOLE;i<ECG_ARRHYTHMIA_SIZE;i++)
//    {
//        if(ECGParamResult.arrhythmia()[i])
//        {
//            if(ii)
//            {
//                qDebug()<<"\n\n"<<QDateTime::currentDateTime ().time ().toString ()<<"\n------------------";
//                ii=0;
//            }
//            qDebug()<<ECG_ARRHYTHMIA(i);
//        }
//    }

//    //For debug ---------------------------------------------------------------------------------
//        static RepEcgParamResult   previous_ECGParamResult ;

//        int ii= 1 ;
//        for(int i = ECG_ARRHYTHMIA_ASYSTOLE;i<ECG_ARRHYTHMIA_SIZE;i++)
//        {
//            if(ECGParamResult.arrhythmia()[i]!=previous_ECGParamResult.arrhythmia()[i])
//            {
//                if(ii)
//                {
//                    qDebug()<<"\n\n"<<QDateTime::currentDateTime ().time ().toString ()<<"\n------------------";
//                    ii=0;
//                }
//                qDebug()<<ECG_ARRHYTHMIA(i)<<":\t"<<ECGParamResult.arrhythmia()[i];
//            }
//        }
//        previous_ECGParamResult = ECGParamResult ;

//    static int dummyTimer= 0;
//    dummyTimer += 8;

//        if(dummyTimer>200)
//        {
//            dummyTimer = 0;
//            qDebug()<<"\n\n"<<QDateTime::currentDateTime ().time ().toString ()<<"\n------------------";
//            for(int i = ECG_ARRHYTHMIA_ASYSTOLE;i<ECG_ARRHYTHMIA_SIZE;i++)
//            {
//                QString arr = QVariant::fromValue(ECG_ARRHYTHMIA(i)).toString();
//                qDebug()<<arr.leftJustified(40, ' ')<<"\t"<<ECGParamResult.arrhythmia()[i];
//            }
//        }

//static int dummyTimer= 0;
//dummyTimer += 8;

//    if(dummyTimer>200)
//    {
//        dummyTimer = 0;
//        qDebug()<<"\n\n"<<QDateTime::currentDateTime ().time ().toString ()<<"\n------------------";
//        for(int j =ECG_LEAD_I;j<=ECG_LEAD_V6;j++)
//        {
//            qDebug()<<"ST "<<ECG_LEAD_TYPE(j)<<":\t"<<ECGParamResult.stValue ()[j];
//        }
//    }

//    if (ECGParamResult.stValue ()[ECG_LEAD_II] < -0.2 ||ECGParamResult.stValue ()[ECG_LEAD_II] > 0.2)
//    {
//        qDebug()<<"\n\n"<<QDateTime::currentDateTime ().time ().toString ()<<"\n------------------";
//        qDebug()<<"ST "<<ECG_LEAD_TYPE(ECG_LEAD_II)<<":\t"<<ECGParamResult.stValue ()[ECG_LEAD_II];
//    }

}

RepEcgParamResult Ecg::mainECG()
{
    //ecgWriteToFile();

    ecgExtractPaceLocation();

    ecgExtractSignal();

    ecgExtractSetting();

    ecgCheckLeads();

    ecgFindBestLead();

    ecgCheckAlgorithmResets();

    ecgExecuteAlg() ;

    ecgCollectResult();


    // Send Results
   // ECGParamResult.setTimestamp (QDateTime::currentMSecsSinceEpoch());
    return ECGParamResult;
}


void Ecg::ecgWriteToFile()
{
    if (ECGSetting.wire ()!=ECG_WIRE_3)         //TODO Remove this rule when Raw-III lead will be OK
    {
        for(int LeadCnt=ECG_RAW_LEAD_I;LeadCnt<ECG_RAW_LEAD_NUM_SIZE;LeadCnt++)
        {
            QTextStream out(&fileRawEcg[LeadCnt]);
            QVector<ECG_RAWDATA_TYPE> data = EcgRaw.ecgRawSignal().at(LeadCnt) ;
            for(int i=0;i<data.size();i++)
            {
                out << data[i]<<"\n";
            }
        }
    }
    else
    {
        QTextStream out(&fileRawEcgChosen);
        QVector<ECG_RAWDATA_TYPE> data = EcgRawChosen.ecgRawSignal ();
        for(int i=0;i<data.size();i++)
        {
            out << data[i]<<"\n";
        }
    }
}

//void Ecg::ecgWriteToFile()
//{
//    for(int LeadCnt=ECG_LEAD_I;LeadCnt<8;LeadCnt++)
//    {
//        QTextStream out(&fileRawEcg[LeadCnt]);
//        QVector<int> data = ecgProcessingSignal[LeadCnt] ;
//        for(int i=0;i<data.size();i++)
//        {
//            out << data[i]<<"\n";
//        }
//    }
//}

void Ecg::ecgInitWriteToFile(void)
{

    fileRawEcg[0].setFileName ("/home/FileRawEcg/RawEcg_I.txt");
    fileRawEcg[1].setFileName ("/home/FileRawEcg/RawEcg_II.txt");
    fileRawEcg[2].setFileName ("/home/FileRawEcg/RawEcg_V1.txt");
    fileRawEcg[3].setFileName ("/home/FileRawEcg/RawEcg_V2.txt");
    fileRawEcg[4].setFileName ("/home/FileRawEcg/RawEcg_V3.txt");
    fileRawEcg[5].setFileName ("/home/FileRawEcg/RawEcg_V4.txt");
    fileRawEcg[6].setFileName ("/home/FileRawEcg/RawEcg_V5.txt");
    fileRawEcg[7].setFileName ("/home/FileRawEcg/RawEcg_V6.txt");

    fileRawEcg[0].open(QFile::WriteOnly | QFile::Text);
    fileRawEcg[1].open(QFile::WriteOnly | QFile::Text);
    fileRawEcg[2].open(QFile::WriteOnly | QFile::Text);
    fileRawEcg[3].open(QFile::WriteOnly | QFile::Text);
    fileRawEcg[4].open(QFile::WriteOnly | QFile::Text);
    fileRawEcg[5].open(QFile::WriteOnly | QFile::Text);
    fileRawEcg[6].open(QFile::WriteOnly | QFile::Text);
    fileRawEcg[7].open(QFile::WriteOnly | QFile::Text);


    fileRawEcgChosen.setFileName ("/home/FileRawEcg/RawEcg_Chosen.txt");
    fileRawEcgChosen.open(QFile::WriteOnly | QFile::Text);
}

void Ecg::ecgFindBestLead()
{
    if(ECGSetting.smartLead ())
    {
        switch(ECGSetting.wire ())
        {
        case ECG_WIRE_3:
            analysisLead = ECGSetting.lead () ;
            break;
        case ECG_WIRE_5:
        case ECG_WIRE_10:
            if(ecgLeadOff[ECGSetting.lead ()])
            {
                if(!ecgLeadOff[ECG_LEAD_II])
                {
                    analysisLead = ECG_LEAD_II ;
                }
                else if(!ecgLeadOff[ECG_LEAD_I])
                {
                    analysisLead = ECG_LEAD_I ;
                }
                else if(!ecgLeadOff[ECG_LEAD_III])
                {
                    analysisLead = ECG_LEAD_III ;
                }
                else
                {
                    analysisLead = ECGSetting.lead () ;
                }
            }
            else
            {
                analysisLead = ECGSetting.lead () ;
            }
            break;
        default:
            analysisLead = ECGSetting.lead () ;
            break;
        }
    }
    else
    {
        analysisLead = ECGSetting.lead () ;
    }
}

void Ecg::ecgCheckAlgorithmResets()
{
    // 1. Algorithms will be reset if analysis lead disconnected.
    if(ecgLeadOff[analysisLead])
    {
        algResetFlag = ECG_RESET_FLAG_LEADOFF;
    }

    // 2. Algorithms will be reset if ECG cable disconnected.
    if(EcgFlag.noCable ())
    {
        algResetFlag = ECG_RESET_FLAG_NO_CABLE;
    }

    // 3. Algorithms will be reset if analysis lead changes.
    static int previous_analysisLead  = -1 ;
    if(previous_analysisLead != analysisLead)
    {
        previous_analysisLead = analysisLead ;
        algResetFlag = ECG_RESET_FLAG_ANALYSIS_LEAD_CHANGED;
    }

    // 4.Algorithms will be reset if Wire Type changes.
    static int previous_wireType  = -1 ;
    if(previous_wireType != ECGSetting.wire ())
    {
        previous_wireType = ECGSetting.wire () ;
        algResetFlag = ECG_RESET_FLAG_WIRE_TYPE_CHANGED;
    }


    // 5. Algorithms will be reset if patient category changes.
    static int previous_PatientCategory = -1 ;

    if(previous_PatientCategory != PatientSetting.category())
    {
        previous_PatientCategory = PatientSetting.category() ;
        algResetFlag = ECG_RESET_FLAG_PATIENT_CATEGORY_CHANGED;
    }


    // 6.Algorithms will be reset if pace detect setting changed.
    static int previous_PaceDetect = -1 ;

    if(previous_PaceDetect != ECGSetting.paceDetect())
    {
        previous_PaceDetect = ECGSetting.paceDetect() ;
        algResetFlag = ECG_RESET_FLAG_PACE_DETECT_CHANGED;
    }


    // 7.Algorithms will be reset if patient dischrged.
    if(PatientSetting.id ()<=0)
    {
        algResetFlag = ECG_RESET_FLAG_PATIENT_DISCHARGED;
    }

    // 8.Algorithms will be reset if device Standby.
    if(DeviceSetting.standby ())
    {
        algResetFlag = ECG_RESET_FLAG_DEVICE_STANDBY;
    }


    // 9.Algorithms will be reset if user push Relean button
    if(ECGSetting.relearn())
    {
        algResetFlag = ECG_RESET_FLAG_RELEARN;
    }
}


void Ecg::ecgExtractPaceLocation()
{
    ecgPaceLocation.clear ();

    switch(ECGSetting.wire ())
    {
    case ECG_WIRE_3:
        for(int sampleCount=0;sampleCount<EcgRawChosen.ecgRawSignal().size();sampleCount++)
        {
            if(EcgRawChosen.ecgRawSignal().at(sampleCount)==PACE_CODE)
            {
                ecgPaceLocation.append (true);
            }
            else
            {
                ecgPaceLocation.append (false);
            }
        }
        break;
    case ECG_WIRE_5:
    case ECG_WIRE_10:
        for(int sampleCount=0;sampleCount<EcgRaw.ecgRawSignal().at(0).size ();sampleCount++)
        {
            if(EcgRaw.ecgRawSignal().at(ECG_RAW_LEAD_II).at(sampleCount)==PACE_CODE)
            {
                ecgPaceLocation.append (true);
            }
            else
            {
                ecgPaceLocation.append (false);
            }
        }
        break;
    }
}

