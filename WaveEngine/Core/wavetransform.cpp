#include "wavetransform.h"


Vertex WaveTransform::map(
        int index,
        int count,
        float value) const
{

    Vertex v;

    int lines = m_cascadeLines > 0 ? m_cascadeLines : 1;

    int pointsPerLine = count / lines;

    if(pointsPerLine < 2)
        pointsPerLine = count;

    int row = index / pointsPerLine;

    if(row >= lines)
        row = lines - 1;

    int xIndex = index - row * pointsPerLine;

    float rowHeight = m_rect.height() / lines;

    float rowTop = m_rect.top() + row * rowHeight;

    float rowCenter = rowTop + rowHeight / 2.0f;


    // X در محدوده‌ی همان ردیف
    float xPixel =
            m_rect.left() +
            ((float)xIndex / (pointsPerLine-1))
            *
            m_rect.width();





    float amplitudePixels =
            (m_amplitudeMode == AmplitudeMode::Standard) ?
                (kHalfScaleMM * m_pixelPerMM) :
                m_fitAmplitudePixels;

    float yPixel =
            rowCenter
            -
            value * amplitudePixels;


    // تبدیل Pixel به OpenGL NDC
    float x =
            (xPixel / m_viewWidth) * 2.0f - 1.0f;


    float y =
            1.0f -
            (yPixel / m_viewHeight) * 2.0f;



    v.x = x;
    v.y = y;


    return v;
}

Vertex WaveTransform::pixelToVertex(float xPixel, float yPixel) const
{
    Vertex v;

    v.x = (xPixel / m_viewWidth) * 2.0f - 1.0f;

    v.y = 1.0f - (yPixel / m_viewHeight) * 2.0f;

    return v;
}

void WaveTransform::columnBounds(int index, int count, float heightFraction, Vertex &top, Vertex &bottom) const
{
    int lines = m_cascadeLines > 0 ? m_cascadeLines : 1;

    int pointsPerLine = count / lines;

    if(pointsPerLine < 2)
        pointsPerLine = count;

    int row = index / pointsPerLine;

    if(row >= lines)
        row = lines - 1;

    int xIndex = index - row * pointsPerLine;

    float rowHeight = m_rect.height() / lines;

    float rowTop = m_rect.top() + row * rowHeight;

    float rowCenter = rowTop + rowHeight / 2.0f;

    // به‌جای کل ارتفاع ردیف، فقط heightFraction از آن -- حول مرکز
    float halfSpan = (rowHeight * heightFraction) / 2.0f;

    float topPixel    = rowCenter - halfSpan;
    float bottomPixel = rowCenter + halfSpan;

    float xPixel =
            m_rect.left() +
            ((float)xIndex / (pointsPerLine-1))
            *
            m_rect.width();

    top    = pixelToVertex(xPixel, topPixel);
    bottom = pixelToVertex(xPixel, bottomPixel);
}

Vertex WaveTransform::mapBaseline(int index, int count) const
{
    int lines = m_cascadeLines > 0 ? m_cascadeLines : 1;
    int pointsPerLine = count / lines;
    if(pointsPerLine < 2)
        pointsPerLine = count;

    int row = index / pointsPerLine;
    if(row >= lines)
        row = lines - 1;

    int xIndex = index - row * pointsPerLine;

    float rowHeight = m_rect.height() / lines;
    float rowTop = m_rect.top() + row * rowHeight;
    float rowBottom = rowTop + rowHeight;

    // baseline مستقل از amplitudePixels/مارجینِ فیت -- مستقیم از
    // لبه‌ی فیزیکی rect، با یه فاصله‌ی ثابتِ کوچیک (نه درصدی) که
    // فقط برای جلوگیری از چسبیدن کامل خط به لبه‌ست
    constexpr float kFillBaselineGapPixels = 0.0f;

    float baselinePixel = rowBottom - kFillBaselineGapPixels;

    float xPixel =
            m_rect.left() +
            ((float)xIndex / (pointsPerLine - 1))
            *
            m_rect.width();

    return pixelToVertex(xPixel, baselinePixel);
}
void WaveTransform::calibrationTickBounds(
        int index, int count,
        float heightPixels,
        float yOffsetPixels,
        Vertex &top, Vertex &bottom) const
{
    int lines = m_cascadeLines > 0 ? m_cascadeLines : 1;
    int pointsPerLine = count / lines;
    if(pointsPerLine < 2)
        pointsPerLine = count;

    int row = index / pointsPerLine;
    if(row >= lines)
        row = lines - 1;

    int xIndex = index - row * pointsPerLine;

    float rowHeight = m_rect.height() / lines;
    float rowTop = m_rect.top() + row * rowHeight;
    float rowCenter = rowTop + rowHeight / 2.0f;

    float xPixel =
            m_rect.left() +
            ((float)xIndex / (pointsPerLine - 1))
            *
            m_rect.width();

    float baselinePixel = rowCenter + yOffsetPixels;   // ← اعمال جابه‌جایی
    float topPixel       = baselinePixel - heightPixels;
    float bottomPixel    = baselinePixel;

    top    = pixelToVertex(xPixel, topPixel);
    bottom = pixelToVertex(xPixel, bottomPixel);
}

void WaveTransform::calibrationTickBoundsAtPixel(
        const QPointF &pixelPos,
        float heightPixels,
        Vertex &top,
        Vertex &bottom) const
{
    float halfHeight = heightPixels * 0.5f;

    float topPixel    = pixelPos.y() - halfHeight;
    float bottomPixel = pixelPos.y() + halfHeight;

    top    = pixelToVertex(pixelPos.x(), topPixel);
    bottom = pixelToVertex(pixelPos.x(), bottomPixel);
}
