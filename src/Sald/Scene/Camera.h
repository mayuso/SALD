#pragma once
#include "Sald/Core/Core.h"

#include <glm/glm.hpp>

namespace Sald
{
    // A perspective camera: where it is, where it looks (yaw and pitch) and its
    // projection. It reads no input; CameraController moves it.
    class Camera
    {
    public:
        SALD_API Camera();
        // Degrees; yaw -90 looks down -Z
        SALD_API Camera(glm::vec3 position, glm::vec3 worldUp, float yaw, float pitch);

        SALD_API void SetPosition(glm::vec3 position);
        // Degrees; yaw -90 looks down -Z, pitch is clamped to +-89.9
        SALD_API void SetRotation(float yaw, float pitch);

        SALD_API glm::vec3 GetCameraPosition() const;
        // Normalized view direction
        SALD_API glm::vec3 GetCameraDirection() const;
        SALD_API float GetYaw() const;
        SALD_API float GetPitch() const;
        // The camera's axes, as kept after the last rotation
        SALD_API glm::vec3 GetFront() const;
        SALD_API glm::vec3 GetRight() const;
        SALD_API glm::vec3 GetWorldUp() const;

        SALD_API glm::mat4 CalculateViewMatrix() const;

        // Perspective projection; Renderer3D supplies the aspect ratio of the
        // framebuffer each frame. Defaults: 60 degrees, 0.1 to 100.
        SALD_API void SetPerspective(float fovDegrees, float nearPlane, float farPlane);
        SALD_API glm::mat4 GetProjectionMatrix(float aspectRatio) const;

    private:
        glm::vec3 m_Position = {0.0f, 0.0f, 0.0f};
        glm::vec3 m_Front = {0.0f, 0.0f, -1.0f};
        glm::vec3 m_Up = {0.0f, 1.0f, 0.0f};
        glm::vec3 m_Right = {1.0f, 0.0f, 0.0f};
        glm::vec3 m_WorldUp = {0.0f, 1.0f, 0.0f};

        float m_Yaw = -90.0f, m_Pitch = 0.0f; // looks down -Z, matching m_Front

        float m_FovDegrees = 60.0f, m_NearPlane = 0.1f, m_FarPlane = 100.0f;

        void UpdateAxes();
    };

}
