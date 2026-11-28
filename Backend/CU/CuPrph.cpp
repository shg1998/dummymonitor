#include "cu.h"

void Cu::getPrph(RepPrph value)
{
   // qDebug()<<"battery: "<<value.batteryValue();

    srcIpcUi.setPrphData(value);
    srcIpcAlarm.setPrphData(value);     // low battery alarm
}
void Cu::publishHeartBeat(qint64 timestamp, int source)
{
    RepHeartBeat heartBeat;
    heartBeat.setTimestamp(timestamp);
    heartBeat.setCounter(++m_heartBeatCounter);
    heartBeat.setSource(source);

//    qInfo() << "[CU][BEAT_CANDIDATE]"
//            << "source=" << source
//            << "timestamp=" << timestamp
//            << "counter=" << m_heartBeatCounter;

    srcIpcPrph.setHeartBeat(heartBeat);
    srcIpcUi.setHeartBeat(heartBeat);
}
