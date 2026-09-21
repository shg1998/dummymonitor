#ifndef GAS_H
#define GAS_H

#include <QObject>
#include <QTimer>
#include "enumeration/egas.h"
#include "rep_ipcGlobal_merged.h"

using namespace EnumGAS;

class Gas: public QObject
{
    Q_OBJECT
public:
    explicit Gas(QObject *parent = nullptr);

Q_SIGNALS:
    /* send to server. */
    void sendOutGasData(RepGasResult value);
    void sendOutGasParamData(RepGasParamResult value);

public Q_SLOTS:
    /* receive from server. */
    void getGasData(RepGas value);
    void getGasParamData(RepGasParamResult value);
    void getGasSettingData(RepGasSetting value);


private:
    RepGas              GasRawSignal;
    RepGasResult        GasResult;
    RepGasSetting       GasSetting;
    RepGasParamResult   GasParamResult;


    float newSample         = 0;
    float previousSample    = 0;
    float atmpressure_kPa   = 101.3;
    float scaleValue        = 0;

    float etCo2             = 0;



    RepGasResult        mainGASsignal();
    RepGasParamResult   mainGASparam();
};

#endif // GAS_H
