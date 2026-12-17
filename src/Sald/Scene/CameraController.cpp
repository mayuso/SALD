#include "saldpch.h"
#include "Sald/Scene/CameraController.h"

#include "Sald/Core/Input.h"

#include <utility>

Sald::CameraController::CameraController(float moveSpeed, float turnSpeed)
    : m_MovementSpeed(moveSpeed), m_TurnSpeed(turnSpeed)
{
}

void Sald::CameraController::OnUpdate(Camera &camera, float deltaTime)
{
    if (m_MouseLookEnabled)
    {
        const glm::vec2 mouse = Input::GetMousePosition();
        // There is no previous position on the first update: measuring from (0, 0)
        // would swing the camera by wherever the cursor happens to be
        if (!m_HasMousePosition)
        {
            m_LastMousePosition = mouse;
            m_HasMousePosition = true;
        }
        glm::vec2 mouseMoveDelta = (mouse - m_LastMousePosition) * 0.01f;
        m_LastMousePosition = mouse;
        MouseControl(camera, mouseMoveDelta);
    }

    KeyControl(camera, deltaTime);
}

void Sald::CameraController::MouseControl(Camera &camera, glm::vec2 mouseMoveDelta) const
{
    mouseMoveDelta.x *= m_TurnSpeed;
    mouseMoveDelta.y *= -m_TurnSpeed;
    // SetRotation clamps the pitch to +-89.9
    camera.SetRotation(camera.GetYaw() + mouseMoveDelta.x, camera.GetPitch() + mouseMoveDelta.y);
}

void Sald::CameraController::KeyControl(Camera &camera, float deltaTime) const
{
    float velocity = m_MovementSpeed * deltaTime;
    if (Input::IsKeyPressed(Key::LeftShift))
        velocity *= m_RunMultiplier;

    const glm::vec3 front = camera.GetFront();
    glm::vec3 forward = front;
    glm::vec3 right = camera.GetRight();
    if (m_Mode == Mode::Walk)
    {
        // Looking up or down must not lift the walker off the ground or slow them down
        forward = glm::vec3(front.x, 0.0f, front.z);
        forward = glm::length(forward) > 0.0f ? glm::normalize(forward) : glm::vec3(0.0f, 0.0f, -1.0f);
        right = glm::normalize(glm::cross(forward, camera.GetWorldUp()));
    }

    glm::vec3 move(0.0f);
    if (Input::IsKeyPressed(Key::W) || Input::IsKeyPressed(Key::Up))
        move += forward;
    if (Input::IsKeyPressed(Key::S) || Input::IsKeyPressed(Key::Down))
        move -= forward;
    if (Input::IsKeyPressed(Key::A) || Input::IsKeyPressed(Key::Left))
        move -= right;
    if (Input::IsKeyPressed(Key::D) || Input::IsKeyPressed(Key::Right))
        move += right;

    // Normalised so moving diagonally is not faster than moving straight
    if (glm::length(move) > 0.0f)
    {
        const glm::vec3 position = camera.GetCameraPosition();
        glm::vec3 target = position + glm::normalize(move) * velocity;
        if (m_Mode == Mode::Walk && m_Collision)
            target = m_Collision(position, target);
        camera.SetPosition(target);
    }

    if (m_Mode == Mode::Walk)
        SnapToGround(camera);
}

void Sald::CameraController::SnapToGround(Camera &camera) const
{
    glm::vec3 position = camera.GetCameraPosition();
    float ground = m_GroundHeight ? m_GroundHeight(position.x, position.z) : 0.0f;
    position.y = ground + m_EyeHeight;
    camera.SetPosition(position);
}

void Sald::CameraController::SetMode(Mode mode)
{
    m_Mode = mode;
}

Sald::CameraController::Mode Sald::CameraController::GetMode() const
{
    return m_Mode;
}

void Sald::CameraController::SetGroundHeightFunction(GroundHeightFn groundHeight)
{
    m_GroundHeight = std::move(groundHeight);
}

void Sald::CameraController::SetCollisionFunction(CollisionFn collision)
{
    m_Collision = std::move(collision);
}

void Sald::CameraController::SetEyeHeight(float eyeHeight)
{
    m_EyeHeight = eyeHeight;
}

void Sald::CameraController::SetRunMultiplier(float multiplier)
{
    m_RunMultiplier = multiplier;
}

void Sald::CameraController::SetMouseLookEnabled(bool enabled)
{
    m_MouseLookEnabled = enabled;
    // Re-sample on the next update, otherwise the cursor travel while look was
    // off would be applied as one big turn
    m_HasMousePosition = false;
}
