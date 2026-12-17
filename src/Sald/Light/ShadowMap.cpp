#include "saldpch.h"
#include "ShadowMap.h"
#include "Sald/Core/Log.h"
#include "Sald/Renderer/ShaderLibrary.h"

// Creating, binding and deleting the GL objects: Platform/OpenGL/OpenGLShadowMap.cpp

#include <utility>

Sald::ShadowMap::ShadowMap(GLuint width, GLuint height)
{
    Init(width, height);
}

Sald::ShadowMap::ShadowMap(ShadowMap &&other) noexcept
    : m_FBO(std::exchange(other.m_FBO, 0)),
      m_ShadowMap(std::exchange(other.m_ShadowMap, 0)),
      m_ShadowWidth(other.m_ShadowWidth),
      m_ShadowHeight(other.m_ShadowHeight)
{
}

Sald::ShadowMap &Sald::ShadowMap::operator=(ShadowMap &&other) noexcept
{
    std::swap(m_FBO, other.m_FBO);
    std::swap(m_ShadowMap, other.m_ShadowMap);
    std::swap(m_ShadowWidth, other.m_ShadowWidth);
    std::swap(m_ShadowHeight, other.m_ShadowHeight);
    return *this;
}

Sald::Shader &Sald::ShadowMap::BeginPass(const glm::mat4 &lightTransform)
{
    Shader &shader = ShaderLibrary::Get(EngineShader::DirectionalShadow);
    shader.Bind();
    CreateFrameBuffer();
    shader.SetDirectionalLightTransform(lightTransform);
    return shader;
}

void Sald::ShadowMap::EndPass()
{
    DeleteFrameBuffer();
}

GLuint Sald::ShadowMap::GetShadowWidth() const
{
    return m_ShadowWidth;
}
GLuint Sald::ShadowMap::GetShadowHeight() const
{
    return m_ShadowHeight;
}
