#pragma once
#include "Sald/Core/Core.h"
#include "Sald/Scene/Camera.h"

#include <glm/glm.hpp>

#include <functional>

namespace Sald
{
    // Moves a Camera from the keyboard (WASD or arrows, Left Shift runs) and
    // the mouse. Usable on its own or as a Scene component.
    class CameraController
    {
    public:
        // Fly: moves along the view direction (free camera).
        // Walk: moves on the ground plane and keeps the eye at a fixed height
        // above the ground returned by the ground height function.
        enum class Mode
        {
            Fly,
            Walk
        };

        // Ground height (world Y) at world position (x, z)
        using GroundHeightFn = std::function<float(float x, float z)>;
        // Where a move from `from` to `to` may end; return `to` when nothing is in the way
        using CollisionFn = std::function<glm::vec3(const glm::vec3 &from, const glm::vec3 &to)>;

        // moveSpeed in units per second, turnSpeed in degrees per 100 pixels
        // of mouse travel
        SALD_API CameraController(float moveSpeed = 4.0f, float turnSpeed = 10.0f);

        // Turns (mouse look) and moves (keys) the camera. In walk mode it also
        // puts the eye on the ground, from the first update after switching.
        SALD_API void OnUpdate(Camera &camera, float deltaTime);

        SALD_API void SetMode(Mode mode);
        SALD_API Mode GetMode() const;
        SALD_API void SetGroundHeightFunction(GroundHeightFn groundHeight);
        SALD_API void SetCollisionFunction(CollisionFn collision);
        SALD_API void SetEyeHeight(float eyeHeight);
        // Speed multiplier while Left Shift is held
        SALD_API void SetRunMultiplier(float multiplier);
        // Off while the cursor is free, so moving it over the window does not turn the camera
        SALD_API void SetMouseLookEnabled(bool enabled);

    private:
        float m_MovementSpeed = 4.0f, m_TurnSpeed = 10.0f;
        float m_RunMultiplier = 2.0f;

        Mode m_Mode = Mode::Fly;
        GroundHeightFn m_GroundHeight;
        CollisionFn m_Collision;
        float m_EyeHeight = 1.7f;

        bool m_MouseLookEnabled = true;
        glm::vec2 m_LastMousePosition = {0.0f, 0.0f};
        // False until the first update has sampled the cursor
        bool m_HasMousePosition = false;

        void MouseControl(Camera &camera, glm::vec2 mouseMoveDelta) const;
        void KeyControl(Camera &camera, float deltaTime) const;
        void SnapToGround(Camera &camera) const;
    };
}
