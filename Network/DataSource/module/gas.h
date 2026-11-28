#ifndef GAS_H
#define GAS_H

#include <QObject>
#include <QTimer>
#include "DataSource/module/protocol/SMN/smn.h"
#include "rep_ipcGlobal_merged.h"

// CO2 / gas module : EtCO2, FiCO2, AWRR and the CO2 waveform for the Central
class Gas: public SMN
{
    Q_OBJECT
public:
    explicit Gas(QObject *parent = nullptr);

Q_SIGNALS:
    /* send to server. */

public Q_SLOTS:
    /* receive from server. */
    void getGasResult(RepGasResult value);
    void getGasParamResult(RepGasParamResult value);
    void getGasSettingData(RepGasSetting value);

private:
    CentralObject_GAS _GAS;
};

#endif // GAS_H
