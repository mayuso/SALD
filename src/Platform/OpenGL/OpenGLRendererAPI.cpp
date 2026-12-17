#include "Platform/OpenGL/OpenGLRendererAPI.h"

void Sald::OpenGLRendererAPI::SetClearColor(float r, float g, float b, float a)
{
    glClearColor(r, g, b, a);
}

void Sald::OpenGLRendererAPI::Clear()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Sald::OpenGLRendererAPI::SetDepthTest(bool enabled)
{
    if (enabled)
    {
        glEnable(GL_DEPTH_TEST);
        glDepthFunc(GL_LESS); // Fragments with lower depth values are drawn
    }
    else
    {
        glDisable(GL_DEPTH_TEST);
    }
}

void Sald::OpenGLRendererAPI::SetDepthWrite(bool enabled)
{
    glDepthMask(enabled ? GL_TRUE : GL_FALSE);
}

void Sald::OpenGLRendererAPI::SetBlend(bool enabled)
{
    if (enabled)
    {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }
    else
    {
        glDisable(GL_BLEND);
    }
}

void Sald::OpenGLRendererAPI::SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height)
{
    glViewport(x, y, width, height);
}

void Sald::OpenGLRendererAPI::DrawIndexed(uint32_t vertexArray, uint32_t indexCount, uint32_t vertexCount)
{
    glBindVertexArray(vertexArray); // brings its element buffer binding with it
    glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(indexCount), GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);

    ++m_Stats.DrawCalls;
    m_Stats.Vertices += vertexCount;
    m_Stats.Indices += indexCount;
}

uint32_t Sald::OpenGLRendererAPI::GetMaxTextureUnits() const
{
    GLint units = 0;
    glGetIntegerv(GL_MAX_TEXTURE_IMAGE_UNITS, &units);
    return static_cast<uint32_t>(units);
}

void Sald::OpenGLRendererAPI::ReadFramebuffer(uint32_t width, uint32_t height, std::vector<uint8_t> &rgb)
{
    rgb.resize(static_cast<size_t>(width) * height * 3);

    // Shadow passes bind their own framebuffers: read the window's, then put
    // back whatever state the renderer had
    GLint previousFramebuffer = 0, previousReadBuffer = 0, previousAlignment = 0;
    glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING, &previousFramebuffer);
    glGetIntegerv(GL_PACK_ALIGNMENT, &previousAlignment);

    glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
    glGetIntegerv(GL_READ_BUFFER, &previousReadBuffer);
    glReadBuffer(GL_BACK);
    // RGB rows are not 4-byte aligned unless width * 3 happens to be
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    // RGB only: the window's alpha channel is not meaningful and would make the image transparent
    glReadPixels(0, 0, static_cast<GLsizei>(width), static_cast<GLsizei>(height), GL_RGB, GL_UNSIGNED_BYTE, rgb.data());

    glPixelStorei(GL_PACK_ALIGNMENT, previousAlignment);
    glReadBuffer(static_cast<GLenum>(previousReadBuffer));
    glBindFramebuffer(GL_READ_FRAMEBUFFER, static_cast<GLuint>(previousFramebuffer));
}