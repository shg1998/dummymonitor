#ifndef RESP_H
#define RESP_H

#include <QObject>
#include "DataSource/module/protocol/SMN/smn.h"
#include "rep_ipcGlobal_merged.h"

class Resp : public SMN
{
    Q_OBJECT
public:
    explicit Resp(QObject *parent = nullptr);

Q_SIGNALS:
    /* send to server. */

public Q_SLOTS:
    /* receive from server. */
    void getRespResult(RepRespResult value);
    void getRespParamResult(RepRespParamResult value);
    void getRespSettingData(RepRespSetting value);

private:
    CentralObject_RESP _RESP;

};

#endif // RESP_H
