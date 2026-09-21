#pragma once

#include "Common/Vertex.h"
#include <QRectF>

class WaveTransform
{
public:

    enum class AmplitudeMode
    {
        Standard,    // مقیاس مطلق و کالیبره‌شده بر حسب mm -- برای ECG
        FitToRect    // اسکیل خودکار برای پر کردن ارتفاع rect -- برای بقیه‌ی سیگنال‌ها
    };

    void setViewportSize(int width, int height)
    {
        m_viewWidth  = width;
        m_viewHeight = height;
    }

    void setRect(const QRectF& rect)
    {
        m_rect = rect;

        updateFitAmplitude();
    }

    void setPixelPerMM(float pixelPerMM)
    {
        m_pixelPerMM = pixelPerMM > 0.0f ? pixelPerMM : 1.0f;
    }

    float pixelPerMM() const
    {
        return m_pixelPerMM;
    }

    void setCascadeLines(int lines)
    {
        m_cascadeLines = lines > 0 ? lines : 1;

        updateFitAmplitude();
    }

    int cascadeLines() const
    {
        return m_cascadeLines;
    }

    void setAmplitudeMode(AmplitudeMode mode)
    {
        m_amplitudeMode = mode;
    }

    AmplitudeMode amplitudeMode() const
    {
        return m_amplitudeMode;
    }

    Vertex map(int index,
               int count,
               float value) const;

    Vertex pixelToVertex(float xPixel, float yPixel) const;

    // مرز بالا و پایینِ ردیفی که این index در آن قرار دارد را
    // برمی‌گرداند -- مستقل از مقدار سیگنال. برای رسم نشانگرهایی
    // مثل تیرک پیس‌میکر که باید کل ارتفاع ردیف را بپوشانند.
    void columnBounds(int index, int count, float heightFraction, Vertex &top, Vertex &bottom) const;

    Vertex mapBaseline(int index, int count) const;//fill

    void calibrationTickBounds(
            int index, int count,
            float heightPixels,
            float yOffsetPixels,   // ← جدید: جابه‌جایی از baseline (مثبت = پایین‌تر)
            Vertex &top, Vertex &bottom) const;

    void calibrationTickBoundsAtPixel(
            const QPointF &pixelPos,
            float heightPixels,
            Vertex &top,
            Vertex &bottom) const;

private:
    // ─── مقیاس Y: بسته به amplitudeMode ────────────────────────
    // Standard   : مقیاس مطلق و کالیبره‌شده بر حسب mm (مستقل از
    //              rect) -- فقط برای ECG. اگر دامنه از rect بزرگ‌تر
    //              شود، باید توسط glScissor در drawChannel() قطع شود.
    // FitToRect  : مقدار از پیش محاسبه‌شده در updateFitAmplitude()
    //              (فقط هنگام تغییر rect/cascadeLines به‌روز می‌شود،
    //              نه هر فریم) -- برای RESP/SPO2/IBP و بقیه.
    static constexpr float kHalfScaleMM = 19.6f;

    // مقیاس fit-to-rect را از نو محاسبه می‌کند -- فقط از setRect()
    // و setCascadeLines() صدا زده می‌شود، نه هر فریم/هر ورتکس.
    void updateFitAmplitude()
    {
        int lines = m_cascadeLines > 0 ? m_cascadeLines : 1;
        float rowHeight = m_rect.height() / lines;

        // یه حاشیه‌ی کوچیک (۵٪ بالا + ۵٪ پایین) بین بیشینه‌ی مقیاس
        // سیگنال و لبه‌ی واقعی rect می‌ذاریم -- وگرنه مقادیر حدی
        // (مثلاً 0 خام که به لبه‌ی پایین map میشه) دقیقاً رو مرز
        // rect/viewport می‌افتن و ممکنه clip یا پنهان بشن.
        constexpr float kEdgeMarginFraction = 0.01f;
        float usableHeight = rowHeight * (1.0f - 2.0f * kEdgeMarginFraction);

        m_fitAmplitudePixels = usableHeight / 2.0f;
    }

    QRectF m_rect;

    int m_viewWidth  = 1920;
    int m_viewHeight = 1080;

    int m_cascadeLines = 1;

    float m_pixelPerMM = 8.0f;

    AmplitudeMode m_amplitudeMode = AmplitudeMode::FitToRect;

    // کش‌شده؛ فقط در updateFitAmplitude() (یعنی هنگام تغییر rect
    // یا cascadeLines) بازمحاسبه می‌شود.
    float m_fitAmplitudePixels = 1.0f;
};
