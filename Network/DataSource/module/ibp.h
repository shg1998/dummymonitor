#ifndef IBP_H
#define IBP_H

#include <QObject>
#include "DataSource/module/protocol/SMN/smn.h"
#include "rep_ipcGlobal_merged.h"



class Ibp : public SMN
{
    Q_OBJECT
public:
    explicit Ibp(QObject *parent = nullptr);

Q_SIGNALS:
    /* send to server. */

public Q_SLOTS:
    /* receive from server. */
    void getIBP1Result (RepIbpParamResult value);
    void getIBP2Result (RepIbpParamResult value);
    void getIBP3Result (RepIbpParamResult value);
    void getIBP4Result (RepIbpParamResult value);

    void getIBP1SettingData(RepIbpSetting value);
    void getIBP2SettingData(RepIbpSetting value);
    void getIBP3SettingData(RepIbpSetting value);
    void getIBP4SettingData(RepIbpSetting value);

    void getIBP1Signal(RepIbpSignalResult value);
    void getIBP2Signal(RepIbpSignalResult value);
    void getIBP3Signal(RepIbpSignalResult value);
    void getIBP4Signal(RepIbpSignalResult value);

private:
    CentralObject_IBP _IBP1;
    CentralObject_IBP _IBP2;
    CentralObject_IBP _IBP3;
    CentralObject_IBP _IBP4;

};

#endif // IBP_H
