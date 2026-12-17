// OpenGL implementation of Sald::Shader: compiling and linking, the engine
// interface set up after linking (uniform block bindings, sampler units,
// engine uniform locations, std140 layout check) and setting uniforms.
#include "saldpch.h"
#include "Sald/Renderer/Shader.h"

#include "Sald/Core/Log.h"
#include "Sald/Renderer/ShaderLayout.h"

#include <algorithm>
#include <cstddef>
#include <string>
#include <string_view>

namespace {
// Names of Shader::EngineUniform, in the same order
constexpr const char *kEngineUniformNames[] = {
    "model",
    "normalMatrix",
    "material.specularIntensity",
    "material.shininess",
    "directionalLightTransform",
    "lightPos",
    "farPlane",
    "lightMatrices",
};

struct BlockMember {
  const char *Name;
  size_t Offset;
};

// Members whose std140 offsets must match ShaderLayout.h; the [1] entries
// check the array strides
using namespace Sald::Std140;
constexpr size_t kPoint1 = offsetof(Lights, pointLights) + sizeof(PointLight);
constexpr size_t kSpot1 = offsetof(Lights, spotLights) + sizeof(SpotLight);
const BlockMember kCameraMembers[] = {
    {"view", offsetof(Camera, view)},
    {"projection", offsetof(Camera, projection)},
    {"eyePosition", offsetof(Camera, eyePosition)},
};
const BlockMember kLightsMembers[] = {
    {"directionalLightTransform", offsetof(Lights, directionalLightTransform)},
    {"directionalLight.base.color", offsetof(Lights, directionalLight)},
    {"directionalLight.base.ambientIntensity",
     offsetof(Lights, directionalLight) + offsetof(Light, ambientIntensity)},
    {"directionalLight.base.diffuseIntensity",
     offsetof(Lights, directionalLight) + offsetof(Light, diffuseIntensity)},
    {"directionalLight.direction",
     offsetof(Lights, directionalLight) + offsetof(DirectionalLight, direction)},
    {"pointLights[0].base.color", offsetof(Lights, pointLights)},
    {"pointLights[0].position",
     offsetof(Lights, pointLights) + offsetof(PointLight, position)},
    {"pointLights[0].constant",
     offsetof(Lights, pointLights) + offsetof(PointLight, constant)},
    {"pointLights[0].linear",
     offsetof(Lights, pointLights) + offsetof(PointLight, linear)},
    {"pointLights[0].exponent",
     offsetof(Lights, pointLights) + offsetof(PointLight, exponent)},
    {"pointLights[1].position", kPoint1 + offsetof(PointLight, position)},
    {"spotLights[0].base.base.color", offsetof(Lights, spotLights)},
    {"spotLights[0].base.position",
     offsetof(Lights, spotLights) + offsetof(PointLight, position)},
    {"spotLights[0].direction",
     offsetof(Lights, spotLights) + offsetof(SpotLight, direction)},
    {"spotLights[0].edge",
     offsetof(Lights, spotLights) + offsetof(SpotLight, edge)},
    {"spotLights[1].edge", kSpot1 + offsetof(SpotLight, edge)},
    {"omniShadowFarPlanes[0]", offsetof(Lights, omniShadowFarPlanes)},
    {"fogColor", offsetof(Lights, fogColor)},
    {"fogDensity", offsetof(Lights, fogDensity)},
    {"pointLightCount", offsetof(Lights, pointLightCount)},
    {"spotLightCount", offsetof(Lights, spotLightCount)},
};

template <size_t N>
void CheckMembers(GLuint program, const char *blockName,
                  const BlockMember (&members)[N]) {
  for (const BlockMember &member : members) {
    GLuint index = GL_INVALID_INDEX;
    glGetUniformIndices(program, 1, &member.Name, &index);
    if (index == GL_INVALID_INDEX) {
      SALD_CORE_ERROR("Uniform block {0} has no member {1}", blockName,
                      member.Name);
      continue;
    }
    GLint offset = -1;
    glGetActiveUniformsiv(program, 1, &index, GL_UNIFORM_OFFSET, &offset);
    if (offset != static_cast<GLint>(member.Offset))
      SALD_CORE_ERROR("Uniform block {0}: {1} is at byte {2}, ShaderLayout.h "
                      "expects {3}",
                      blockName, member.Name, offset, member.Offset);
  }
}
} // namespace

void Sald::Shader::Bind() { glUseProgram(m_RendererID); }

void Sald::Shader::ClearShader() {
  if (m_RendererID != 0) {
    glDeleteProgram(m_RendererID);
    m_RendererID = 0;
  }
}

void Sald::Shader::CompileShader(const char *vertexCode,
                                 const char *geometryCode,
                                 const char *fragmentCode) {
  m_RendererID = glCreateProgram();
  if (!m_RendererID) {
    SALD_CORE_ERROR("Error creating shader program!");
    return;
  }

  AddShader(m_RendererID, vertexCode, GL_VERTEX_SHADER);
  if (geometryCode)
    AddShader(m_RendererID, geometryCode, GL_GEOMETRY_SHADER);
  AddShader(m_RendererID, fragmentCode, GL_FRAGMENT_SHADER);

  CompileProgram();
}

void Sald::Shader::Validate() {
  GLint result = 0;
  GLchar eLog[1024] = {0};
  glValidateProgram(m_RendererID);
  glGetProgramiv(m_RendererID, GL_VALIDATE_STATUS, &result);
  if (!result) {
    glGetProgramInfoLog(m_RendererID, sizeof(eLog), NULL, eLog);
    SALD_CORE_ERROR("Error validating program: '{0}'", eLog);
    return;
  }
}

void Sald::Shader::CompileProgram() {
  GLint result = 0;
  GLchar eLog[1024] = {0};

  glLinkProgram(m_RendererID);
  glGetProgramiv(m_RendererID, GL_LINK_STATUS, &result);
  if (!result) {
    glGetProgramInfoLog(m_RendererID, sizeof(eLog), NULL, eLog);
    SALD_CORE_ERROR("Error linking program: '{0}'", eLog);
    return;
  }

  SetUpEngineInterface();
}

void Sald::Shader::AddShader(GLuint theProgram, const char *shaderCode,
                             GLenum shaderType) {
  GLuint theShader = glCreateShader(shaderType);

  const GLchar *theCode[1];
  theCode[0] = shaderCode;

  GLint codeLength[1];
  codeLength[0] = strlen(shaderCode);

  glShaderSource(theShader, 1, theCode, codeLength);
  glCompileShader(theShader);

  GLint result = 0;
  GLchar eLog[1024] = {0};

  glGetShaderiv(theShader, GL_COMPILE_STATUS, &result);
  if (!result) {
    glGetShaderInfoLog(theShader, sizeof(eLog), NULL, eLog);
    SALD_CORE_ERROR("Error compiling the {0} shader: '{1}'", shaderType, eLog);
    glDeleteShader(theShader);
    return;
  }

  glAttachShader(theProgram, theShader);
  // Only flags it: the shader object lives on until the program that it is
  // attached to is deleted
  glDeleteShader(theShader);
}

void Sald::Shader::SetUpEngineInterface() {
  // Uniform blocks: GLSL 3.30 has no layout(binding = N)
  GLuint cameraBlock = glGetUniformBlockIndex(m_RendererID, "Camera");
  if (cameraBlock != GL_INVALID_INDEX) {
    glUniformBlockBinding(m_RendererID, cameraBlock,
                          static_cast<GLuint>(UniformBinding::Camera));
    CheckBlockLayout("Camera", sizeof(Std140::Camera));
  }
  GLuint lightsBlock = glGetUniformBlockIndex(m_RendererID, "Lights");
  if (lightsBlock != GL_INVALID_INDEX) {
    glUniformBlockBinding(m_RendererID, lightsBlock,
                          static_cast<GLuint>(UniformBinding::Lights));
    CheckBlockLayout("Lights", sizeof(Std140::Lights));
  }

  // Samplers keep their texture unit for the program's whole life
  GLint previousProgram = 0;
  glGetIntegerv(GL_CURRENT_PROGRAM, &previousProgram);
  glUseProgram(m_RendererID);
  auto setSampler = [this](const char *name, GLuint unit) {
    GLint location = glGetUniformLocation(m_RendererID, name);
    if (location != -1)
      glUniform1i(location, static_cast<GLint>(unit));
  };
  setSampler("theTexture", TextureUnit::ObjectTexture);
  setSampler("directionalShadowMap", TextureUnit::DirectionalShadow);
  setSampler("skybox", TextureUnit::Skybox);
  // Sprite batch slots; slots beyond the GPU's count are not in the shader
  for (int slot = 0; slot < MaxTextureSlots; slot++) {
    std::string name = "images[" + std::to_string(slot) + "]";
    setSampler(name.c_str(), TextureUnit::Sprite + slot);
  }
  for (int slot = 0; slot < MaxOmniShadows; slot++) {
    std::string name = "omniShadowMaps[" + std::to_string(slot) + "]";
    setSampler(name.c_str(), TextureUnit::FirstOmniShadow + slot);
  }
  glUseProgram(static_cast<GLuint>(previousProgram));

  for (int i = 0; i < EngineUniformCount; i++)
    m_EngineUniforms[i] =
        glGetUniformLocation(m_RendererID, kEngineUniformNames[i]);
}

void Sald::Shader::CheckBlockLayout(const char *blockName, size_t cppSize) {
  GLuint block = glGetUniformBlockIndex(m_RendererID, blockName);
  GLint size = 0;
  glGetActiveUniformBlockiv(m_RendererID, block, GL_UNIFORM_BLOCK_DATA_SIZE,
                            &size);
  if (size < 0 || static_cast<size_t>(size) > cppSize)
    SALD_CORE_ERROR("Uniform block {0} is {1} bytes, larger than the {2} of "
                    "ShaderLayout.h",
                    blockName, size, cppSize);

  if (std::string_view(blockName) == "Camera")
    CheckMembers(m_RendererID, blockName, kCameraMembers);
  else
    CheckMembers(m_RendererID, blockName, kLightsMembers);
}

void Sald::Shader::SetModel(const glm::mat4 &model) {
  if (m_EngineUniforms[Model] != -1)
    glUniformMatrix4fv(m_EngineUniforms[Model], 1, GL_FALSE,
                       glm::value_ptr(model));
}
void Sald::Shader::SetNormalMatrix(const glm::mat4 &normalMatrix) {
  if (m_EngineUniforms[NormalMatrix] != -1)
    glUniformMatrix4fv(m_EngineUniforms[NormalMatrix], 1, GL_FALSE,
                       glm::value_ptr(normalMatrix));
}
void Sald::Shader::SetMaterial(const Material &material) {
  if (m_EngineUniforms[MaterialSpecularIntensity] != -1)
    glUniform1f(m_EngineUniforms[MaterialSpecularIntensity],
                material.SpecularIntensity);
  if (m_EngineUniforms[MaterialShininess] != -1)
    glUniform1f(m_EngineUniforms[MaterialShininess], material.Shininess);
}
void Sald::Shader::SetDirectionalLightTransform(const glm::mat4 &lightTransform) {
  if (m_EngineUniforms[DirectionalLightTransform] != -1)
    glUniformMatrix4fv(m_EngineUniforms[DirectionalLightTransform], 1,
                       GL_FALSE, glm::value_ptr(lightTransform));
}
void Sald::Shader::SetOmniShadowPass(const glm::vec3 &lightPosition,
                                     GLfloat farPlane,
                                     const std::vector<glm::mat4> &faceMatrices) {
  if (m_EngineUniforms[OmniLightPosition] != -1)
    glUniform3f(m_EngineUniforms[OmniLightPosition], lightPosition.x,
                lightPosition.y, lightPosition.z);
  if (m_EngineUniforms[OmniFarPlane] != -1)
    glUniform1f(m_EngineUniforms[OmniFarPlane], farPlane);
  // glm::mat4 is 16 tightly packed floats, so the vector is one float array
  GLsizei count = static_cast<GLsizei>(std::min<size_t>(faceMatrices.size(), 6));
  if (m_EngineUniforms[OmniLightMatrices] != -1 && count > 0)
    glUniformMatrix4fv(m_EngineUniforms[OmniLightMatrices], count, GL_FALSE,
                       glm::value_ptr(faceMatrices[0]));
}
