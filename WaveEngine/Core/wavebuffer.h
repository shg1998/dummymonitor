#pragma once

#include "Common/Vertex.h"
#include <array>
#include <algorithm>


class WaveBuffer
{
public:

    // ─── مشتق‌سازی MaxVertex ───────────────────────────────────
    // worst-case واقعی سیستم (سریع‌ترین کانال = ECG):
    //   بیشترین sampleRate کانال‌ها     : 400 Hz  (ECG)
    //   بیشترین rect.width() ممکن      : ~1410 px (باکس تمام‌عرض ECG)
    //   بیشترین sweepMM انتخابی کاربر   : 50 mm/s
    //   کمترین pixelPerMM قابل انتظار   : 4.0
    //   بیشترین cascadeLines            : 2
    //   idealPointsPerLine ≈ 2820   نیاز خام ≈ 5640   با ۵۰٪ حاشیه ≈ 8500
    //
    // این مقدار فقط سقف/ظرفیت واقعی حافظه‌ی هر کانال است. کانال‌های
    // کندتر (RESP/SPO2/IBP) هیچ‌وقت به این سقف نمی‌رسن، چون
    // WaveChannel::syncSweepGeometry() به‌ازای هر کانال، فقط به
    // اندازه‌ی واقعاً لازم (activeSize) از این ظرفیت استفاده می‌کند.
    static constexpr int MaxVertex = 8500;

    WaveBuffer();

    void clear();

    Vertex& currentVertex();

    Vertex& vertex(int index);

    void advanceCursor();

    int cursor() const;

    // ظرفیت *فعال* بافر (<= MaxVertex). این عدد است که برای
    // رسم/مپینگ به‌کار می‌ره، نه MaxVertex ثابت.
    int size() const;

    const Vertex* data() const;

    int validCount() const
    {
        return m_validCount;
    }

    void setActiveSize(int size);

    int activeSize() const
    {
        return m_activeSize;
    }

    // وضعیت خط‌چین هر ستون، جدا از بقیه -- تا فقط بخشی که بعد از
    // جدا شدن کابل/سنسور رسم شده خط‌چین بشه، نه کل سیگنال
    void setDashed(int index, bool dashed)
    {
        m_dashed[index] = dashed;
    }

    bool isDashed(int index) const
    {
        return m_dashed[index];
    }

private:

    std::array<Vertex, MaxVertex> m_vertices;

    std::array<bool, MaxVertex> m_dashed{};

    int m_cursor = 0;

    int m_validCount = 0;

    int m_activeSize = MaxVertex;
};
