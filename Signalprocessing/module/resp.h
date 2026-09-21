#ifndef RESP_H
#define RESP_H

#include <QObject>
#include <QTimer>
#include "rep_ipcGlobal_merged.h"

class Resp : public QObject
{
    Q_OBJECT
public:
    explicit Resp(QObject *parent = nullptr);

Q_SIGNALS:
    /* send to server. */
    void sendOutRespData(RepRespResult  value);

public Q_SLOTS:
    /* receive from server. */
    void getRespData(RepRespResult  value);
};

#endif // RESP_H
