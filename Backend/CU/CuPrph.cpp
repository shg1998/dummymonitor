#include "cu.h"

void Cu::getPrph(RepPrph value)
{
   // qDebug()<<"battery: "<<value.batteryValue();

    srcIpcUi.setPrphData(value);
}
