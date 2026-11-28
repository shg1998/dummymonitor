#ifndef IBP_H
#define IBP_H

#include <QObject>
#include <QTimer>
#include "rep_ipcGlobal_merged.h"
#include "enumeration/eibp.h"

#include "../Algorithms/IBP/IBP_Anal.h"


class Ibp : public QObject
{
    Q_OBJECT
public:
    explicit Ibp(QObject *parent = nullptr);

private:

    // Class Objects
    Ibp_Analysis    alvandIbp1;
    Ibp_Analysis    alvandIbp2;
    Ibp_Analysis    alvandIbp3;
    Ibp_Analysis    alvandIbp4;


    // Functions
    void            mainIBP(Ibp_Analysis& Analysis_Ibp);
    void            ibpInitSetting(Ibp_Analysis& Analysis_Ibp);
    void            ibpExtractSetting(Ibp_Analysis& Analysis_Ibp);
    void            ibpExecuteAlg(Ibp_Analysis& Analysis_Ibp);
    void            ibpCollectResult(Ibp_Analysis& Analysis_Ibp);

    QFile               fileScaledIBP ;
Q_SIGNALS:
    /* send to server. */
    void sendOutIBP1SignalData(RepIbpSignalResult value);
    void sendOutIBP2SignalData(RepIbpSignalResult value);
    void sendOutIBP3SignalData(RepIbpSignalResult value);
    void sendOutIBP4SignalData(RepIbpSignalResult value);

    void sendOutIBP1ParamData(RepIbpParamResult value);
    void sendOutIBP2ParamData(RepIbpParamResult value);
    void sendOutIBP3ParamData(RepIbpParamResult value);
    void sendOutIBP4ParamData(RepIbpParamResult value);

public Q_SLOTS:
    /* receive from server. */
    void getPatientSettingData(RepPatientSetting value);
    void getIDeviceSettingData(RepDeviceSetting value);
    void getIBP1Data(RepIbp value1);
    void getIBP2Data(RepIbp value2);
    void getIBP3Data(RepIbp value3);
    void getIBP4Data(RepIbp value4);
    void getIBP1SettingData(RepIbpSetting value);
    void getIBP2SettingData(RepIbpSetting value);
    void getIBP3SettingData(RepIbpSetting value);
    void getIBP4SettingData(RepIbpSetting value);






};

#endif // IBP_H
