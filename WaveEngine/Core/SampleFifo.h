#pragma once
#include <array>

template<typename T, int Size>
class SampleFifo
{
public:
    bool push(const T& value)
    {
        int next = (m_write + 1) % Size;
        if(next == m_read)
            return false;
        m_buffer[m_write] = value;
        m_write = next;
        return true;
    }

    bool pop(T& value)
    {
        if(empty())
            return false;
        value = m_buffer[m_read];
        m_read = (m_read + 1) % Size;
        return true;
    }

    // ─── جدید: نگاه به عنصر جلوی صف بدون حذفش ───
    bool peek(T& value) const
    {
        if(empty())
            return false;
        value = m_buffer[m_read];
        return true;
    }

    bool empty() const
    {
        return m_read == m_write;
    }

    int count() const
    {
        if(m_write >= m_read)
            return m_write - m_read;
        return Size - m_read + m_write;
    }

    void clear()
    {
        m_read = 0;
        m_write = 0;
    }

    template<typename Predicate>
    int countMatching(Predicate pred) const
    {
        int result = 0;
        int i = m_read;
        while(i != m_write)
        {
            if(pred(m_buffer[i]))
                ++result;
            i = (i + 1) % Size;
        }
        return result;
    }

private:
    std::array<T, Size> m_buffer;
    int m_read = 0;
    int m_write = 0;
};
