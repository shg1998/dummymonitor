#include "gas.h"
#include <enumeration/egas.h>
#include "types.h"

Gas::Gas(QObject *parent) : QObject(parent)
{
    //Signal.reserve (401);
}
void Gas::getGasData(RepGas value)
{
    GasRawSignal=value;
    Q_EMIT sendOutGasData(mainGASsignal());
}

void Gas::getGasParamData(RepGasParamResult value)
{
    GasParamResult=value;
    Q_EMIT sendOutGasParamData (mainGASparam());
}
void Gas::getGasSettingData(RepGasSetting value)
{
    GasSetting=value;
}


RepGasResult Gas::mainGASsignal()
{
    if(GasRawSignal.co2Data().size ()>0)
    {
        newSample       = GasRawSignal.co2Data().at(0);                 // %V
    }

    if(GasSetting.co2Unit ()==GAS_CO2_UNIT_mmHg)
    {
        newSample   = (newSample/100)*atmpressure_kPa*7.501 ;       // convert to mmHg
    }
    else if(GasSetting.co2Unit ()==GAS_CO2_UNIT_KPa)
    {
        newSample   = (newSample/100)*atmpressure_kPa;              // convert to kPa
    }

    if(GasSetting.co2Unit ()==GAS_CO2_UNIT_V)
    {
        switch(GasSetting.scale ())
        {
        case GAS_SCALE_V_Auto:
            if(etCo2<=6)
            {
                scaleValue = 6;
            }
            else if(etCo2<=10)
            {
                scaleValue = 10;
            }
            else
            {
                scaleValue = 20;
            }
            break;
        case GAS_SCALE_V_6:
            scaleValue = 6;
            break;
        case GAS_SCALE_V_10:
            scaleValue = 10;
            break;
        case GAS_SCALE_V_20:
            scaleValue = 20;
            break;
        default:
            scaleValue = 10;
            break;
        }
    }
    else if(GasSetting.co2Unit ()==GAS_CO2_UNIT_mmHg)
    {
        switch(GasSetting.scale ())
        {
        case GAS_SCALE_mmHg_Auto:
            if(etCo2<=50)
            {
                scaleValue = 50;
            }
            else if(etCo2<=100)
            {
                scaleValue = 100;
            }
            else
            {
                scaleValue = 200;
            }
            break;
        case GAS_SCALE_mmHg_50:
            scaleValue = 50;
            break;
        case GAS_SCALE_mmHg_100:
            scaleValue = 100;
            break;
        case GAS_SCALE_mmHg_200:
            scaleValue = 200;
            break;
        default:
            scaleValue = 100;
            break;
        }
    }
    else if(GasSetting.co2Unit ()==GAS_CO2_UNIT_KPa)
    {
        switch(GasSetting.scale ())
        {
        case GAS_SCALE_KPa_Auto:
            if(etCo2<=6)
            {
                scaleValue = 6;
            }
            else if(etCo2<=10)
            {
                scaleValue = 10;
            }
            else
            {
                scaleValue = 20;
            }
            break;
        case GAS_SCALE_KPa_6:
            scaleValue = 6;
            break;
        case GAS_SCALE_KPa_10:
            scaleValue = 10;
            break;
        case GAS_SCALE_KPa_20:
            scaleValue = 20;
            break;
        default:
            scaleValue = 10;
            break;
        }
    }
    else
    {
        newSample = 0 ; //Solid line in case of invalid input
    }


    GasResult.setAutoscale (static_cast<int>(scaleValue));
    newSample = newSample*255/scaleValue;

    if(newSample>255)
    {
        newSample = 255;
    }

    float upSampleStep = (newSample-previousSample)/20;

    QVector<Gas_DATA_TYPE> data;

    for(int i=0;i<20;i++)
    {
        Gas_DATA_TYPE temp = round(previousSample+i*upSampleStep);
        data.append (temp);
        //qDebug()<<temp;
    }

    previousSample = newSample;

    GasResult.setData (data);

    GasResult.setTimestamp (GasRawSignal.timestamp ());
    return GasResult;
}


RepGasParamResult Gas::mainGASparam()       //TODO don't send converted values to UI, Database should always save %V data, not mmHg or Kpa
{
    if(GasSetting.co2Unit ()==GAS_CO2_UNIT_mmHg)
    {
        if(GasParamResult.expvals_co2 ()!=255)
            GasParamResult.setExpvals_co2 (round((GasParamResult.expvals_co2 ()/100)*atmpressure_kPa*7.501));

        if(GasParamResult.inspvals_co2 ()!=255)
            GasParamResult.setInspvals_co2 (round((GasParamResult.inspvals_co2 ()/100)*atmpressure_kPa*7.501));
    }
    else if(GasSetting.co2Unit ()==GAS_CO2_UNIT_KPa)
    {
        if(GasParamResult.expvals_co2 ()!=255)
            GasParamResult.setExpvals_co2 ((GasParamResult.expvals_co2 ()/100)*atmpressure_kPa);

        if(GasParamResult.inspvals_co2 ()!=255)
            GasParamResult.setInspvals_co2 ((GasParamResult.inspvals_co2 ()/100)*atmpressure_kPa);
    }

    atmpressure_kPa = GasParamResult.atmpressure ();
    etCo2           = GasParamResult.expvals_co2 ();

    //GasParamResult.setTimestamp (GasParamResult.timestamp ());
    return GasParamResult;
}
