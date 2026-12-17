#include "saldpch.h"
#include "Sald/Scene/Camera.h"

#include <glm/gtc/matrix_transform.hpp>

Sald::Camera::Camera()
{
}

Sald::Camera::Camera(glm::vec3 position, glm::vec3 worldUp, float yaw, float pitch)
{
    m_Position = position;
    m_WorldUp = worldUp;
    m_Yaw = yaw;
    m_Pitch = pitch;
    m_Front = glm::vec3(0.0f, 0.0f, -1.0f);

    UpdateAxes();
}

void Sald::Camera::SetPosition(glm::vec3 position)
{
    m_Position = position;
}

void Sald::Camera::SetRotation(float yaw, float pitch)
{
    m_Yaw = yaw;
    m_Pitch = glm::clamp(pitch, -89.9f, 89.9f);
    UpdateAxes();
}

glm::vec3 Sald::Camera::GetCameraPosition() const
{
    return m_Position;
}

glm::vec3 Sald::Camera::GetCameraDirection() const
{
    return glm::normalize(m_Front);
}

float Sald::Camera::GetYaw() const
{
    return m_Yaw;
}

float Sald::Camera::GetPitch() const
{
    return m_Pitch;
}

glm::vec3 Sald::Camera::GetFront() const
{
    return m_Front;
}

glm::vec3 Sald::Camera::GetRight() const
{
    return m_Right;
}

glm::vec3 Sald::Camera::GetWorldUp() const
{
    return m_WorldUp;
}

glm::mat4 Sald::Camera::CalculateViewMatrix() const
{
    return glm::lookAt(m_Position, m_Position + m_Front, m_Up); // First person camera
}

void Sald::Camera::SetPerspective(float fovDegrees, float nearPlane, float farPlane)
{
    m_FovDegrees = fovDegrees;
    m_NearPlane = nearPlane;
    m_FarPlane = farPlane;
}

glm::mat4 Sald::Camera::GetProjectionMatrix(float aspectRatio) const
{
    return glm::perspective(glm::radians(m_FovDegrees), aspectRatio, m_NearPlane, m_FarPlane);
}

void Sald::Camera::UpdateAxes()
{
    m_Front.x = cos(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
    m_Front.y = sin(glm::radians(m_Pitch));
    m_Front.z = sin(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
    m_Front = glm::normalize(m_Front);

    m_Right = glm::normalize(glm::cross(m_Front, m_WorldUp));
    m_Up = glm::normalize(glm::cross(m_Right, m_Front));
}
