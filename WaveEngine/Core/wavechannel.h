#pragma once

#include <QRectF>
#include <algorithm>
#include <deque>

#include "Render/ReleaseTuning.h"
#include "SampleFifo.h"
#include "SharedClock.h"
#include "SweepController.h"
#include "Common/TimedSample.h"
#include "qcolor.h"
#include "qopenglbuffer.h"
#include "wavebuffer.h"
#include "wavetimeline.h"
#include "wavetransform.h"

struct ChannelText
{
    QString text;

    // QPointF offset;

    QPointF position;

    QColor color = Qt::white;

    int size = 32;

    bool visible = true;
};
class WaveChannel
{
public:

    QOpenGLBuffer& vbo()
    {
        return m_vbo;
    }

    QOpenGLBuffer& referenceVbo()
    {
        return m_referenceVbo;
    }

    std::vector<Vertex>& referenceVertices()
    {
        return m_referenceVertices;
    }


    void setRect(const QRectF& rect)
    {
        m_rect = rect;

        m_transform.setRect(rect);

        buildReference();

        syncSweepGeometry();
    }

    const QRectF& rect() const
    {
        return m_rect;
    }

    void setSampleRate(float sampleRate)
    {
        m_sweep.setSampleRate(sampleRate);
        m_timeline.setSampleRate(sampleRate);

        syncSweepGeometry();
    }

    void setPixelPerMM(float mm)
    {
        // برای محور X (سرعت sweep، بدون تغییر نسبت به قبل)
        m_sweep.setPixelPerMM(mm);

        // برای محور Y (دامنه‌ی سیگنال، تازه اضافه شد)
        m_transform.setPixelPerMM(mm);
    }

    void setVisible(bool value)
    {
        m_visible = value;
    }

    bool isVisible() const
    {
        return m_visible;
    }

    WaveBuffer& buffer()
    {
        return m_buffer;
    }

    WaveTimeline& timeline()
    {
        return m_timeline;
    }

    SampleFifo<TimedSample,8192>& samples()   // به‌جای SampleFifo<quint8,8192>&
    {
        return m_samples;
    }
    WaveTransform& transform()
    {
        return m_transform;
    }

    void setCascadeLines(int lines)
    {
        m_cascadeLines = lines > 0 ? lines : 1;

        m_transform.setCascadeLines(m_cascadeLines);

        syncSweepGeometry();
    }

    int cascadeLines() const
    {
        return m_cascadeLines;
    }

    // لحظه‌ی تغییر وضعیت (جدا/وصل شدن) با ساعت مشترک ثبت می‌شه تا فقط
    // نمونه‌هایی که بعد از اون لحظه گرفته شدن خط‌چین (یا دوباره پیوسته) بشن،
    // نه کل سطری که قبلاً رسم شده. (نمونه‌ها با renderDelayMs تأخیر رسم می‌شن)
    void setDashed(bool dashed)
    {
        if(dashed == m_dashed)
            return;

        m_dashed = dashed;

        m_dashTransitions.push_back({SharedClockNowMs(), dashed});

        // اگه نمونه‌ای نمیاد که مصرفشون کنه، بی‌نهایت جمع نشن
        while(m_dashTransitions.size() > 64)
        {
            m_renderDashed = m_dashTransitions.front().dashed;
            m_dashTransitions.pop_front();
        }
    }

    bool isDashed() const
    {
        return m_dashed;
    }

    // وضعیت خط‌چین برای نمونه‌ای با این timestamp؛ نمونه‌ها به ترتیب
    // زمانی release می‌شن، پس تغییرهای گذشته همین‌جا مصرف می‌شن
    bool dashedAt(qint64 timestampMs)
    {
        while(!m_dashTransitions.empty() &&
              m_dashTransitions.front().timestampMs <= timestampMs)
        {
            m_renderDashed = m_dashTransitions.front().dashed;
            m_dashTransitions.pop_front();
        }

        return m_renderDashed;
    }

    void markReleased(qint64 nowMs)
    {
        m_lastReleaseMs = nowMs;
    }

    qint64 lastReleaseMs() const
    {
        return m_lastReleaseMs;
    }

    void setCursorGapPixels(float pixels)
    {
        m_cursorGapPixels = std::max(0.0f, pixels);
    }

    float cursorGapPixels() const
    {
        return m_cursorGapPixels;
    }

    void setCursorLeadPixels(float pixels)
    {
        m_cursorLeadPixels = std::max(0.0f, pixels);
    }

    float cursorLeadPixels() const
    {
        return m_cursorLeadPixels;
    }

    SweepController& sweep()
    {
        return m_sweep;
    }

    void setColor(const QColor &color)
    {
        m_color = color;
    }

    const QColor& color() const
    {
        return m_color;
    }

    void setReferenceLines(bool value, bool centerLineVisible = true)
    {
        m_showReferenceLines = value;

        m_referenceCenterLine = centerLineVisible;

        buildReference();
    }

    bool referenceLines() const
    {
        return m_showReferenceLines;
    }

    bool referenceCenterLineVisible() const
    {
        return m_referenceCenterLine;
    }

    void setAbsoluteScale(bool enabled)
    {
        m_transform.setAmplitudeMode(
                    enabled ?
                        WaveTransform::AmplitudeMode::Standard :
                        WaveTransform::AmplitudeMode::FitToRect);
    }

    bool absoluteScale() const
    {
        return m_transform.amplitudeMode() ==
                WaveTransform::AmplitudeMode::Standard;
    }


    ChannelText t_title;

    ChannelText t_lead;

    ChannelText t_gain;

    ChannelText t_sweep;

    ChannelText t_filter;

    ChannelText t_mv;

    ChannelText t_sensivity;

    ChannelText t_highScale;

    ChannelText t_midScale;

    ChannelText t_lowScale;

    void buildReference();

    // تعداد نقاط لازم برای این کانالِ خاص را، بر اساس sampleRate و
    // sweepMM *خودش*، از نو محاسبه می‌کند — نه یه عدد ثابت مشترک.
    // باید هر فریم صدا زده بشه (WaveRenderer::updateChannel این کار
    // را می‌کند) تا هر تغییری در sweep/rect/cascade فوراً منعکس بشه.
    void syncSweepGeometry()
    {
        int lines = m_cascadeLines > 0 ? m_cascadeLines : 1;

        float pixelPerSample = m_sweep.pixelPerSample();

        int idealPointsPerLine = 2;

        if(pixelPerSample > 0.0f && m_rect.width() > 0.0f)
        {
            idealPointsPerLine = int(m_rect.width() / pixelPerSample + 0.5f);
        }

        int maxPointsPerLine = WaveBuffer::MaxVertex / lines;

        int pointsPerLine =
                std::clamp(idealPointsPerLine, 2, maxPointsPerLine);

        int newActiveSize = pointsPerLine * lines;

        if(newActiveSize != m_buffer.activeSize())
        {
            m_buffer.setActiveSize(newActiveSize);   // خودش buffer رو clear می‌کنه

            clearPaceMarkers();   // خط جدید -- ایندکس‌های قدیمی دیگه معتبر نیستن

            clearFreezeMarkers();

            resetColumnTimestamp();
        }

        float pixelsPerVertex =
                pointsPerLine > 0 ?
                    float(m_rect.width()) / float(pointsPerLine) : 1.0f;

        m_sweep.setPixelsPerVertex(pixelsPerVertex);
    }


    void addPaceMarker(int index)
    {
        if(!m_paceMarkerIndices.contains(index))
            m_paceMarkerIndices.push_back(index);
    }

    void removePaceMarker(int index)
    {
        m_paceMarkerIndices.removeAll(index);
    }

    const QVector<int>& paceMarkers() const
    {
        return m_paceMarkerIndices;
    }

    QOpenGLBuffer& paceVbo()
    {
        return m_paceVbo;
    }

    std::vector<Vertex>& paceVertices()
    {
        return m_paceVertices;
    }

    std::vector<Vertex>& calibrationVertices()
    {
        return m_calibrationVertices;
    }

    QOpenGLBuffer& calibrationVbo()
    {
        return m_calibrationVbo;
    }

    void rebuildPaceVertices()
    {
        m_paceVertices.clear();

        if(m_paceMarkerIndices.isEmpty())
            return;

        int count = m_buffer.size();

        int lines = m_cascadeLines > 0 ? m_cascadeLines : 1;

        int pointsPerLine = count / lines;

        if(pointsPerLine < 2)
            pointsPerLine = count;

        float pixelsPerSample =
                pointsPerLine > 0 ?
                    float(m_rect.width()) / float(pointsPerLine) : 1.0f;

        int gapSamples = 0;
        int leadSamples = 0;

        if(pixelsPerSample > 0.0f)
        {
            gapSamples  = int(m_cursorGapPixels  / pixelsPerSample + 0.5f);
            leadSamples = int(m_cursorLeadPixels / pixelsPerSample + 0.5f);
        }

        int cursor = m_buffer.cursor();

        for(int index : m_paceMarkerIndices)
        {
            // فاصله‌ی این ایندکس تا cursor، با در نظر گرفتن wrap دایره‌ای بافر
            int diff = index - cursor;

            if(diff > count / 2)
                diff -= count;

            if(diff < -count / 2)
                diff += count;

            // اگه داخل ناحیه‌ی مخفیِ پشت/جلوی cursor هست، این فریم رسمش نکن
            // (هنوز مستقر نشده -- فریم بعد که cursor جلوتر رفت رسم می‌شه)
            bool inHiddenZone =
                    (diff >= -gapSamples && diff <= leadSamples);

            if(inHiddenZone)
                continue;

            Vertex top, bottom;

            m_transform.columnBounds(
                        index, count,
                        m_paceMarkerHeightFraction,
                        top, bottom);

            m_paceVertices.push_back(top);
            m_paceVertices.push_back(bottom);
        }

        if(!m_paceVbo.isCreated())
            return;

        m_paceVbo.bind();

        m_paceVbo.allocate(
                    m_paceVertices.data(),
                    m_paceVertices.size() * sizeof(Vertex));

        m_paceVbo.release();
    }
    void pushPaceAwareSample(quint8 value, bool paceDetectEnabled, qint64 timestampMs)
    {
        bool isPace = paceDetectEnabled && (value == 254);

        quint8 toPush = isPace ? m_lastRawSample : value;

        if(!isPace)
            m_lastRawSample = value;

        TimedSample ts;
        ts.value = toPush;
        ts.isPace = isPace;
        ts.timestampMs = timestampMs;

        if(!m_samples.push(ts))
            ++m_droppedSampleCount;
    }

    void pushPressureSample(float pressureMmHg, qint64 timestampMs)
    {
        TimedSample sample;
        sample.value = pressureMmHg;
        sample.timestampMs = timestampMs;

        if(!m_samples.push(sample))
            ++m_droppedSampleCount;
    }

    void setPaceMarkerHeight(float fraction)
    {
        m_paceMarkerHeightFraction =
                std::clamp(fraction, 0.05f, 1.0f);
    }

    float paceMarkerHeight() const
    {
        return m_paceMarkerHeightFraction;
    }
    void clearPaceMarkers()
    {
        m_paceMarkerIndices.clear();
        m_paceVertices.clear();
        m_pendingPaceFlag = false;
    }
    void resetSignal()
    {
        m_samples.clear();
        m_buffer.clear();
        m_timeline.reset();
        clearPaceMarkers();

        resetColumnTimestamp();

        m_dashTransitions.clear();
        m_renderDashed = m_dashed;

        clearFreezeMarkers();

        m_needsCalibrationTick = true;

        m_calibrationVertices.clear();
    }

    // بعد از آزاد شدن فریز: نمونه‌های قدیمیِ مونده تو صف دور ریخته می‌شن
    // و ساعت ستون‌ها از اولین نمونه‌ی جدید دوباره شروع می‌شه؛ وگرنه
    // advanceColumnsForTimestamp کل مدت فریز رو یه‌جا جبران می‌کنه
    // (مکان‌نما جلو می‌پره و یه خط صاف کشیده می‌شه)
    void resumeAfterFreeze()
    {
        m_samples.clear();

        m_pendingPaceFlag = false;

        resetColumnTimestamp();

        m_releaseTimer.restart();

        // مدت فریز «نیومدن داده» حساب نشه (وگرنه کانال جدا‌شده یه لحظه کلاً خط‌چین می‌شه)
        m_lastReleaseMs = SharedClockNowMs();
    }

    // ─── نشانگر فریز: تیرک آبی کم‌رنگ همون‌جایی که سیگنال موقع فریز ایستاد ───
    // به ستون بافر وابسته‌ست (نه پیکسل) و وقتی sweep در سیکل بعدی دوباره
    // به همون ستون برسه -- یعنی بعد از buffer.size() ستون -- پاک می‌شه
    struct FreezeMarker
    {
        int index;         // آخرین ستونی که قبل از فریز نوشته شده
        int columnsLeft;   // چند ستون دیگه نوشته بشه تا sweep به همین ستون برسه
    };

    void addFreezeMarker()
    {
        int count = m_buffer.size();

        if(count <= 0 || m_buffer.validCount() == 0)
            return; // هنوز چیزی رسم نشده

        int lastWritten = (m_buffer.cursor() - 1 + count) % count;

        m_freezeMarkers.push_back({lastWritten, count});
    }

    // به‌ازای هر ستونی که نوشته می‌شه صدا زده می‌شه
    void advanceFreezeMarkers()
    {
        if(m_freezeMarkers.empty())
            return;

        for(auto &marker : m_freezeMarkers)
            --marker.columnsLeft;

        m_freezeMarkers.erase(
                    std::remove_if(
                        m_freezeMarkers.begin(), m_freezeMarkers.end(),
                        [](const FreezeMarker &marker) { return marker.columnsLeft <= 0; }),
                    m_freezeMarkers.end());
    }

    const std::vector<FreezeMarker>& freezeMarkers() const
    {
        return m_freezeMarkers;
    }

    void clearFreezeMarkers()
    {
        m_freezeMarkers.clear();
    }

    QOpenGLBuffer& freezeVbo()
    {
        return m_freezeVbo;
    }

    void accumulatePendingPaceFlag(bool flag)
    {
        m_pendingPaceFlag = m_pendingPaceFlag || flag;
    }

    bool consumePendingPaceFlag()
    {
        bool result = m_pendingPaceFlag;

        m_pendingPaceFlag = false;

        return result;
    }


    int droppedSampleCount() const
    {
        return m_droppedSampleCount;
    }

    QElapsedTimer& releaseTimer()
    {
        return m_releaseTimer;
    }

    int countEligible(qint64 cutoffMs) const
    {
        return m_samples.countMatching(
                    [cutoffMs](const TimedSample &s) {
            return s.timestampMs <= cutoffMs;
        });
    }

    float releaseRateMultiplier() const
    {
        return m_releaseRateMultiplier;
    }

    void updateReleaseRateMultiplier(int currentQueueCount, int targetQueueCount)
    {
        int error = currentQueueCount - targetQueueCount;

        m_filteredQueueError =
                m_filteredQueueError * (1.0f - m_tuning.errorFilterAlpha)
                +
                float(error) * m_tuning.errorFilterAlpha;

        float correction = m_tuning.correctionKp * m_filteredQueueError;

        correction = std::clamp(
                    correction,
                    -m_tuning.maxCorrectionFraction,
                    m_tuning.maxCorrectionFraction);

        m_releaseRateMultiplier = 1.0f + correction;
    }

    void setReleaseTuning(const ReleaseTuning &tuning)
    {
        m_tuning = tuning;
    }

    ReleaseTuning& releaseTuning()
    {
        return m_tuning;
    }

    const ReleaseTuning& releaseTuning() const
    {
        return m_tuning;
    }


    template<typename OnColumnDone>
    void advanceColumnsForTimestamp(qint64 sampleTimestampMs, OnColumnDone onColumnDone)
    {
        if(!m_hasColumnTimestamp)
        {
            m_columnTimeCursorMs = double(sampleTimestampMs);
            m_hasColumnTimestamp = true;
            return;
        }

        float pixelsPerSecond = m_sweep.pixelsPerSecond();
        float pixelsPerVertex = m_sweep.pixelsPerVertex();

        if(pixelsPerSecond <= 0.0f)
            return;

        double msPerColumn =
                1000.0 * double(pixelsPerVertex) / double(pixelsPerSecond);

        if(msPerColumn <= 0.0)
            return;

        // وقفه‌ی طولانی در داده (فریز، ماژول جدا و دوباره وصل، قطع ارتباط):
        // به‌جای این‌که کل مدت وقفه یه‌جا با مقدار همین نمونه پر بشه و
        // مکان‌نما جلو بپره، ساعت ستون‌ها از همین نمونه دوباره شروع می‌شه
        constexpr double kMaxGapMs = 1000.0;

        if(double(sampleTimestampMs) - m_columnTimeCursorMs > kMaxGapMs)
        {
            m_columnTimeCursorMs = double(sampleTimestampMs);
            return;
        }

        // سقف ایمنی: جلوگیری از حلقه‌ی خیلی طولانی/بی‌نهایت وقتی گپ
        // زمانی خیلی بزرگه (مثلاً بعد از یه وقفه‌ی طولانی یا اولین
        // نمونه بعد از reset). به‌جای این‌که همه‌ی ستون‌های میانی رو
        // یکی‌یکی طی کنیم (که می‌تونه هزاران بار طول بکشه)، به یه
        // سقف مشخص محدودش می‌کنیم و بعدش مستقیم sync می‌کنیم.
        constexpr int kMaxColumnsPerCall = 5000;
        int columns = 0;

        while(double(sampleTimestampMs) - m_columnTimeCursorMs >= msPerColumn
              && columns < kMaxColumnsPerCall)
        {
            int oldWriteIndex = buffer().cursor();
            onColumnDone(oldWriteIndex);
            m_columnTimeCursorMs += msPerColumn;   // دقیق -- بدون گرد کردن
            ++columns;
        }

        if(columns >= kMaxColumnsPerCall)
            m_columnTimeCursorMs = double(sampleTimestampMs);
    }

    void resetColumnTimestamp()
    {
        m_hasColumnTimestamp = false;
    }

    void setFillEnabled(bool enabled)
    {
        m_fillEnabled = enabled;
    }

    bool fillEnabled() const
    {
        return m_fillEnabled;
    }

    QOpenGLBuffer& fillVbo()
    {
        return m_fillVbo;
    }
    void setCalibrationTickHeightMm(float mm)
    {
        m_calibrationTickHeightMm = mm;
    }

    void requestCalibrationTick()
    {
        m_needsCalibrationTick = true;
    }

    bool consumeCalibrationTickRequest()
    {
        bool result = m_needsCalibrationTick;
        m_needsCalibrationTick = false;
        return result;
    }

    float calibrationTickHeightMm() const
    {
        return m_calibrationTickHeightMm;
    }
    void setCalibrationTickPosition(int columnIndex, float yOffsetPixels = 0.0f)
    {
        m_calibrationTickColumnIndex = columnIndex;
        m_calibrationTickYOffset = yOffsetPixels;
    }

    int calibrationTickColumnIndex() const { return m_calibrationTickColumnIndex; }
    float calibrationTickYOffset() const { return m_calibrationTickYOffset; }

    void setCalibrationTickPosition(const QPointF &pixelPos)
    {
        m_calibrationTickPixelPos = pixelPos;
    }

    QPointF calibrationTickPosition() const
    {
        return m_calibrationTickPixelPos;
    }

private:

    float m_calibrationTickHeightMm = 10.0f;   // پیش‌فرض: gain=1 → 10mm
    bool  m_needsCalibrationTick = false;
    int   m_calibrationTickColumnIndex = 0;
    float m_calibrationTickYOffset = 0.0f;
    QPointF m_calibrationTickPixelPos;


    double m_columnTimeCursorMs = 0.0;   // به‌جای qint64 -- دقیق، بدون گرد کردن
    bool   m_hasColumnTimestamp = false;


    QOpenGLBuffer m_vbo{QOpenGLBuffer::VertexBuffer};

    QOpenGLBuffer m_referenceVbo{QOpenGLBuffer::VertexBuffer};

    std::vector<Vertex> m_referenceVertices;

    std::vector<Vertex> m_calibrationVertices;
    QOpenGLBuffer m_calibrationVbo{QOpenGLBuffer::VertexBuffer};

    QRectF m_rect;

    bool m_visible = true;

    WaveBuffer m_buffer;

    WaveTimeline m_timeline;


    ReleaseTuning m_tuning;

    SampleFifo<TimedSample,8192> m_samples;   // به‌جای SampleFifo<quint8,8192>

    int m_droppedSampleCount = 0;

    float m_filteredQueueError = 0.0f;

    float m_releaseRateMultiplier = 1.0f;


    QElapsedTimer m_releaseTimer;

    WaveTransform m_transform;

    int m_cascadeLines = 1;

    bool m_dashed = false;

    struct DashTransition
    {
        qint64 timestampMs;
        bool dashed;
    };

    std::deque<DashTransition> m_dashTransitions;

    bool m_renderDashed = false;   // وضعیت خط‌چین در لحظه‌ی آخرین نمونه‌ی release شده

    qint64 m_lastReleaseMs = 0;

    float m_cursorGapPixels = 12.0f;

    float m_cursorLeadPixels = 6.0f;

    SweepController m_sweep;

    QColor m_color = Qt::green;

    bool m_showReferenceLines = false;

    bool m_referenceCenterLine = true;


    QVector<int> m_paceMarkerIndices;

    QOpenGLBuffer m_paceVbo{QOpenGLBuffer::VertexBuffer};

    std::vector<Vertex> m_paceVertices;

    quint8 m_lastRawSample = 128;

    float m_paceMarkerHeightFraction = 0.3f;

    bool m_pendingPaceFlag = false;

    bool m_fillEnabled = false;
    QOpenGLBuffer m_fillVbo{QOpenGLBuffer::VertexBuffer};

    std::vector<FreezeMarker> m_freezeMarkers;
    QOpenGLBuffer m_freezeVbo{QOpenGLBuffer::VertexBuffer};

};

inline void WaveChannel::buildReference()
{
    m_referenceVertices.clear();

    if(!referenceLines())
        return;

    constexpr float sideOffset = 100.0f;

    float left = m_rect.left() + sideOffset;

    float right =  m_rect.right() - sideOffset;

    constexpr int dashCount = 200;

    float usableWidth = right - left;

    float segment = usableWidth / dashCount;

    float dash = segment * 0.65f;

    std::vector<float> yList;
    yList.push_back(float(qRound(m_rect.top())));

    if(m_referenceCenterLine)
        yList.push_back(float(qRound(m_rect.center().y())));

    yList.push_back(float(qRound(m_rect.bottom())));

    for(float y : yList)
    {
        for(int i = 0; i < dashCount; ++i)
        {
            float x1 = left + i * segment;
            float x2 = x1 + dash;

            m_referenceVertices.push_back(m_transform.pixelToVertex(x1,y));
            m_referenceVertices.push_back(m_transform.pixelToVertex(x2,y));
        }
    }

    if(!m_referenceVbo.isCreated())
        return;

    m_referenceVbo.bind();

    m_referenceVbo.allocate(
                m_referenceVertices.data(),
                m_referenceVertices.size() * sizeof(Vertex));

    m_referenceVbo.release();
}
