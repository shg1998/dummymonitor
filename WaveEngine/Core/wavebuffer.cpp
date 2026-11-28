#include "wavebuffer.h"

WaveBuffer::WaveBuffer()
{
    clear();

    for(int i = 0; i < MaxVertex; i++)
    {
        m_vertices[i].x =
                -1.0f +
                2.0f * i / float(MaxVertex - 1);
    }
}

void WaveBuffer::clear()
{
    for(auto &v : m_vertices)
    {
        v.y = 0.0f;
    }

    m_dashed.fill(false);

    m_cursor = 0;

    m_validCount = 0;
}

Vertex& WaveBuffer::currentVertex()
{
    return m_vertices[m_cursor];
}

Vertex& WaveBuffer::vertex(int index)
{
    return m_vertices[index];
}

void WaveBuffer::advanceCursor()
{
    ++m_cursor;

    if(m_cursor >= m_activeSize)
        m_cursor = 0;

    if(m_validCount < m_activeSize)
            ++m_validCount;
}

int WaveBuffer::cursor() const
{
    return m_cursor;
}

int WaveBuffer::size() const
{
    return m_activeSize;
}

const Vertex* WaveBuffer::data() const
{
    return m_vertices.data();
}

void WaveBuffer::setActiveSize(int size)
{
    size = std::clamp(size, 2, MaxVertex);

    if(size == m_activeSize)
        return;

    m_activeSize = size;

    // چون هندسه‌ی نمایش کاملاً عوض شده (تعداد نقاط جابه‌جا شده)،
    // ادامه‌ی داده‌ی قدیمی با آرایش جدید معنا نداره؛ باید ریست بشه.
    clear();

    for(int i = 0; i < m_activeSize; ++i)
        {
            m_vertices[i].x =
                    -1.0f + 2.0f * i / float(m_activeSize - 1);
        }
}
