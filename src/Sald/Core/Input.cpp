#include "saldpch.h"
#include "Sald/Core/Input.h"

#include "Sald/Core/Application.h"
#include <GLFW/glfw3.h>

#include <array>
#include <cmath>

namespace
{
    struct KeyState
    {
        bool PressPending = false; // pressed since the last BeginFrame
        bool Pressed = false;      // pressed for this frame
        bool Down = false;
        // Seconds held, at this frame and at the one before
        float Held = 0.0f, PreviousHeld = 0.0f;
    };

    std::array<KeyState, GLFW_KEY_LAST + 1> s_Keys;

    // Repeats due after holding a key for `held` seconds
    float RepeatCount(float held, float delay, float interval)
    {
        return held < delay ? 0.0f : 1.0f + std::floor((held - delay) / interval);
    }
}

// Capture mode (--screenshot) ignores the keyboard and mouse, so the camera
// does not turn when the cursor moves and two runs render the same frames
static bool IsInputIgnored()
{
    return Sald::Application::GetInstance().GetOptions().IsCaptureMode();
}

bool Sald::Input::IsKeyPressed(const KeyCode key)
{
    if (IsInputIgnored())
        return false;
    auto *window = static_cast<GLFWwindow *>(Application::GetInstance().GetWindow()->GetWindow());
    auto state = glfwGetKey(window, static_cast<int32_t>(key));
    return state == GLFW_PRESS;
}

bool Sald::Input::WasKeyPressed(const KeyCode key)
{
    return key < s_Keys.size() && s_Keys[key].Pressed;
}

bool Sald::Input::IsKeyRepeating(const KeyCode key, float delay, float interval)
{
    if (key >= s_Keys.size())
        return false;
    const KeyState &state = s_Keys[key];
    if (state.Pressed)
        return true;
    if (!state.Down)
        return false;
    if (interval <= 0.0f) // every frame
        return state.Held >= delay;
    return RepeatCount(state.Held, delay, interval) > RepeatCount(state.PreviousHeld, delay, interval);
}

void Sald::Input::OnKeyPressed(const KeyCode key)
{
    if (key >= s_Keys.size()) // keys GLFW does not know
        return;
    s_Keys[key].PressPending = true;
    s_Keys[key].Down = true;
}

void Sald::Input::OnKeyReleased(const KeyCode key)
{
    if (key < s_Keys.size())
        s_Keys[key].Down = false;
}

void Sald::Input::BeginFrame(float deltaTime)
{
    for (KeyState &state : s_Keys)
    {
        state.Pressed = state.PressPending;
        state.PressPending = false;
        if (state.Pressed)
        {
            state.Held = state.PreviousHeld = 0.0f;
        }
        else if (state.Down)
        {
            state.PreviousHeld = state.Held;
            state.Held += deltaTime;
        }
    }
}

bool Sald::Input::IsMouseButtonPressed(const MouseCode button)
{
    if (IsInputIgnored())
        return false;
    auto *window = static_cast<GLFWwindow *>(Application::GetInstance().GetWindow()->GetWindow());
    auto state = glfwGetMouseButton(window, static_cast<int32_t>(button));
    return state == GLFW_PRESS;
}

glm::vec2 Sald::Input::GetMousePosition()
{
    if (IsInputIgnored())
        return {0.0f, 0.0f};
    auto *window = static_cast<GLFWwindow *>(Application::GetInstance().GetWindow()->GetWindow());
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);

    return {(float)xpos, (float)ypos};
}

float Sald::Input::GetMouseX()
{
    return GetMousePosition().x;
}

float Sald::Input::GetMouseY()
{
    return GetMousePosition().y;
}