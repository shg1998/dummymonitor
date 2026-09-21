#pragma once

#include <QVector>
#include "OverlayText.h"

class OverlayManager
{
public:

    void clear();

    OverlayText& add();

    const QVector<OverlayText>& items() const;

    bool isDirty() const
    {
        return m_dirty;
    }

    void clean()
    {
        m_dirty = false;
    }

private:

    QVector<OverlayText> m_items;

    bool m_dirty = true;
};
