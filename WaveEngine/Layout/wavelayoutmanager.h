#pragma once
#include "Core/WaveChannelRegistry.h"
#include "Settings/wavesettingscontroller.h"

// تنها مسئولیتش: تبدیل RepLayout (صفحه‌ی فعلی) به rect/visibility/
// موقعیت متن هر کانال. هیچ‌چیزی درباره‌ی GL/رسم/ورود داده/تنظیمات
// sweep-gain-label اینجا نیست -- فقط "این صفحه یعنی این‌ها کجا
// باشن و کدوم‌ها دیده بشن".
class WaveLayoutManager
{
public:
    WaveLayoutManager(WaveChannelRegistry &registry, WaveSettingsController &settings)
        : m_registry(registry), m_settings(settings) {}

    void setLayout(const RepLayout &layout);
    void updateLayout();

    const RepLayout& layout() const { return m_layout; }

private:

    void performUpdateLayout();
    std::unique_ptr<QTimer> m_updateLayoutTimer;

    void setEcgCascadeLines(int lines);
    void setSpo2CascadeLines(int lines);
    void setRespCascadeLines(int lines);
    void setIbp1CascadeLines(int lines);
    void setIbp2CascadeLines(int lines);

    WaveChannelRegistry &m_registry;
    WaveSettingsController &m_settings;

    RepLayout m_layout;
};
