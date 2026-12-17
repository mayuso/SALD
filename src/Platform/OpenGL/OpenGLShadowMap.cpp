// OpenGL implementation of Sald::ShadowMap and Sald::OmniShadowMap: their
// depth textures and framebuffers.
#include "saldpch.h"
#include "Sald/Light/OmniShadowMap.h"
#include "Sald/Light/ShadowMap.h"

#include "Sald/Core/Log.h"

bool Sald::ShadowMap::Init(GLuint width, GLuint height)
{
    m_ShadowWidth = width;
    m_ShadowHeight = height;

    glGenFramebuffers(1, &m_FBO);

    glGenTextures(1, &m_ShadowMap);
    glBindTexture(GL_TEXTURE_2D, m_ShadowMap);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    CreateFrameBuffer();
    glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, m_ShadowMap, 0);

    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    GLenum Status = glCheckFramebufferStatus(GL_FRAMEBUFFER);

    if (Status != GL_FRAMEBUFFER_COMPLETE)
    {
        SALD_CORE_ERROR("Framebuffer error: {0}", Status);
        DeleteFrameBuffer(); // do not leave the broken framebuffer bound
        return false;
    }
    DeleteFrameBuffer();

    return true;
}

void Sald::ShadowMap::CreateFrameBuffer()
{
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, m_FBO);
    glViewport(0, 0, GetShadowWidth(), GetShadowHeight());
    glClear(GL_DEPTH_BUFFER_BIT);
}

void Sald::ShadowMap::DeleteFrameBuffer()
{
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Sald::ShadowMap::Read(GLenum texUnit) const
{
    glActiveTexture(texUnit);
    glBindTexture(GL_TEXTURE_2D, m_ShadowMap);
}

Sald::ShadowMap::~ShadowMap()
{
    if (m_FBO)
    {
        glDeleteFramebuffers(1, &m_FBO);
    }

    if (m_ShadowMap)
    {
        glDeleteTextures(1, &m_ShadowMap);
    }
}


bool Sald::OmniShadowMap::Init(GLuint width, GLuint height)
{
    m_ShadowWidth = width;
    m_ShadowHeight = height;

    glGenFramebuffers(1, &m_FBO);

    glGenTextures(1, &m_ShadowMap);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_ShadowMap);

    // 6 textures because it is a cube
    for (size_t i = 0; i < 6; i++)
    {
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, GL_DEPTH_COMPONENT, m_ShadowWidth, m_ShadowHeight, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    CreateFrameBuffer();
    glFramebufferTexture(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, m_ShadowMap, 0);

    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    GLenum Status = glCheckFramebufferStatus(GL_FRAMEBUFFER);

    if (Status != GL_FRAMEBUFFER_COMPLETE)
    {
        SALD_CORE_ERROR("Framebuffer error: {0}", Status);
        DeleteFrameBuffer(); // do not leave the broken framebuffer bound
        return false;
    }

    DeleteFrameBuffer();

    return true;
}

void Sald::OmniShadowMap::Read(GLenum texUnit) const
{
    // The base class binds to GL_TEXTURE_2D, which is GL_INVALID_OPERATION for
    // a cube map and leaves the sampler without a texture
    glActiveTexture(texUnit);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_ShadowMap);
}