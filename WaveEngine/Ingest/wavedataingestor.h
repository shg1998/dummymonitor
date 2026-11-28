#pragma once
#include "Core/WaveChannelRegistry.h"
#include <algorithm>
#include "rep_ipcGlobal_merged.h"

// تنها مسئولیتش: گرفتن پکت‌های خام (RepEcgResult و مشابه) و
// تبدیلشون به TimedSample داخل بافر کانال مربوطه. هیچ‌چیزی درباره‌ی
// GL/رسم/layout/تنظیمات کاربر اینجا نیست.
class WaveDataIngestor
{
public:
    explicit WaveDataIngestor(WaveChannelRegistry &registry)
        : m_registry(registry) {}

    void setFreezed(bool freezed) { m_freezed = freezed; }
    bool isFreezed() const { return m_freezed; }

    void setSelectedEcgLead(int lead) { m_leadEcg = lead; }
    void setPaceDetectEnabled(bool enabled) { m_paceDetectEnabled = enabled; }

    void pushEcgPacket(const RepEcgResult &packet);
    void pushSpo2Packet(const RepSpO2Result &packet);
    void pushRespPacket(const RepRespResult &packet);
    void pushIbp1Packet(const RepIbpSignalResult &packet);
    void pushIbp2Packet(const RepIbpSignalResult &packet);
    void pushGasPacket(const RepGasResult &packet);

private:
    template<typename Container>
    void pushTimedSamples(
            WaveChannel &channel,
            const Container &samples,
            qint64 packetTimestampMs,
            bool paceDetectEnabled,
            bool pressureData = false)
    {
        int n = int(samples.size());

        if(n == 0)
            return;

        double sampleIntervalMs = 1000.0 / channel.sweep().sampleRate();

        for(int i = 0; i < n; ++i)
        {
            int fromEnd = n - 1 - i;

            qint64 ts =
                    packetTimestampMs
                    - qint64(fromEnd * sampleIntervalMs);

            if(pressureData)
                channel.pushPressureSample(samples[i], ts);
            else
                channel.pushPaceAwareSample(samples[i], paceDetectEnabled, ts);
        }
    }

    WaveChannelRegistry &m_registry;

    bool m_freezed = false;
    int  m_leadEcg = 0;
    bool m_paceDetectEnabled = false;
};
