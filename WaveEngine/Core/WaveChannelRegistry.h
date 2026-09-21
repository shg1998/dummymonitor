#pragma once
#include <array>
#include <QTimer>
#include "wavechannel.h"

// این کلاس هیچ کانالی رو نمی‌سازه یا مالک نمیشه -- فقط یه اشاره‌گر
// (reference) به کانال‌هایی که یه‌جای دیگه (فعلاً WaveRenderer)
// مالکشونه، تا کلاس‌های دیگه (مثل WaveDataIngestor) بدون وابستگی
// مستقیم به WaveRenderer به همون کانال‌های واقعی دسترسی داشته باشن.
//
// چرا reference نه owner؟
// چون تو این مرحله از ریفکتور نمی‌خوایم صدها ارجاع به ecg/spo2/...
// تو کد فعلی WaveRenderer (draw/layout/settings) رو یهو عوض کنیم.
// این کلاس فقط یه پل امنه؛ بعداً وقتی WaveLayoutManager/
// WaveSettingsController هم اضافه شدن و WaveRenderer واقعاً لاغر
// شد، می‌تونه owner واقعی بشه.
class WaveChannelRegistry
{
public:
    WaveChannelRegistry(
            WaveChannel &ecg,
            WaveChannel &spo2,
            WaveChannel &resp,
            WaveChannel &ibp1,
            WaveChannel &ibp2,
            WaveChannel &gas,
            std::array<WaveChannel,12> &ecgFullScreen)
        : m_ecg(ecg), m_spo2(spo2), m_resp(resp),
          m_ibp1(ibp1), m_ibp2(ibp2), m_gas(gas),
          m_ecgFullScreen(ecgFullScreen)
    {}

    WaveChannel& ecg()  { return m_ecg; }
    WaveChannel& spo2() { return m_spo2; }
    WaveChannel& resp() { return m_resp; }
    WaveChannel& ibp1() { return m_ibp1; }
    WaveChannel& ibp2() { return m_ibp2; }
    WaveChannel& gas()  { return m_gas; }

    WaveChannel& ecgFullScreen(int lead) { return m_ecgFullScreen[lead]; }
    std::array<WaveChannel,12>& ecgFullScreenChannels() { return m_ecgFullScreen; }

    std::array<WaveChannel*,6> mainChannels()
    {
        return { &m_ecg, &m_spo2, &m_resp, &m_ibp1, &m_ibp2, &m_gas };
    }

    void resetAll()
    {
        if(m_resetPending)
            return;

        m_resetPending = true;

        QTimer::singleShot(0, [this]()
        {
           // qDebug()<<"resetAll";

            m_resetPending = false;

            for(auto *ch : mainChannels())
                ch->resetSignal();

            for(auto &lead : m_ecgFullScreen)
                lead.resetSignal();
        });

    }

private:
    WaveChannel &m_ecg;
    WaveChannel &m_spo2;
    WaveChannel &m_resp;
    WaveChannel &m_ibp1;
    WaveChannel &m_ibp2;
    WaveChannel &m_gas;
    std::array<WaveChannel,12> &m_ecgFullScreen;

    bool m_resetPending = false;
};
