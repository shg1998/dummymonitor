#ifndef GAS_H
#define GAS_H

#include <QObject>
#include <QTimer>
#include "rep_ipcGlobal_merged.h"

class Gas: public QObject
{
    Q_OBJECT
public:
    explicit Gas(QObject *parent = nullptr);

Q_SIGNALS:
    /* send to server. */

public Q_SLOTS:
    /* receive from server. */
};

#endif // GAS_H
