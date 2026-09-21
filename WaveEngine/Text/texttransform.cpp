#include "texttransform.h"

QPointF TextTransform::map(float x,float y) const
{
    float nx = (x / m_width) * 2.0f - 1.0f;

    float ny = 1.0f - (y / m_height) * 2.0f;

    return QPointF(nx, ny);
}
