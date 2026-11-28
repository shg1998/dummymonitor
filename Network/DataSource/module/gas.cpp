#include "gas.h"

Gas::Gas(QObject *parent) : SMN(parent)
{

}

void Gas::getGasSettingData(RepGasSetting value)
{
    _GAS.active = value.isModuleActive();
    _GAS.unit = value.co2Unit();            // GAS_CO2_UNIT : 0 %V, 1 mmHg, 2 kPa
    _GAS.apnea = value.apneaDelay();
    getSMN_GAS(_GAS);
}

// waveform : 20 samples (0..255, already scaled by the signal processing) every 50 ms = 400 samples/s
void Gas::getGasResult(RepGasResult value)
{
    if (value.Data().isEmpty())
        return;

    _GAS.Signal = value.Data();
    _GAS.scale = value.autoscale();
    getSMN_GAS(_GAS);
    _GAS.Signal.clear();
}

// parameters are already converted to the unit of the setting by the signal processing, 255 = invalid
void Gas::getGasParamResult(RepGasParamResult value)
{
    _GAS.etco2 = value.expvals_co2();
    _GAS.fico2 = value.inspvals_co2();
    _GAS.awrr = value.respiratoryrate();
    _GAS.connected = value.isConnected();
    _GAS.Signal.clear();
    getSMN_GAS(_GAS);
}
