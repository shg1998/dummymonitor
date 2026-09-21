#pragma once

#include <QHash>
#include <QOpenGLTexture>

struct Glyph
{
    float u1 = 0;
    float v1 = 0;

    float u2 = 0;
    float v2 = 0;

    int width = 0;
    int height = 0;

    int xOffset = 0;
    int yOffset = 0;

    int advance = 0;
};

class BitmapFont
{
public:

    bool load(
            const QString &image,
            const QString &description);

    const Glyph* glyph(QChar c) const;

    QOpenGLTexture* texture() const;

    int lineHeight() const
        {
            return m_lineHeight;
        }

     float baseSize = 32;

private:

    QHash<QChar,Glyph> m_glyphs;

    QOpenGLTexture *m_texture = nullptr;

    int m_lineHeight = 20;
};
/*
 * BMFont -> https://www.angelcode.com/products/bmfont/
 * Font -> Roboto Medium
 * Size -> 20 px
 * Texture Size -> 512 x 512
 * Bit Depth -> 32
 * Padding -> 2 2 2 2
 * Spacing -> 1 1
 * Output -> PNG
 * Descriptor -> Text
 * FileName -> Roboto20
 *
 */
