#ifndef ECG_H
#define ECG_H

#include <QObject>
#include <DataSource/module/protocol/SMN/smn.h>
#include "rep_ipcGlobal_merged.h"

using namespace EnumECG;

class Ecg : public SMN
{
Q_OBJECT
public:
    explicit Ecg(QObject *parent = 0);

Q_SIGNALS:
    /* send to server. */

public Q_SLOTS:
    /* receive from server. */
    void getEcgResult(RepEcgResult value);
    void getEcgResultParam(RepEcgParamResult value);
    void getECGSettingData(RepEcgSetting value);

private Q_SLOTS:

private:
     CentralObject_ECG _ECG;
};

#endif // ECG_H
