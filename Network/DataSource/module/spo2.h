#ifndef SPO2_H
#define SPO2_H

#include <QObject>
#include "DataSource/module/protocol/SMN/smn.h"
#include "rep_ipcGlobal_merged.h"

class Spo2: public SMN
{
    Q_OBJECT
public:
    explicit Spo2(QObject *parent = nullptr);

Q_SIGNALS:
    /* send to server. */


public Q_SLOTS:
    /* receive from server. */
    void getSpo2Result(RepSpO2Result value);
    void getSpo2ResultParam(RepSpO2ParamResult value);
    void getSpo2SettingData(RepSpo2Setting value);

private slots:

private:
    CentralObject_SPO2 _SPO2;


};

#endif // SPO2_H
