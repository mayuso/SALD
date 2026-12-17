#pragma once
#include "Sald/Renderer/QuadBuffer.h"

#include <glad/glad.h>

namespace Sald
{
    class OpenGLQuadBuffer : public QuadBuffer
    {
    public:
        explicit OpenGLQuadBuffer(uint32_t maxQuads);
        ~OpenGLQuadBuffer() override;

        OpenGLQuadBuffer(const OpenGLQuadBuffer &) = delete;
        OpenGLQuadBuffer &operator=(const OpenGLQuadBuffer &) = delete;

        void Draw(const QuadVertex *vertices, uint32_t quadCount) override;

    private:
        GLuint m_VAO = 0, m_VBO = 0, m_IBO = 0;
        uint32_t m_MaxQuads;
    };
}
