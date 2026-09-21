#pragma once

class SweepController
{
public:

    void setSampleRate(float sampleRate)
    {
        m_sampleRate = sampleRate;
        calculate();
    }

    void setSweepMM(float sweep)
    {
        m_sweepMM = sweep;
        calculate();
    }

    void setPixelPerMM(float pixelPerMM)
    {
        m_pixelPerMM = pixelPerMM;
        calculate();
    }

    // چند پیکسل واقعی صفحه، معادل یک ورتکس بافر است.
    // (rect.width() / pointsPerLine) — باید هر بار که هندسه‌ی
    // کانال (rect/cascadeLines/sampleRate/sweepMM) عوض شد، از نو
    // محاسبه و ست شود؛ این کار را WaveChannel::syncSweepGeometry()
    // هر فریم انجام می‌دهد.
    void setPixelsPerVertex(float pixelsPerVertex)
    {
        m_pixelsPerVertex =
                pixelsPerVertex > 0.0f ? pixelsPerVertex : 1.0f;
    }

    // پیکسل واقعی صفحه به‌ازای هر نمونه‌ی ورودی؛ این مقدار فقط
    // به sweepMM/pixelPerMM/sampleRate بستگی دارد، نه به هندسه‌ی
    // بافر. برای محاسبه‌ی تعداد نقاط لازم در هر ردیف استفاده می‌شود.
    float pixelPerSample() const
    {
        return m_pixelPerSample;
    }

    bool advanceCursor()
    {
        m_pixelAccumulator += m_pixelPerSample;

        if(m_pixelAccumulator >= m_pixelsPerVertex)
        {
            m_pixelAccumulator -= m_pixelsPerVertex;
            return true;
        }

        return false;
    }

    float sampleRate() const
    {
        return m_sampleRate;
    }


    void calculate()
    {
        if(m_sampleRate <= 0)
            return;

        float pixelPerSecond =
                m_sweepMM * m_pixelPerMM;

        m_pixelPerSample =
                pixelPerSecond / m_sampleRate;

        m_pixelsPerSecond = pixelPerSecond;
    }

    float pixelsPerSecond() const
       {
           return m_pixelsPerSecond;
       }

       // از قبل private بود، الان باید public بشه تا از بیرون
       // (WaveChannel) قابل خوندن باشه:
       float pixelsPerVertex() const
       {
           return m_pixelsPerVertex;
       }





private:

    float m_pixelsPerSecond = 0.0f;

float m_sampleRate = 400.0f;


    float m_sweepMM = 25.0f;

    float m_pixelPerMM = 8.0f;

    float m_pixelPerSample = 0.5f;

    float m_pixelAccumulator = 0.0f;

    float m_pixelsPerVertex = 1.0f;
};
