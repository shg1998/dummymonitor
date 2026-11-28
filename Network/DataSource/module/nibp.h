#ifndef NIBP_H
#define NIBP_H


#include <QObject>
#include "DataSource/module/protocol/SMN/smn.h"
#include "rep_ipcGlobal_merged.h"

class Nibp : public SMN
{
    Q_OBJECT
public:
    explicit Nibp(QObject *parent = nullptr);

Q_SIGNALS:
    /* send to server. */

public Q_SLOTS:
    /* receive from server. */
    void getNibpResult(RepNibpResult value);
    void getNibpSettingData(RepNibpSetting value);
    void getNibpRtcpResult(RepNibpRtcpResult value);

private:
    CentralObject_NIBP _NIBP;

};

#endif // NIBP_H
