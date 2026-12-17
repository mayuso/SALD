#pragma once
#include "Sald/Core/Core.h"
#include "Sald/Renderer/Material.h"

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <array>
#include <string>
#include <vector>

namespace Sald {
class Shader {
public:
  SALD_API Shader();
  SALD_API ~Shader();

  // Empty geometrySource: no geometry stage
  SALD_API void CreateFromSource(const std::string &vertexSource,
                                 const std::string &geometrySource,
                                 const std::string &fragmentSource);
  SALD_API void Validate();

  SALD_API void Bind();
  SALD_API void ClearShader();

  // Uniforms of the engine shaders (SALD/src/Shaders), outside the uniform
  // blocks. Each does nothing on a shader without that uniform, so one draw
  // function can serve the lit and the shadow passes.
  SALD_API void SetModel(const glm::mat4 &model);
  SALD_API void SetNormalMatrix(const glm::mat4 &normalMatrix);
  SALD_API void SetMaterial(const Material &material);
  // Directional shadow pass: world space to the light's clip space
  SALD_API void SetDirectionalLightTransform(const glm::mat4 &lightTransform);
  // Omni shadow pass: light position, the far plane depths are divided by,
  // and the six cube face view-projection matrices
  SALD_API void SetOmniShadowPass(const glm::vec3 &lightPosition,
                                  GLfloat farPlane,
                                  const std::vector<glm::mat4> &faceMatrices);

private:
  enum EngineUniform {
    Model,
    NormalMatrix,
    MaterialSpecularIntensity,
    MaterialShininess,
    DirectionalLightTransform,
    OmniLightPosition,
    OmniFarPlane,
    OmniLightMatrices,
    EngineUniformCount
  };

  GLuint m_RendererID;
  // Looked up once after linking; -1 where this shader has no such uniform
  std::array<GLint, EngineUniformCount> m_EngineUniforms{};

  // After linking: attach the uniform blocks to their binding points, point
  // the samplers at their texture units, look up the engine uniforms
  void SetUpEngineInterface();
  void CheckBlockLayout(const char *blockName, size_t cppSize);

  void CompileShader(const char *vertexCode, const char *geometryCode,
                     const char *fragmentCode);
  void AddShader(GLuint theProgram, const char *shaderCode, GLenum shaderType);
  void CompileProgram();
};
} // namespace Sald