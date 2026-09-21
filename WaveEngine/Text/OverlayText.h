#pragma once

#include <QString>
#include <QColor>
#include <QPointF>

struct OverlayText
{
    QString text;

    QPointF position;

    QColor color = Qt::white;

    bool visible = true;

    float size = 18.0f;
};
