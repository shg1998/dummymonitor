#ifndef QDEFAULTVALUE_H
#define QDEFAULTVALUE_H

#include <QDebug>
//#include <QColor>
#include  <QObject>
#include <QMap>
#include <QPair>

#include "propertyhelper.h"
#include "extra/qutilitis.h"
#include "enumeration/eibp.h"
#include "types.h"
#include "qconverter.h"
#include "heartrateselector.h"
#include "enumeration/eecg.h"
#include "enumeration/ebfa.h"

using namespace EnumIBP;


class QConst : public QObject
{
    Q_OBJECT

    //UI
    CONST_PROPERTY(QString,MENU_STATE_OPEN ,"OPEN")
    CONST_PROPERTY(QString,MENU_STATE_CLOSE ,"CLOSE")


    //COLOR
    CONST_PROPERTY(QString,ECG_COLOR ,"#00ff00")//44d77d
    CONST_PROPERTY(QString,SPO2_COLOR ,"#9400d3")
    CONST_PROPERTY(QString,NIBP_COLOR ,"#ffffff")
    CONST_PROPERTY(QString,IBP1_COLOR ,"#F00000")
    CONST_PROPERTY(QString,IBP2_COLOR ,"#1E90FF")
    CONST_PROPERTY(QString,RESP_COLOR ,"#ffff00")
    CONST_PROPERTY(QString,TEMP_COLOR ,"#00cde1")
    CONST_PROPERTY(QString,GAS_COLOR ,"#ffff00")
    CONST_PROPERTY(QString,BFA_COLOR ,"#6a5acd")

    CONST_PROPERTY(QString,PATIENT_PINK_COLOR , "#ff1493")
    CONST_PROPERTY(QString,PATIENT_BLUE_COLOR , "#00bfff")
    CONST_PROPERTY(QString,PATIENT_DEFAULT_COLOR , "#ffffff")

    //Patirnt
    CONST_PROPERTY (QVariantList ,PATIENT_BEDNO,Utilits::listGenerator (1,64,1))

    // IBP SCALE
    CONST_PROPERTY(int,IBP_SCALE_HIGH,200)
    CONST_PROPERTY(int,IBP_SCALE_LOW,-20)

    CONST_PROPERTY(int,ART_SCALE_HIGH,200)
    CONST_PROPERTY(int,ART_SCALE_LOW,40)

    CONST_PROPERTY(int,PAP_SCALE_HIGH,80;)
    CONST_PROPERTY(int,PAP_SCALE_LOW,-10;)

    CONST_PROPERTY(int,CVP_SCALE_HIGH,30)
    CONST_PROPERTY(int,CVP_SCALE_LOW,-10)

    CONST_PROPERTY(int,LAP_SCALE_HIGH,40)
    CONST_PROPERTY(int,LAP_SCALE_LOW,-10)

    CONST_PROPERTY(int,RAP_SCALE_HIGH,30)
    CONST_PROPERTY(int,RAP_SCALE_LOW,-10)

    CONST_PROPERTY(int,LVP_SCALE_HIGH,200)
    CONST_PROPERTY(int,LVP_SCALE_LOW,-20)

    CONST_PROPERTY(int,RVP_SCALE_HIGH,80)
    CONST_PROPERTY(int,RVP_SCALE_LOW,-10)
    CONST_PROPERTY(int,RVP_SCALE_SIGN,35)

    CONST_PROPERTY (int,ICP_SCALE_HIGH,40)
    CONST_PROPERTY (int,ICP_SCALE_LOW,-10)

    CONST_PROPERTY (QVariantList ,IBP_CALIBVALUE,Utilits::listGenerator (50,300,1))




    //ALARM
    CONST_PROPERTY (float,ECG_ALARM_FROM,30)
    CONST_PROPERTY (float,ECG_ALARM_TO,250)
    CONST_PROPERTY (float,ECG_ALARM_HIGH,150)
    CONST_PROPERTY (float,ECG_ALARM_LOW,50)
    CONST_PROPERTY (float,ECG_ALARM_LEVEL,1)
    CONST_PROPERTY (float,ECG_ALARM_STEP,5)

    CONST_PROPERTY (float,RESP_ALARM_FROM,0)
    CONST_PROPERTY (float,RESP_ALARM_TO,150)
    CONST_PROPERTY (float,RESP_ALARM_LEVEL,1)
    CONST_PROPERTY (float,RESP_ALARM_STEP,1)
    CONST_PROPERTY (QVariantList ,RESP_APNEADELAY,Utilits::listGenerator (10,40,10))
    CONST_PROPERTY (QVariantList ,RESP_ALARM_HIGH,Utilits::multiRangeListGenerator ({{0, 20}, {20, 100}},{1, 5}))
    CONST_PROPERTY (QVariantList ,RESP_ALARM_LOW,Utilits::multiRangeListGenerator ({{0, 20}, {20, 100}},{1, 5}))
    CONST_PROPERTY (QVariantList ,RESP_ALARM,Utilits::listGenerator (0,150,1))
    CONST_PROPERTY (QVariantList ,RESP_ALARM_MODEL,Utilits::listFGenerator (0,150,1))

    CONST_PROPERTY (float,SPO2_ALARM_FROM,50)
    CONST_PROPERTY (float,SPO2_ALARM_TO,100)
    CONST_PROPERTY (float,SPO2_ALARM_HIGH,100)
    CONST_PROPERTY (float,SPO2_ALARM_LOW,90)
    CONST_PROPERTY (float,SPO2_ALARM_STEP,1)
    CONST_PROPERTY (QVariantList ,SPO2_ALARM_MODEL,Utilits::listFGenerator (50,100,1))


    CONST_PROPERTY (float,NIBP_ALARM_SYS_ADULT_FROM,30)
    CONST_PROPERTY (float,NIBP_ALARM_SYS_ADULT_TO,255)
    CONST_PROPERTY (float,NIBP_ALARM_SYS_ADULT_HIGH,160)
    CONST_PROPERTY (float,NIBP_ALARM_SYS_ADULT_LOW,90)

    CONST_PROPERTY (float,NIBP_ALARM_SYS_NEO_FROM,30)
    CONST_PROPERTY (float,NIBP_ALARM_SYS_NEO_TO,135)
    CONST_PROPERTY (float,NIBP_ALARM_SYS_NEO_HIGH,90)
    CONST_PROPERTY (float,NIBP_ALARM_SYS_NEO_LOW,40)

    CONST_PROPERTY (float,NIBP_ALARM_SYS_PED_FROM,30)
    CONST_PROPERTY (float,NIBP_ALARM_SYS_PED_TO,240)
    CONST_PROPERTY (float,NIBP_ALARM_SYS_PED_HIGH,120)
    CONST_PROPERTY (float,NIBP_ALARM_SYS_PED_LOW,70)

    CONST_PROPERTY (float,NIBP_ALARM_DIA_ADULT_FROM,15)
    CONST_PROPERTY (float,NIBP_ALARM_DIA_ADULT_TO,220)
    CONST_PROPERTY (float,NIBP_ALARM_DIA_ADULT_HIGH,90)
    CONST_PROPERTY (float,NIBP_ALARM_DIA_ADULT_LOW,50)

    CONST_PROPERTY (float,NIBP_ALARM_DIA_NEO_FROM,15)
    CONST_PROPERTY (float,NIBP_ALARM_DIA_NEO_TO,110)
    CONST_PROPERTY (float,NIBP_ALARM_DIA_NEO_HIGH,60)
    CONST_PROPERTY (float,NIBP_ALARM_DIA_NEO_LOW,20)

    CONST_PROPERTY (float,NIBP_ALARM_DIA_PED_FROM,15)
    CONST_PROPERTY (float,NIBP_ALARM_DIA_PED_TO,220)
    CONST_PROPERTY (float,NIBP_ALARM_DIA_PED_HIGH,70)
    CONST_PROPERTY (float,NIBP_ALARM_DIA_PED_LOW,40)

    CONST_PROPERTY (float,NIBP_ALARM_MAP_ADULT_FROM,20)
    CONST_PROPERTY (float,NIBP_ALARM_MAP_ADULT_TO,235)
    CONST_PROPERTY (float,NIBP_ALARM_MAP_ADULT_HIGH,110)
    CONST_PROPERTY (float,NIBP_ALARM_MAP_ADULT_LOW,60)

    CONST_PROPERTY (float,NIBP_ALARM_MAP_NEO_FROM,20)
    CONST_PROPERTY (float,NIBP_ALARM_MAP_NEO_TO,125)
    CONST_PROPERTY (float,NIBP_ALARM_MAP_NEO_HIGH,70)
    CONST_PROPERTY (float,NIBP_ALARM_MAP_NEO_LOW,25)

    CONST_PROPERTY (float,NIBP_ALARM_MAP_PED_FROM,20)
    CONST_PROPERTY (float,NIBP_ALARM_MAP_PED_TO,230)
    CONST_PROPERTY (float,NIBP_ALARM_MAP_PED_HIGH,90)
    CONST_PROPERTY (float,NIBP_ALARM_MAP_PED_LOW,50)

    CONST_PROPERTY (float,NIBP_ALARM_STEP,5)
    CONST_PROPERTY (float,NIBP_ALARM_LEVEL,1)
    CONST_PROPERTY (QVariantList ,NIBP_ALARM_MODEL,Utilits::listFGenerator (15,255,1))

    CONST_PROPERTY (float,TEMP_ALARM_FROM,0)
    CONST_PROPERTY (float,TEMP_ALARM_TO,50)
    CONST_PROPERTY (float,TEMP_ALARM_T1_HIGH,39)
    CONST_PROPERTY (float,TEMP_ALARM_T1_LOW,35)
    CONST_PROPERTY (float,TEMP_ALARM_T2_HIGH,40)
    CONST_PROPERTY (float,TEMP_ALARM_T2_LOW,36)
    CONST_PROPERTY (float,TEMP_ALARM_DT_HIGH,5)
    CONST_PROPERTY (float,TEMP_ALARM_DT_LOW,1)
    CONST_PROPERTY (float,TEMP_ALARM_STEP,0.5)
    CONST_PROPERTY (QVariantList ,TEMP_ALARM_MODEL,Utilits::listFGenerator (0,100,0.5))



    CONST_PROPERTY (float,IBP_ALARM_IBP_FROM,-50)
    CONST_PROPERTY (float,IBP_ALARM_IBP_TO,300)
    CONST_PROPERTY (float,IBP_ALARM_IBP_SYS_HIGH,150)
    CONST_PROPERTY (float,IBP_ALARM_IBP_SYS_LOW,80)
    CONST_PROPERTY (float,IBP_ALARM_IBP_DIA_HIGH,100)
    CONST_PROPERTY (float,IBP_ALARM_IBP_DIA_LOW,50)
    CONST_PROPERTY (float,IBP_ALARM_IBP_MEAN_HIGH,115)
    CONST_PROPERTY (float,IBP_ALARM_IBP_MEAN_LOW,60)
    CONST_PROPERTY (float,IBP_ALARM_IBP_STEP,5)

    CONST_PROPERTY (float,IBP_ALARM_ART_FROM,-50)
    CONST_PROPERTY (float,IBP_ALARM_ART_TO,300)
    CONST_PROPERTY (float,IBP_ALARM_ART_SYS_HIGH,150)
    CONST_PROPERTY (float,IBP_ALARM_ART_SYS_LOW,80)
    CONST_PROPERTY (float,IBP_ALARM_ART_DIA_HIGH,100)
    CONST_PROPERTY (float,IBP_ALARM_ART_DIA_LOW,50)
    CONST_PROPERTY (float,IBP_ALARM_ART_MEAN_HIGH,115)
    CONST_PROPERTY (float,IBP_ALARM_ART_MEAN_LOW,60)
    CONST_PROPERTY (float,IBP_ALARM_ART_STEP,5)

    CONST_PROPERTY (float,IBP_ALARM_LVP_FROM,-50)
    CONST_PROPERTY (float,IBP_ALARM_LVP_TO,300)
    CONST_PROPERTY (float,IBP_ALARM_LVP_SYS_HIGH,150)
    CONST_PROPERTY (float,IBP_ALARM_LVP_SYS_LOW,80)
    CONST_PROPERTY (float,IBP_ALARM_LVP_DIA_HIGH,20)
    CONST_PROPERTY (float,IBP_ALARM_LVP_DIA_LOW,-5)
    CONST_PROPERTY (float,IBP_ALARM_LVP_MEAN_HIGH,80)
    CONST_PROPERTY (float,IBP_ALARM_LVP_MEAN_LOW,20)
    CONST_PROPERTY (float,IBP_ALARM_LVP_STEP,5)

    CONST_PROPERTY (float,IBP_ALARM_PAP_FROM,-50)
    CONST_PROPERTY (float,IBP_ALARM_PAP_TO,120)
    CONST_PROPERTY (float,IBP_ALARM_PAP_SYS_HIGH,40)
    CONST_PROPERTY (float,IBP_ALARM_PAP_SYS_LOW,5)
    CONST_PROPERTY (float,IBP_ALARM_PAP_DIA_HIGH,20)
    CONST_PROPERTY (float,IBP_ALARM_PAP_DIA_LOW,-5)
    CONST_PROPERTY (float,IBP_ALARM_PAP_MEAN_HIGH,30)
    CONST_PROPERTY (float,IBP_ALARM_PAP_MEAN_LOW,0)
    CONST_PROPERTY (float,IBP_ALARM_PAP_STEP,1)

    CONST_PROPERTY (float,IBP_ALARM_RVP_FROM,-50)
    CONST_PROPERTY (float,IBP_ALARM_RVP_TO,100)
    CONST_PROPERTY (float,IBP_ALARM_RVP_SYS_HIGH,40)
    CONST_PROPERTY (float,IBP_ALARM_RVP_SYS_LOW,5)
    CONST_PROPERTY (float,IBP_ALARM_RVP_DIA_HIGH,15)
    CONST_PROPERTY (float,IBP_ALARM_RVP_DIA_LOW,-5)
    CONST_PROPERTY (float,IBP_ALARM_RVP_MEAN_HIGH,30)
    CONST_PROPERTY (float,IBP_ALARM_RVP_MEAN_LOW,0)
    CONST_PROPERTY (float,IBP_ALARM_RVP_STEP,1)

    CONST_PROPERTY (float,IBP_ALARM_CVP_FROM,-50)
    CONST_PROPERTY (float,IBP_ALARM_CVP_TO,100)
    CONST_PROPERTY (float,IBP_ALARM_CVP_MEAN_HIGH,15)
    CONST_PROPERTY (float,IBP_ALARM_CVP_MEAN_LOW,-5)
    CONST_PROPERTY (float,IBP_ALARM_CVP_STEP,1)

    CONST_PROPERTY (float,IBP_ALARM_LAP_FROM,-50)
    CONST_PROPERTY (float,IBP_ALARM_LAP_TO,100)
    CONST_PROPERTY (float,IBP_ALARM_LAP_MEAN_HIGH,20)
    CONST_PROPERTY (float,IBP_ALARM_LAP_MEAN_LOW,-5)
    CONST_PROPERTY (float,IBP_ALARM_LAP_STEP,1)

    CONST_PROPERTY (float,IBP_ALARM_RAP_FROM,-50)
    CONST_PROPERTY (float,IBP_ALARM_RAP_TO,100)
    CONST_PROPERTY (float,IBP_ALARM_RAP_MEAN_HIGH,15)
    CONST_PROPERTY (float,IBP_ALARM_RAP_MEAN_LOW,-5)
    CONST_PROPERTY (float,IBP_ALARM_RAP_STEP,1)


    CONST_PROPERTY (float,IBP_ALARM_ICP_FROM,-40)
    CONST_PROPERTY (float,IBP_ALARM_ICP_TO,100)
    CONST_PROPERTY (float,IBP_ALARM_ICP_ADULT_HIGH,10)
    CONST_PROPERTY (float,IBP_ALARM_ICP_NEO_HIGH,4)
    CONST_PROPERTY (float,IBP_ALARM_ICP_PED_HIGH,4)
    CONST_PROPERTY (float,IBP_ALARM_ICP_MEAN_LOW,0)
    CONST_PROPERTY (float,IBP_ALARM_ICP_STEP,1)
    CONST_PROPERTY (QVariantList ,IBP_ALARM_MODEL,Utilits::listFGenerator (-50,300,1))


    CONST_PROPERTY (QString,ALARM_ICON_LOW,"small-left")
    CONST_PROPERTY (QString,ALARM_ICON_HIGH,"small-right")

    CONST_PROPERTY (QString,ALARM_COLOR_LEVEL_1,"red")
    CONST_PROPERTY (QString,ALARM_COLOR_LEVEL_2,"yellow")
    CONST_PROPERTY (QString,ALARM_COLOR_LEVEL_3,"#00b4d8")
    CONST_PROPERTY (QString,ALARM_COLOR_LEVEL_4,"#111313")


    //STATES
    CONST_PROPERTY (QString,STATE_SHOW,"SHOW")
    CONST_PROPERTY (QString,STATE_HIDE,"HIDE")


    // TYPES
    CONST_TYPE (int,IBP_BLANK_NUMBER,IBP_BLANK_NUMBER)
     CONST_TYPE (int,IBP_INVALID_NUMBER,IBP_INVALID_NUMBER)

    CONST_TYPE (int,ECG_INVALID_NUMBER,ECG_INVALID_NUMBER)

    CONST_TYPE (int,SPO2_INVALID_NUMBER,SPO2_INVALID_NUMBER)

    CONST_TYPE (int,TEMP_BLANK_NUMBER,TEMP_BLANK_NUMBER)

    CONST_TYPE (int,RESP_BLANK_NUMBER,RESP_BLANK_NUMBER)
    CONST_TYPE (int,RESP_INVALID_NUMBER,RESP_INVALID_NUMBER)

    CONST_TYPE (QString,FONT_DEFAULT,"Ubuntu Condensed")
    CONST_TYPE (QString,FONT_ANTON,"Anton")


    CONST_PROPERTY (QVariantList ,IBP_SCALE_LIST_mmHg,Utilits::listGenerator (-50,300,10))
    CONST_PROPERTY (QVariantList ,ART_SCALE_LIST_mmHg,Utilits::listGenerator (-50,300,10))
    CONST_PROPERTY (QVariantList ,PAP_SCALE_LIST_mmHg,Utilits::listGenerator (-50,300,5))
    CONST_PROPERTY (QVariantList ,CVP_SCALE_LIST_mmHg,Utilits::listGenerator (-50,300,5))
    CONST_PROPERTY (QVariantList ,LAP_SCALE_LIST_mmHg,Utilits::listGenerator (-50,300,5))
    CONST_PROPERTY (QVariantList ,RAP_SCALE_LIST_mmHg,Utilits::listGenerator (-50,300,5))
    CONST_PROPERTY (QVariantList ,LVP_SCALE_LIST_mmHg,Utilits::listGenerator (-50,300,10))
    CONST_PROPERTY (QVariantList ,RVP_SCALE_LIST_mmHg,Utilits::listGenerator (-50,300,5))
    CONST_PROPERTY (QVariantList ,ICP_SCALE_LIST_mmHg,Utilits::listGenerator (-40,100,5))






    // ARRHYTHMIA
    CONST_PROPERTY (QVariantList ,ASYSTOLE_DELAY,Utilits::listGenerator (3,10,1))
    CONST_PROPERTY (QVariantList ,EXTREME_TACHY_BRADY,Utilits::listGenerator (15,40,1)+Utilits::listGenerator (45,300,5))
    CONST_PROPERTY (QVariantList ,PVCS_MIN,Utilits::listGenerator (1,100,1))
    CONST_PROPERTY (QVariantList ,PAUSE_THRESHOLD,Utilits::listFGenerator (1.5,3.0,0.5))
    CONST_PROPERTY (QVariantList ,PAUSE,Utilits::listGenerator (1,15,1))
    CONST_PROPERTY (QVariantList ,MULTI_PVCS,Utilits::listGenerator (3,31,1))
    QVariantList AF_IRR_EXTRA_VALUE={10, 15, 30} ;
    CONST_PROPERTY (QVariantList ,AF_IRR,Utilits::listGenerator (0,5,1)+AF_IRR_EXTRA_VALUE)


    //RECORD
    CONST_PROPERTY (QVariantList ,MANUAL_REC_DELAY,Utilits::listGenerator (5,15,5))




    //gas
    QVariantList GASCompensate_EXTRA_VALUE={"Off"};
    CONST_PROPERTY (QVariantList ,GASCompensate,GASCompensate_EXTRA_VALUE+Utilits::listGenerator (30,100,10))
    CONST_PROPERTY (QVariantList ,GAS_Alarm_EtCo2_V,Utilits::listFGenerator(0.4,13,0.1))
    CONST_PROPERTY (QVariantList ,GAS_Alarm_EtCo2_mmHg,Utilits::listGenerator(3,99,1))
    CONST_PROPERTY (QVariantList ,GAS_Alarm_EtCo2_Kpa,Utilits::listFGenerator(0.4,13.2,0.1))

    CONST_PROPERTY (QVariantList ,GAS_Alarm_Fico2_V,Utilits::listFGenerator(0.4,13,0.1))
    CONST_PROPERTY (QVariantList ,GAS_Alarm_Fico2_mmHg,Utilits::listGenerator(3,99,1))
    CONST_PROPERTY (QVariantList ,GAS_Alarm_Fico2_Kpa,Utilits::listFGenerator(0.4,13.2,0.1))

    CONST_PROPERTY (QVariantList ,IBP_SCALE_LIST_cmH2O, Utilits::listConverter(IBP_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_cmH2O,&QConverter::unitPressureConvert, qConverter))
    CONST_PROPERTY (QVariantList ,ART_SCALE_LIST_cmH2O, Utilits::listConverter(ART_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_cmH2O,&QConverter::unitPressureConvert, qConverter))
    CONST_PROPERTY (QVariantList ,PAP_SCALE_LIST_cmH2O, Utilits::listConverter(PAP_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_cmH2O,&QConverter::unitPressureConvert, qConverter))
    CONST_PROPERTY (QVariantList ,CVP_SCALE_LIST_cmH2O, Utilits::listConverter(CVP_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_cmH2O,&QConverter::unitPressureConvert, qConverter))
    CONST_PROPERTY (QVariantList ,LAP_SCALE_LIST_cmH2O, Utilits::listConverter(LAP_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_cmH2O,&QConverter::unitPressureConvert, qConverter))
    CONST_PROPERTY (QVariantList ,RAP_SCALE_LIST_cmH2O, Utilits::listConverter(RAP_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_cmH2O,&QConverter::unitPressureConvert, qConverter))
    CONST_PROPERTY (QVariantList ,LVP_SCALE_LIST_cmH2O, Utilits::listConverter(LVP_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_cmH2O,&QConverter::unitPressureConvert, qConverter))
    CONST_PROPERTY (QVariantList ,RVP_SCALE_LIST_cmH2O, Utilits::listConverter(RVP_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_cmH2O,&QConverter::unitPressureConvert, qConverter))
    CONST_PROPERTY (QVariantList ,ICP_SCALE_LIST_cmH2O, Utilits::listConverter(ICP_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_cmH2O,&QConverter::unitPressureConvert, qConverter))


    CONST_PROPERTY (QVariantList ,IBP_SCALE_LIST_KPa, Utilits::listConverter(IBP_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_KPa,&QConverter::unitPressureConvert, qConverter))
    CONST_PROPERTY (QVariantList ,ART_SCALE_LIST_KPa, Utilits::listConverter(ART_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_KPa,&QConverter::unitPressureConvert, qConverter))
    CONST_PROPERTY (QVariantList ,PAP_SCALE_LIST_KPa, Utilits::listConverter(PAP_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_KPa,&QConverter::unitPressureConvert, qConverter))
    CONST_PROPERTY (QVariantList ,CVP_SCALE_LIST_KPa, Utilits::listConverter(CVP_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_KPa,&QConverter::unitPressureConvert, qConverter))
    CONST_PROPERTY (QVariantList ,LAP_SCALE_LIST_KPa, Utilits::listConverter(LAP_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_KPa,&QConverter::unitPressureConvert, qConverter))
    CONST_PROPERTY (QVariantList ,RAP_SCALE_LIST_KPa, Utilits::listConverter(RAP_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_KPa,&QConverter::unitPressureConvert, qConverter))
    CONST_PROPERTY (QVariantList ,LVP_SCALE_LIST_KPa, Utilits::listConverter(LVP_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_KPa,&QConverter::unitPressureConvert, qConverter))
    CONST_PROPERTY (QVariantList ,RVP_SCALE_LIST_KPa, Utilits::listConverter(RVP_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_KPa,&QConverter::unitPressureConvert, qConverter))
    CONST_PROPERTY (QVariantList ,ICP_SCALE_LIST_KPa, Utilits::listConverter(ICP_SCALE_LIST_mmHg,IBP_UNIT_TYPE::IBP_UNIT_mmHg,IBP_UNIT_TYPE::IBP_UNIT_KPa,&QConverter::unitPressureConvert, qConverter))


    //BFA
    CONST_PROPERTY (QVariantList ,BFAAlarm,Utilits::listGenerator (20,100,1))
    CONST_TYPE(int, BFA_INVALID_VALUE, BFA_INVALID_VALUE)


    public:
        explicit QConst (QObject *parent = nullptr) ;
        static QString getAlarmColor(const int level);
        Q_INVOKABLE int selectHeartRateSource(
            int requested,
            int ecg,
            int spo2,
            int ibp1,
            int ibp2) const
        {
            static_assert(
                int(EnumECG::ECG_SOURCE_AUTO) ==
                    HeartRateSelection::Auto,
                "Auto source mapping"
            );

            static_assert(
                int(EnumECG::ECG_SOURCE_ECG) ==
                    HeartRateSelection::Ecg,
                "ECG source mapping"
            );

            static_assert(
                int(EnumECG::ECG_SOURCE_SPO2) ==
                    HeartRateSelection::Spo2,
                "SpO2 source mapping"
            );

            static_assert(
                int(EnumECG::ECG_SOURCE_IBP1) ==
                    HeartRateSelection::Ibp1,
                "IBP1 source mapping"
            );

            static_assert(
                int(EnumECG::ECG_SOURCE_IBP2) ==
                    HeartRateSelection::Ibp2,
                "IBP2 source mapping"
            );

            static_assert(
                ECG_INVALID_NUMBER == -1 &&
                SPO2_INVALID_NUMBER == 0 &&
                IBP_INVALID_NUMBER == 9998 &&
                IBP_BLANK_NUMBER == 9999,
                "Rate sentinel mapping"
            );

            return HeartRateSelection::select(
                requested,
                ecg,
                spo2,
                ibp1,
                ibp2
            ).source;
        }

public slots:
    const  QVariantList getIBPScaleList(QString IBP_LABEL_TYPE,QString IBP_UNIT_LABEL);

    const  QVariantMap getIBPScaleRange(QString IBP_LABEL_TYPE, QString IBP_UNIT_LABEL);
    const  QVariantMap getIBPCalibRange(QString IBP_UNIT_LABEL);
    const  QVariant  getPatientColor( int PATIENT_GENDER);
    const  QString  getPatientIcon( int PATIENT_GENDER, int PATIENT_CATEGORY);
    const  QVariantMap getNIBPAlarmRange(int PATIENT_CATEGORY);
    const  QVariantMap getIBPAlarmRange(int IBP_LABEL_TYPE, int PATIENT_CATEGORY);


private:
    QConverter qConverter;
};

inline QConst::QConst(QObject *parent){

}




inline const QVariantMap QConst::getIBPScaleRange(QString IBP_LABEL_TYPE,QString IBP_UNIT_LABEL)
{
    QVariantMap range;
    std::string str = QString("%1_SCALE_LOW").arg (IBP_LABEL_TYPE).toStdString();
    range["LOW"]= property (str.c_str());
    str = QString("%1_SCALE_HIGH").arg (IBP_LABEL_TYPE).toStdString();
    range["HIGH"]= property (str.c_str());

    switch (qConverter.ibpUnitTypeToInt(IBP_UNIT_LABEL)) {
    case IBP_UNIT_KPa:
        range["LOW"]=qConverter.unitPressureConvert (IBP_UNIT_TYPE::IBP_UNIT_mmHg,qConverter.ibpUnitTypeToInt(IBP_UNIT_LABEL),range["LOW"]);
        range["HIGH"]=qConverter.unitPressureConvert (IBP_UNIT_TYPE::IBP_UNIT_mmHg,qConverter.ibpUnitTypeToInt(IBP_UNIT_LABEL),range["HIGH"]);
        break;
    case IBP_UNIT_cmH2O:
        range["LOW"]=qConverter.unitPressureConvert (IBP_UNIT_TYPE::IBP_UNIT_mmHg,qConverter.ibpUnitTypeToInt(IBP_UNIT_LABEL),range["LOW"]);
        range["HIGH"]=qConverter.unitPressureConvert (IBP_UNIT_TYPE::IBP_UNIT_mmHg,qConverter.ibpUnitTypeToInt(IBP_UNIT_LABEL),range["HIGH"]);
        break;
    }
    return range;
}

inline const QVariantList QConst::getIBPScaleList(QString IBP_LABEL_TYPE,QString IBP_UNIT_LABEL)
{
    std::string str = QString("%1_SCALE_LIST_%2").arg(IBP_LABEL_TYPE).arg(IBP_UNIT_LABEL).toStdString();
    return property (str.c_str()).toList ();
}





inline const QVariantMap QConst::getIBPCalibRange(QString IBP_UNIT_LABEL)
{
    std::string str = QString("IBP_CALIB_%1_HIGH").arg(IBP_UNIT_LABEL).toStdString();
    QVariantMap range;
    range["HIGH"]= property (str.c_str());
    str = QString("IBP_CALIB_%1_LOW").arg(IBP_UNIT_LABEL).toStdString();
    range["LOW"]= property (str.c_str());
    return range;
}



inline const QVariant QConst:: getPatientColor( int PATIENT_GENDER){
    QMap <int, QVariant> colors ;
    colors.insert (EnumPATIENT::PATIENT_GENDER::PATIENT_GENDER_FEMALE,property ("PATIENT_PINK_COLOR"));
    colors.insert (EnumPATIENT::PATIENT_GENDER::PATIENT_GENDER_MALE,property ("PATIENT_BLUE_COLOR"));
    colors.insert (EnumPATIENT::PATIENT_GENDER::PATIENT_GENDER_UNSPECIFIED,property ("PATIENT_DEFAULT_COLOR"));
    return colors[PATIENT_GENDER];
}


inline const QString QConst:: getPatientIcon( int PATIENT_GENDER,int PATIENT_CATEGORY){
    const QMap <QString, QString> PATIENT_ICONS{
        {"ManAdult", "man-adult"},
        {"ManMiddle", "man-middle"},
        {"ManYoung", "man-young"},
        {"ManOld", "man-old"},
        {"WomanAdult", "woman-adult"},
        {"WomanMiddle", "woman-middle"},
        {"WomanYoung", "woman-young"},
        {"WomanOld", "woman-old"},
        {"Baby", "baby"},
        {"Patient", "user"}
    };

    switch (PATIENT_CATEGORY) {

    case EnumPATIENT::PATIENT_MODE::PATIENT_MODE_ADULT:

        if (PATIENT_GENDER == EnumPATIENT::PATIENT_GENDER::PATIENT_GENDER_MALE) {
            return PATIENT_ICONS["ManAdult"];
        } else if (PATIENT_GENDER == EnumPATIENT::PATIENT_GENDER::PATIENT_GENDER_FEMALE) {
            return PATIENT_ICONS["WomanAdult"];
        }

    case EnumPATIENT::PATIENT_MODE::PATIENT_MODE_PEDIATRIC:
        if (PATIENT_GENDER == EnumPATIENT::PATIENT_GENDER::PATIENT_GENDER_MALE) {
            return PATIENT_ICONS["ManMiddle"];
        } else if (PATIENT_GENDER == EnumPATIENT::PATIENT_GENDER::PATIENT_GENDER_FEMALE) {
            return PATIENT_ICONS["WomanMiddle"];
        }


    case EnumPATIENT::PATIENT_MODE::PATIENT_MODE_NEONATE:
        if (PATIENT_GENDER == EnumPATIENT::PATIENT_GENDER::PATIENT_GENDER_MALE) {
            return PATIENT_ICONS["Baby"];
        } else if (PATIENT_GENDER == EnumPATIENT::PATIENT_GENDER::PATIENT_GENDER_FEMALE) {
            return PATIENT_ICONS["Baby"];
        }

    }
    return PATIENT_ICONS["Patient"];
}

inline const QVariantMap QConst::getNIBPAlarmRange(int PATIENT_CATEGORY)
{
    QVariantMap nibp;

    switch (PATIENT_CATEGORY) {
    case EnumPATIENT::PATIENT_MODE::PATIENT_MODE_PEDIATRIC:

        nibp["SYS_FROM"]=QConst::NIBP_ALARM_SYS_PED_FROM;
        nibp["SYS_TO"]= QConst::NIBP_ALARM_SYS_PED_TO;
        nibp["SYS_LOW"]= QConst::NIBP_ALARM_SYS_PED_LOW;
        nibp["SYS_HIGH"]= QConst::NIBP_ALARM_SYS_PED_HIGH;

        nibp["DIA_FROM"]=QConst::NIBP_ALARM_DIA_PED_FROM;
        nibp["DIA_TO"]= QConst::NIBP_ALARM_DIA_PED_TO;
        nibp["DIA_LOW"]= QConst::NIBP_ALARM_DIA_PED_LOW;
        nibp["DIA_HIGH"]= QConst::NIBP_ALARM_DIA_PED_HIGH;

        nibp["MAP_FROM"]=QConst::NIBP_ALARM_MAP_PED_FROM;
        nibp["MAP_TO"]= QConst::NIBP_ALARM_MAP_PED_TO;
        nibp["MAP_LOW"]= QConst::NIBP_ALARM_MAP_PED_LOW;
        nibp["MAP_HIGH"]= QConst::NIBP_ALARM_MAP_PED_HIGH;

        nibp["STEP"]= QConst::NIBP_ALARM_STEP;
        return nibp;

    case EnumPATIENT::PATIENT_MODE::PATIENT_MODE_NEONATE:

        nibp["SYS_FROM"]=QConst::NIBP_ALARM_SYS_NEO_FROM;
        nibp["SYS_TO"]= QConst::NIBP_ALARM_SYS_NEO_TO;
        nibp["SYS_LOW"]= QConst::NIBP_ALARM_SYS_NEO_LOW;
        nibp["SYS_HIGH"]= QConst::NIBP_ALARM_SYS_NEO_HIGH;

        nibp["DIA_FROM"]=QConst::NIBP_ALARM_DIA_NEO_FROM;
        nibp["DIA_TO"]= QConst::NIBP_ALARM_DIA_NEO_TO;
        nibp["DIA_LOW"]= QConst::NIBP_ALARM_DIA_NEO_LOW;
        nibp["DIA_HIGH"]= QConst::NIBP_ALARM_DIA_NEO_HIGH;

        nibp["MAP_FROM"]=QConst::NIBP_ALARM_MAP_NEO_FROM;
        nibp["MAP_TO"]= QConst::NIBP_ALARM_MAP_NEO_TO;
        nibp["MAP_LOW"]= QConst::NIBP_ALARM_MAP_NEO_LOW;
        nibp["MAP_HIGH"]= QConst::NIBP_ALARM_MAP_NEO_HIGH;

        nibp["STEP"]= QConst::NIBP_ALARM_STEP;
        return nibp;

    }

    nibp["SYS_FROM"]=QConst::NIBP_ALARM_SYS_ADULT_FROM;
    nibp["SYS_TO"]= QConst::NIBP_ALARM_SYS_ADULT_TO;
    nibp["SYS_LOW"]= QConst::NIBP_ALARM_SYS_ADULT_LOW;
    nibp["SYS_HIGH"]= QConst::NIBP_ALARM_SYS_ADULT_HIGH;
    nibp["DIA_FROM"]=QConst::NIBP_ALARM_DIA_ADULT_FROM;
    nibp["DIA_TO"]= QConst::NIBP_ALARM_DIA_ADULT_TO;
    nibp["DIA_LOW"]= QConst::NIBP_ALARM_DIA_ADULT_LOW;
    nibp["DIA_HIGH"]= QConst::NIBP_ALARM_DIA_ADULT_HIGH;
    nibp["MAP_FROM"]=QConst::NIBP_ALARM_MAP_ADULT_FROM;
    nibp["MAP_TO"]= QConst::NIBP_ALARM_MAP_ADULT_TO;
    nibp["MAP_LOW"]= QConst::NIBP_ALARM_MAP_ADULT_LOW;
    nibp["MAP_HIGH"]= QConst::NIBP_ALARM_MAP_ADULT_HIGH;
    nibp["STEP"]= QConst::NIBP_ALARM_STEP;
    return nibp;

}

inline const QVariantMap QConst::getIBPAlarmRange(int IBP_LABEL_TYPE,int PATIENT_CATEGORY)
{
    QVariantMap ibp;
    switch (IBP_LABEL_TYPE) {
    case EnumIBP::IBP_LABEL_TYPE:: IBP_LABEL_CVP ||  EnumIBP::IBP_LABEL_TYPE:: IBP_LABEL_LAP || EnumIBP::IBP_LABEL_TYPE:: IBP_LABEL_RAP || EnumIBP::IBP_LABEL_TYPE:: IBP_LABEL_ICP :
        ibp["MEAN_HIGH"]= property (QString("IBP_ALARM_%1_MEAN_HIGH").arg(qConverter.ibpLabelTypeToString (IBP_LABEL_TYPE)).toStdString().c_str());
    case EnumIBP::IBP_LABEL_TYPE:: IBP_LABEL_ICP :
        switch (PATIENT_CATEGORY) {
        case EnumPATIENT::PATIENT_MODE::PATIENT_MODE_ADULT:
            ibp["MEAN_HIGH"]= property (QString("IBP_ALARM_%1_ADULT_HIGH").arg(qConverter.ibpLabelTypeToString (IBP_LABEL_TYPE)).toStdString().c_str());
            break;
        case EnumPATIENT::PATIENT_MODE::PATIENT_MODE_PEDIATRIC:
            ibp["MEAN_HIGH"]= property (QString("IBP_ALARM_%1_PED_HIGH").arg(qConverter.ibpLabelTypeToString (IBP_LABEL_TYPE)).toStdString().c_str());
            break;
        case EnumPATIENT::PATIENT_MODE::PATIENT_MODE_NEONATE:
            ibp["MEAN_HIGH"]= property (QString("IBP_ALARM_%1_NEO_HIGH").arg(qConverter.ibpLabelTypeToString (IBP_LABEL_TYPE)).toStdString().c_str());
            break;
        }


        ibp["FROM"]= property (QString("IBP_ALARM_%1_FROM").arg(qConverter.ibpLabelTypeToString (IBP_LABEL_TYPE)).toStdString().c_str());
        ibp["TO"]= property (QString("IBP_ALARM_%1_TO").arg(qConverter.ibpLabelTypeToString (IBP_LABEL_TYPE)).toStdString().c_str());
        ibp["MEAN_LOW"]= property (QString("IBP_ALARM_%1_MEAN_LOW").arg(qConverter.ibpLabelTypeToString (IBP_LABEL_TYPE)).toStdString().c_str());
        ibp["STEP"]= property (QString("IBP_ALARM_%1_STEP").arg(qConverter.ibpLabelTypeToString (IBP_LABEL_TYPE)).toStdString().c_str());
        return ibp;
    }

    ibp["FROM"]= property (QString("IBP_ALARM_%1_FROM").arg(qConverter.ibpLabelTypeToString (IBP_LABEL_TYPE)).toStdString().c_str());
    ibp["TO"]= property (QString("IBP_ALARM_%1_TO").arg(qConverter.ibpLabelTypeToString (IBP_LABEL_TYPE)).toStdString().c_str());
    ibp["SYS_HIGH"]= property (QString("IBP_ALARM_%1_SYS_HIGH").arg(qConverter.ibpLabelTypeToString (IBP_LABEL_TYPE)).toStdString().c_str());
    ibp["SYS_LOW"]= property (QString("IBP_ALARM_%1_SYS_LOW").arg(qConverter.ibpLabelTypeToString (IBP_LABEL_TYPE)).toStdString().c_str());
    ibp["DIA_HIGH"]= property (QString("IBP_ALARM_%1_DIA_HIGH").arg(qConverter.ibpLabelTypeToString (IBP_LABEL_TYPE)).toStdString().c_str());
    ibp["DIA_LOW"]= property (QString("IBP_ALARM_%1_DIA_LOW").arg(qConverter.ibpLabelTypeToString (IBP_LABEL_TYPE)).toStdString().c_str());
    ibp["MEAN_HIGH"]= property (QString("IBP_ALARM_%1_MEAN_HIGH").arg(qConverter.ibpLabelTypeToString (IBP_LABEL_TYPE)).toStdString().c_str());
    ibp["MEAN_LOW"]= property (QString("IBP_ALARM_%1_MEAN_LOW").arg(qConverter.ibpLabelTypeToString (IBP_LABEL_TYPE)).toStdString().c_str());
    ibp["STEP"]= property (QString("IBP_ALARM_%1_STEP").arg(qConverter.ibpLabelTypeToString (IBP_LABEL_TYPE)).toStdString().c_str());

    return ibp;
}
//Q_GLOBAL_STATIC(QConst, globalState) // CREATE GLOBAL STATIC OBJECT FROM QOBJECT CLASS INFO: https://doc.qt.io/qt-5/qglobalstatic.html
#endif // QDEFAULTVALUE_H
