#pragma once

#include <glm/glm.hpp>

namespace Sald
{
    // Lights are plain data: build them with designated initializers, keep
    // them wherever suits the app, and hand them to Lighting::Apply each frame.
    // Shadow maps are separate objects (ShadowMap, OmniShadowMap).
    //
    //   Sald::PointLight lamp{.Color = {1.0f, 0.8f, 0.6f}, .DiffuseIntensity = 1.0f,
    //                         .Position = {0.0f, 2.0f, 0.0f}, .Linear = 0.2f};

    struct DirectionalLight
    {
        glm::vec3 Color = glm::vec3(1.0f);
        float AmbientIntensity = 1.0f;
        float DiffuseIntensity = 0.0f;
        // The way the light travels, towards the scene; any length
        glm::vec3 Direction = glm::vec3(0.0f, -1.0f, 0.0f);
    };

    // Light falls off as 1 / (Constant + Linear * d + Exponent * d^2)
    struct PointLight
    {
        glm::vec3 Color = glm::vec3(1.0f);
        float AmbientIntensity = 1.0f;
        float DiffuseIntensity = 0.0f;
        glm::vec3 Position = glm::vec3(0.0f);
        float Constant = 1.0f;
        float Linear = 0.0f;
        float Exponent = 0.0f;
    };

    // A point light limited to a cone around Direction
    struct SpotLight
    {
        glm::vec3 Color = glm::vec3(1.0f);
        float AmbientIntensity = 1.0f;
        float DiffuseIntensity = 0.0f;
        glm::vec3 Position = glm::vec3(0.0f);
        float Constant = 1.0f;
        float Linear = 0.0f;
        float Exponent = 0.0f;
        // Normalized
        glm::vec3 Direction = glm::vec3(0.0f, -1.0f, 0.0f);
        // Half angle of the cone, in degrees
        float EdgeDegrees = 0.0f;
        // Off: gives no light (keeps its shadow map)
        bool Enabled = true;
    };

    // Exponential-squared distance fog
    struct FogSettings
    {
        glm::vec3 Color = glm::vec3(0.0f);
        float Density = 0.0f; // 0: no fog
    };
}
