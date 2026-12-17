#include "saldpch.h"
#include "OmniShadowMap.h"

#include "Sald/Core/Log.h"
#include "Sald/Renderer/ShaderLibrary.h"

// Creating and binding the cube map: Platform/OpenGL/OpenGLShadowMap.cpp

#include <glm/gtc/matrix_transform.hpp>

Sald::OmniShadowMap::OmniShadowMap(GLuint size, GLfloat nearPlane, GLfloat farPlane)
    : m_FarPlane(farPlane)
{
    Init(size, size);
    float aspect = (float)size / (float)size;
    m_Projection = glm::perspective(glm::radians(90.f), aspect, nearPlane, farPlane);
}

Sald::Shader &Sald::OmniShadowMap::BeginPass(const glm::vec3 &lightPosition)
{
    Shader &shader = ShaderLibrary::Get(EngineShader::OmniShadow);
    shader.Bind();
    CreateFrameBuffer();
    shader.SetOmniShadowPass(lightPosition, m_FarPlane, CalculateFaceTransforms(lightPosition));
    return shader;
}

GLfloat Sald::OmniShadowMap::GetFarPlane() const
{
    return m_FarPlane;
}

std::vector<glm::mat4> Sald::OmniShadowMap::CalculateFaceTransforms(const glm::vec3 &position) const
{
    std::vector<glm::mat4> lightTransforms;
    lightTransforms.reserve(6);
    lightTransforms.push_back(m_Projection *
                              glm::lookAt(position, position + glm::vec3(1.0, 0.0, 0.0), glm::vec3(0.0, -1.0, 0.0)));
    lightTransforms.push_back(m_Projection *
                              glm::lookAt(position, position + glm::vec3(-1.0, 0.0, 0.0), glm::vec3(0.0, -1.0, 0.0)));
    lightTransforms.push_back(m_Projection *
                              glm::lookAt(position, position + glm::vec3(0.0, 1.0, 0.0), glm::vec3(0.0, 0.0, 1.0)));
    lightTransforms.push_back(m_Projection *
                              glm::lookAt(position, position + glm::vec3(0.0, -1.0, 0.0), glm::vec3(0.0, 0.0, -1.0)));
    lightTransforms.push_back(m_Projection *
                              glm::lookAt(position, position + glm::vec3(0.0, 0.0, 1.0), glm::vec3(0.0, -1.0, 0.0)));
    lightTransforms.push_back(m_Projection *
                              glm::lookAt(position, position + glm::vec3(0.0, 0.0, -1.0), glm::vec3(0.0, -1.0, 0.0)));

    return lightTransforms;
}
