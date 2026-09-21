#ifndef ERT_H
#define ERT_H

#include <QObject>
#include <QTimer>
#include "rep_ipcGlobal_merged.h"

class Ert : public QObject
{
    Q_OBJECT
public:
    explicit Ert(QObject *parent = nullptr);

Q_SIGNALS:
    /* send to server. */

public Q_SLOTS:
    /* receive from server. */
};

#endif // ERT_H
