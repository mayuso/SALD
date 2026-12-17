#pragma once

#include <glm/glm.hpp>

#include <cstddef>
#include <cstdint>

// Everything the engine shaders (SALD/src/Shaders) and the C++ side must agree
// on: light limits, uniform block bindings, texture units and the std140
// layout of the uniform blocks. The shaders get the light limits as #defines
// from this file (ShaderLibrary), so there is one copy of each value.
namespace Sald
{
    inline constexpr int MaxPointLights = 3;
    inline constexpr int MaxSpotLights = 3;
    // Textures one Renderer2D batch can use (sampler slots of the sprite
    // shader); fewer if the GPU has fewer texture units, see
    // ShaderLibrary::TextureSlots
    inline constexpr int MaxTextureSlots = 16;
    // Omni shadow slots: point lights first, then spot lights
    inline constexpr int MaxOmniShadows = MaxPointLights + MaxSpotLights;

    // Binding point of each uniform block
    enum class UniformBinding : uint32_t
    {
        Camera = 0, // CameraBlock.glsl
        Lights = 1, // LightsBlock.glsl
    };

    // Texture unit each engine shader samples from
    namespace TextureUnit
    {
        inline constexpr uint32_t Skybox = 0;
        // Sprite batch slot k samples unit Sprite + k: units 0 to
        // TextureSlots - 1, which the 3D renderer binds again every frame
        inline constexpr uint32_t Sprite = 0;
        inline constexpr uint32_t ObjectTexture = 1;
        inline constexpr uint32_t DirectionalShadow = 2;
        // Omni shadow slot k samples unit FirstOmniShadow + k
        inline constexpr uint32_t FirstOmniShadow = 3;
    }

    // What ShaderData::SetCamera takes
    struct CameraData
    {
        glm::mat4 View = glm::mat4(1.0f);
        glm::mat4 Projection = glm::mat4(1.0f);
        glm::vec3 EyePosition = glm::vec3(0.0f);
    };

    // C++ copies of the uniform blocks, byte for byte in std140 layout. Field
    // names are the GLSL names. std140: vec3 aligns to 16 bytes, a struct's
    // size rounds up to 16, and each element of a float array takes 16 bytes.
    // Shader checks these offsets against the driver's after linking.
    namespace Std140
    {
        struct Camera
        {
            glm::mat4 view = glm::mat4(1.0f);
            glm::mat4 projection = glm::mat4(1.0f);
            glm::vec3 eyePosition = glm::vec3(0.0f);
            float pad0 = 0.0f;
        };
        static_assert(sizeof(Camera) == 144);
        static_assert(offsetof(Camera, projection) == 64);
        static_assert(offsetof(Camera, eyePosition) == 128);

        struct Light
        {
            glm::vec3 color = glm::vec3(0.0f);
            float ambientIntensity = 0.0f;
            float diffuseIntensity = 0.0f;
            float pad0[3] = {};
        };
        static_assert(sizeof(Light) == 32);

        struct DirectionalLight
        {
            Light base;
            glm::vec3 direction = glm::vec3(0.0f);
            float pad0 = 0.0f;
        };
        static_assert(sizeof(DirectionalLight) == 48);
        static_assert(offsetof(DirectionalLight, direction) == 32);

        struct PointLight
        {
            Light base;
            glm::vec3 position = glm::vec3(0.0f);
            float constant = 0.0f;
            float linear = 0.0f;
            float exponent = 0.0f;
            float pad0[2] = {};
        };
        static_assert(sizeof(PointLight) == 64);
        static_assert(offsetof(PointLight, position) == 32);
        static_assert(offsetof(PointLight, constant) == 44);
        static_assert(offsetof(PointLight, exponent) == 52);

        struct SpotLight
        {
            PointLight base;
            glm::vec3 direction = glm::vec3(0.0f);
            float edge = 0.0f; // cosine of the cone's half angle
        };
        static_assert(sizeof(SpotLight) == 80);
        static_assert(offsetof(SpotLight, direction) == 64);
        static_assert(offsetof(SpotLight, edge) == 76);

        // Zero by default, like uniforms nobody has set
        struct Lights
        {
            glm::mat4 directionalLightTransform = glm::mat4(0.0f);
            DirectionalLight directionalLight;
            PointLight pointLights[MaxPointLights];
            SpotLight spotLights[MaxSpotLights];
            glm::vec4 omniShadowFarPlanes[MaxOmniShadows] = {}; // x only
            glm::vec3 fogColor = glm::vec3(0.0f);
            float fogDensity = 0.0f; // 0: no fog
            int32_t pointLightCount = 0;
            int32_t spotLightCount = 0;
            int32_t pad0[2] = {};
        };
        static_assert(offsetof(Lights, directionalLight) == 64);
        static_assert(offsetof(Lights, pointLights) == 112);
        static_assert(offsetof(Lights, spotLights) == 112 + 64 * MaxPointLights);
        static_assert(offsetof(Lights, omniShadowFarPlanes) == 304 + 80 * MaxSpotLights);
        static_assert(offsetof(Lights, fogColor) == 544 + 16 * MaxOmniShadows);
        static_assert(offsetof(Lights, fogDensity) == 652);
        static_assert(offsetof(Lights, pointLightCount) == 656);
        static_assert(offsetof(Lights, spotLightCount) == 660);
        static_assert(sizeof(Lights) == 672);
    }
}
