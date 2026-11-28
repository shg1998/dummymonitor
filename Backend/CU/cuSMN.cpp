#include "cu.h"
#include <QDebug>
#include <stdarg.h>


void Cu::getNetworkData(RepNetworkResult value)
{
    srcIpcUi.setNetworkResult (value);
}

// A command of the Central (for example "start NIBP") is executed by the UI, exactly like the key of the user
void Cu::getNetworkRemoteCommand(RepRemoteCommand value)
{
    srcIpcUi.setRemoteCommand(value);
}
