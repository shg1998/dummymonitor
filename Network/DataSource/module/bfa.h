#ifndef BFA_H
#define BFA_H

#include <QObject>
#include <QTimer>
#include "rep_ipcGlobal_merged.h"

class Bfa: public QObject
{
    Q_OBJECT
public:
    explicit Bfa(QObject *parent = nullptr);

Q_SIGNALS:
    /* send to server. */

public Q_SLOTS:
    /* receive from server. */
};

#endif // BFA_H
