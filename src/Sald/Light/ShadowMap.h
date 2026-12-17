#pragma once
#include "Sald/Core/Core.h"

#include <glad/glad.h>
#include <glm/glm.hpp>

namespace Sald
{
    class Shader;

    // Depth texture and framebuffer for a directional light's shadow
    class ShadowMap
    {
    public:
        SALD_API ShadowMap(GLuint width, GLuint height);
        SALD_API virtual ~ShadowMap();

        // Owns GL objects: moves, does not copy
        ShadowMap(const ShadowMap &) = delete;
        ShadowMap &operator=(const ShadowMap &) = delete;
        SALD_API ShadowMap(ShadowMap &&other) noexcept;
        SALD_API ShadowMap &operator=(ShadowMap &&other) noexcept;

        // Starts rendering depth into this map from the light's view: binds the
        // framebuffer and the engine's directional shadow shader, and returns
        // that shader for the scene's draw calls. End with EndPass.
        SALD_API Shader &BeginPass(const glm::mat4 &lightTransform);
        SALD_API void EndPass();

        SALD_API virtual void Read(GLenum textureUnit) const;

        SALD_API void CreateFrameBuffer();
        SALD_API void DeleteFrameBuffer();

        SALD_API GLuint GetShadowWidth() const;
        SALD_API GLuint GetShadowHeight() const;

    protected:
        // For OmniShadowMap, which creates its own (cube) texture
        ShadowMap() = default;

        GLuint m_FBO = 0, m_ShadowMap = 0;
        GLuint m_ShadowWidth = 0, m_ShadowHeight = 0;

    private:
        bool Init(GLuint width, GLuint height);
    };

}
