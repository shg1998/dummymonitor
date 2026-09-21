#include "textrenderer.h"

void TextRenderer::initialize()
{
    initializeOpenGLFunctions();

    m_program.addShaderFromSourceCode(
                QOpenGLShader::Vertex,
                R"(

attribute vec2 position;
attribute vec2 texcoord;
attribute vec4 color;

varying vec2 vTex;
varying vec4 vColor;

void main()
{
    vTex = texcoord;
    vColor = color;

    gl_Position = vec4(position,0.0,1.0);
}

   )");

    m_program.addShaderFromSourceCode(
                QOpenGLShader::Fragment,
                R"(

#ifdef GL_ES
precision mediump float;
#endif

uniform sampler2D fontTexture;

varying vec2 vTex;
varying vec4 vColor;

void main()
{
    vec4 tex = texture2D(fontTexture, vTex);

    gl_FragColor = vec4(
        vColor.rgb,
        tex.a * vColor.a);
}

   )");

    m_program.link();

    if(!m_program.link())
    {
        qDebug() << m_program.log();
    }

    m_vbo.create();

}

void TextRenderer::setFont(BitmapFont *font)
{
    m_font = font;
}

void TextRenderer::render(const OverlayManager &overlay)
{
    Q_UNUSED(overlay)

    if(!m_font)
        return;

    if(overlay.isDirty())
    {
        m_vertices.clear();

        for(const auto &item : overlay.items())
        {
            if(!item.visible)
                continue;



            buildText(
                item,
                item.position.x(),
                item.position.y());
        }

        rebuild();

        const_cast<OverlayManager&>(overlay).clean();

    }


    m_program.bind();

    m_font->texture()->bind();

    m_program.setUniformValue("fontTexture", 0);

    m_vbo.bind();

    //    qDebug()
    //            << "vertex bytes:"
    //            << m_vertices.size() * sizeof(TextVertex);

    int pos =
            m_program.attributeLocation("position");

    int tex =
            m_program.attributeLocation("texcoord");

    int color =
        m_program.attributeLocation("color");

    m_program.enableAttributeArray(color);

    m_program.enableAttributeArray(pos);

    m_program.enableAttributeArray(tex);

    m_program.setAttributeBuffer(
        color,
        GL_FLOAT,
        offsetof(TextVertex,r),
        4,
        sizeof(TextVertex));

    m_program.setAttributeBuffer(
                pos,
                GL_FLOAT,
                offsetof(TextVertex,x),
                2,
                sizeof(TextVertex));

    m_program.setAttributeBuffer(
                tex,
                GL_FLOAT,
                offsetof(TextVertex,u),
                2,
                sizeof(TextVertex));


    glEnable(GL_BLEND);

    glBlendFunc(
                GL_SRC_ALPHA,
                GL_ONE_MINUS_SRC_ALPHA);

    glDrawArrays(
                GL_TRIANGLES,
                0,
                m_vertices.size());

    glDisable(GL_BLEND);


    m_program.disableAttributeArray(pos);

    m_program.disableAttributeArray(tex);

    m_program.disableAttributeArray(color);

    m_vbo.release();

    m_font->texture()->release();

    m_program.release();

    //    qDebug()
    //            << "position ="
    //            << m_program.attributeLocation("position");

    //    qDebug()
    //            << "texcoord ="
    //            << m_program.attributeLocation("texcoord");
}

void TextRenderer::rebuild()
{

    if (m_vertices.size() > m_vertexCapacity)
    {
        m_vbo.bind();
        m_vbo.allocate(m_vertices.data(),
                       m_vertices.size() * sizeof(TextVertex));
        m_vbo.release();

        m_vertexCapacity = m_vertices.size();
    }
    else
    {
        m_vbo.bind();
        m_vbo.write(0,
                    m_vertices.data(),
                    m_vertices.size() * sizeof(TextVertex));
        m_vbo.release();
    }

}

void TextRenderer::buildText(const OverlayText &text, float x, float y)
{


    float penX = x;
    float penY = y;

    QColor color = text.color;

    for(QChar c : text.text)
    {
        const Glyph *g = m_font->glyph(c);

        if(!g)
            continue;

        float scale = text.size / m_font->baseSize;

        float px0 = penX + g->xOffset * scale;
        float py0 = penY + g->yOffset * scale;

        float px1 = px0 + g->width * scale;
        float py1 = py0 + g->height * scale;



        QPointF p0 = m_transform.map(px0, py0);
        QPointF p1 = m_transform.map(px1, py1);


        float x0 = p0.x();
        float y0 = p0.y();

        float x1 = p1.x();
        float y1 = p1.y();

        //-----------------------------------------
        // Triangle 1
        //-----------------------------------------

        m_vertices.push_back({
            x0,y0,
            g->u1,g->v1,
            color.redF(),
            color.greenF(),
            color.blueF(),
            color.alphaF()
        });

        m_vertices.push_back({
            x0,y1,
            g->u1,g->v2,
            color.redF(),
            color.greenF(),
            color.blueF(),
            color.alphaF()
        });

        m_vertices.push_back({
            x1,y0,
            g->u2,g->v1,
            color.redF(),
            color.greenF(),
            color.blueF(),
            color.alphaF()
        });

        //-----------------------------------------
        // Triangle 2
        //-----------------------------------------

        m_vertices.push_back({
            x1,y0,
            g->u2,g->v1,
            color.redF(),
            color.greenF(),
            color.blueF(),
            color.alphaF()
        });

        m_vertices.push_back({
            x0,y1,
            g->u1,g->v2,
            color.redF(),
            color.greenF(),
            color.blueF(),
            color.alphaF()
        });

        m_vertices.push_back({
            x1,y1,
            g->u2,g->v2,
            color.redF(),
            color.greenF(),
            color.blueF(),
            color.alphaF()
        });

        penX += g->advance * scale;
    }

}
