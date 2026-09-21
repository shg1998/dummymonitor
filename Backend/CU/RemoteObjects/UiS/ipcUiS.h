#ifndef IPCUIS_H
#define IPCUIS_H

#include "rep_ipcUiS_source.h"
#include "types.h"

class IpcUiS: public IpcUiSSimpleSource
{
    Q_OBJECT

public:
    IpcUiS(QObject *parent = nullptr);
    ~IpcUiS();

    /* Data received from UIS */

Q_SIGNALS:
    /* send, data received from UIS to CU*/


};

#endif // IPCUIS_H
