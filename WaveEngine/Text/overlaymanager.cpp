#include "overlaymanager.h"

void OverlayManager::clear()
{
    m_items.clear();
    m_dirty = true;
}

OverlayText& OverlayManager::add()
{
    m_items.push_back(OverlayText{});
    m_dirty = true;
    return m_items.back();
}

const QVector<OverlayText>& OverlayManager::items() const
{
    return m_items;
}
