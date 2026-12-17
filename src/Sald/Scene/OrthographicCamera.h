#pragma once
#include "Sald/Core/Core.h"

#include <glm/glm.hpp>

namespace Sald
{
    // Projection for Renderer2D: the region of the scene, in the app's own
    // units, that fills the framebuffer. Pass bottom > top for y pointing down.
    class OrthographicCamera
    {
    public:
        SALD_API OrthographicCamera(float left, float right, float bottom, float top,
                                    float nearPlane = -1.0f, float farPlane = 1.0f);

        SALD_API void SetProjection(float left, float right, float bottom, float top,
                                    float nearPlane = -1.0f, float farPlane = 1.0f);
        SALD_API const glm::mat4 &GetProjectionMatrix() const;

    private:
        glm::mat4 m_Projection = glm::mat4(1.0f);
    };
}
