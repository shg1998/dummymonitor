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

public Q_SLOTS:
    /* receive from server. */
};

#endif // CO_H
