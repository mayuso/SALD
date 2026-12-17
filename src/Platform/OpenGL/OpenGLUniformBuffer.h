#pragma once
#include "Sald/Renderer/UniformBuffer.h"

#include <glad/glad.h>

namespace Sald
{
    class OpenGLUniformBuffer : public UniformBuffer
    {
    public:
        OpenGLUniformBuffer(uint32_t size, uint32_t binding);
        ~OpenGLUniformBuffer() override;

        OpenGLUniformBuffer(const OpenGLUniformBuffer &) = delete;
        OpenGLUniformBuffer &operator=(const OpenGLUniformBuffer &) = delete;

        void SetData(const void *data, uint32_t size, uint32_t offset = 0) override;

    private:
        GLuint m_RendererID = 0;
    };
}
