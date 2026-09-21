#include "bitmapfont.h"
#include "qdebug.h"

#include <QFile>
#include <QTextStream>
#include <QRegularExpression>

bool BitmapFont::load(
        const QString &image,
        const QString &description)
{
    Q_UNUSED(description)

    delete m_texture;

    m_texture = new QOpenGLTexture(QImage(image));

    if(!m_texture->isCreated())
        return false;

    m_texture->setMinificationFilter(QOpenGLTexture::Linear);

    m_texture->setMagnificationFilter(QOpenGLTexture::Linear);

    m_texture->setWrapMode(QOpenGLTexture::ClampToEdge);


    QFile file(description);

    if(!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&file);

    while(!in.atEnd())
    {
        QString line = in.readLine();

        if(!line.startsWith("char ")){
            QStringList parts =
                        line.split(
                            QRegularExpression("\\s+"),
                            Qt::SkipEmptyParts);

                for(const QString &part : parts)
                {
                    QStringList kv = part.split('=');

                    if(kv.size()!=2)
                        continue;

                    if(kv[0] == "lineHeight")
                        m_lineHeight = kv[1].toInt();
                }
            continue;
        }

        QStringList parts =
                line.split(
                    QRegularExpression("\\s+"),
                    Qt::SkipEmptyParts);

        Glyph glyphData;

        int id = 0;

        int x = 0;
        int y = 0;

        for(const QString &part : parts)
        {
            QStringList kv = part.split('=');

            if(kv.size() != 2)
                continue;

            QString key = kv[0];
            int value = kv[1].toInt();

            if(key == "id")
                id = value;

            else if(key == "x")
                x = value;

            else if(key == "y")
                y = value;

            else if(key == "width")
                glyphData.width = value;

            else if(key == "height")
                glyphData.height = value;

            else if(key == "xoffset")
                glyphData.xOffset = value;

            else if(key == "yoffset")
                glyphData.yOffset = value;

            else if(key == "xadvance")
                glyphData.advance = value;
        }

        glyphData.u1 = float(x) / 512.0f;
        glyphData.v1 = float(y) / 512.0f;

        glyphData.u2 = float(x + glyphData.width) / 512.0f;
        glyphData.v2 = float(y + glyphData.height) / 512.0f;

        m_glyphs.insert(QChar(id), glyphData);



    }

    //test
   // qDebug() << "Glyph Count:" << m_glyphs.size();

  //  const Glyph *g = glyph('A');

//    if(g)
//    {
//        qDebug()
//                << "A"
//                << g->width
//                << g->height
//                << g->advance;
//    }

    return true;
}

const Glyph* BitmapFont::glyph(QChar c) const
{
    auto it = m_glyphs.constFind(c);

       if(it == m_glyphs.constEnd())
           return nullptr;

       return &it.value();
}

QOpenGLTexture* BitmapFont::texture() const
{
    return m_texture;
}
