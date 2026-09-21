#ifndef NIBP_H
#define NIBP_H


#include <QObject>
#include <QTimer>
#include "rep_ipcGlobal_merged.h"

class Nibp : public QObject
{
    Q_OBJECT
public:
    explicit Nibp(QObject *parent = nullptr);

Q_SIGNALS:
    /* send to server. */
    void sendOutNibpData(RepNibpResult value);

public Q_SLOTS:
    /* receive from server. */
    void getNibpData(RepNibpResult value);
};

#endif // NIBP_H
