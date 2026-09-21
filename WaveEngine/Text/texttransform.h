#pragma once

#include <QPointF>

class TextTransform
{
public:

    void setViewportSize(float w, float h)
    {
        m_width = w;
        m_height = h;
    }

    QPointF map(float x,float y) const;

private:

    float m_width = 1.0f;
    float m_height = 1.0f;
};
