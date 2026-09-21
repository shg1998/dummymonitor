#ifndef CO_H
#define CO_H

#include <QObject>
#include <QTimer>
#include "rep_ipcGlobal_merged.h"

class Co: public QObject
{
    Q_OBJECT
public:
    Co(QObject *parent = nullptr);

Q_SIGNALS:
    /* send to server. */
    void sendOutCOData(RepCo value);

public Q_SLOTS:
    /* receive from server. */
    void getCOData(RepCo value);
};

#endif // CO_H
