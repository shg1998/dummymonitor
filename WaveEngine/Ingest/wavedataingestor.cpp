#include "wavedataingestor.h"


void WaveDataIngestor::pushEcgPacket(const RepEcgResult &packet)
{
    if(m_freezed)
        return;

    const auto &ecgSignals = packet.ecgSignal();
    int leadCount = std::min(static_cast<int>(ecgSignals.size()), 12);

    for(int lead = 0; lead < leadCount; ++lead)
    {
        const auto &samples = ecgSignals.at(lead);
        pushTimedSamples(m_registry.ecgFullScreen(lead), samples,
                          packet.timestamp(), m_paceDetectEnabled);
    }

    if(ecgSignals.size() > 1)
    {
        const auto &leadSamples = ecgSignals.at(m_leadEcg);
        pushTimedSamples(m_registry.ecg(), leadSamples,
                          packet.timestamp(), m_paceDetectEnabled);
    }

}

void WaveDataIngestor::pushSpo2Packet(const RepSpO2Result &packet)
{
    if(m_freezed)
        return;

    pushTimedSamples(m_registry.spo2(), packet.signalData(),
                      packet.timestamp(), false);
}

void WaveDataIngestor::pushRespPacket(const RepRespResult &packet)
{
    if(m_freezed)
        return;

    pushTimedSamples(m_registry.resp(), packet.respData(),
                      packet.timestamp(), false);
}

void WaveDataIngestor::pushIbp1Packet(const RepIbpSignalResult &packet)
{
    if(m_freezed)
        return;

    pushTimedSamples(
                m_registry.ibp1(),
                packet.ibpPressureData(),
                packet.timestamp(),
                false,
                true);
}

void WaveDataIngestor::pushIbp2Packet(const RepIbpSignalResult &packet)
{
    if(m_freezed)
        return;

    pushTimedSamples(
                m_registry.ibp2(),
                packet.ibpPressureData(),
                packet.timestamp(),
                false,
                true);
}

void WaveDataIngestor::pushGasPacket(const RepGasResult &packet)
{
    if(m_freezed)
        return;

    pushTimedSamples(m_registry.gas(), packet.Data(),
                      packet.timestamp(), false);
}
