#pragma once

#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>

#include "Common/Vertex.h"
#include "Text/texttransform.h"
#include "bitmapfont.h"
#include "overlaymanager.h"

#include <QOpenGLBuffer>
#include <vector>

class TextRenderer : protected QOpenGLFunctions
{
public:

    void initialize();

    void setFont(BitmapFont *font);

    void render(const OverlayManager &overlay);

    void rebuild();

    void resize(int w,int h)
    {
        m_transform.setViewportSize(w,h);
    }

private:

    BitmapFont *m_font = nullptr;

    QOpenGLShaderProgram m_program;

    QOpenGLBuffer m_vbo{QOpenGLBuffer::VertexBuffer};

        std::vector<TextVertex> m_vertices;

        void buildText(
                    const OverlayText &text,
                    float x,
                    float y);

        bool m_dirty = true;

        int m_vertexCapacity = 0;

        TextTransform m_transform;
};
