#pragma once
#include "Sald/Core/Core.h"
#include "ShadowMap.h"

#include <vector>

namespace Sald
{
    // Distance cube map for a point or spot light's shadow. Owns the shadow
    // camera's near and far planes, so the projection and the distance the
    // lit shader compares against come from the same value.
    class OmniShadowMap : public ShadowMap
    {
    public:
        SALD_API OmniShadowMap(GLuint size, GLfloat nearPlane, GLfloat farPlane);

        // Starts rendering distances into this map from lightPosition: binds the
        // framebuffer and the engine's omni shadow shader, and returns that
        // shader for the scene's draw calls. End with EndPass.
        SALD_API Shader &BeginPass(const glm::vec3 &lightPosition);

        SALD_API void Read(GLenum textureUnit) const override;

        SALD_API GLfloat GetFarPlane() const;
        // View-projection of the six cube faces, as seen from lightPosition
        SALD_API std::vector<glm::mat4> CalculateFaceTransforms(const glm::vec3 &lightPosition) const;

    private:
        bool Init(GLuint width, GLuint height);

        GLfloat m_FarPlane = 0.0f;
        glm::mat4 m_Projection = glm::mat4(1.0f);
    };

}
