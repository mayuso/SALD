#include "saldpch.h"
#include "Sald/Scene/OrthographicCamera.h"

#include <glm/gtc/matrix_transform.hpp>

Sald::OrthographicCamera::OrthographicCamera(float left, float right, float bottom, float top,
                                             float nearPlane, float farPlane)
{
    SetProjection(left, right, bottom, top, nearPlane, farPlane);
}

void Sald::OrthographicCamera::SetProjection(float left, float right, float bottom, float top,
                                             float nearPlane, float farPlane)
{
    m_Projection = glm::ortho(left, right, bottom, top, nearPlane, farPlane);
}

const glm::mat4 &Sald::OrthographicCamera::GetProjectionMatrix() const
{
    return m_Projection;
}
