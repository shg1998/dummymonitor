#ifndef TEMP_H
#define TEMP_H

#include <QObject>
#include "DataSource/module/protocol/SMN/smn.h"
#include "rep_ipcGlobal_merged.h"

class Temp: public SMN
{
public:
    Temp();

Q_SIGNALS:
    /* send to server. */

public Q_SLOTS:
    /* receive from server. */
    void getTempResult(RepTempResult value);
    void getTempSettingData(RepTempSetting value);

private:
    CentralObject_TEMP _TEMP;
};

#endif // TEMP_H
