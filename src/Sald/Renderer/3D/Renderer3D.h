#pragma once
#include "Sald/Core/Core.h"

#include "Sald/Light/Lights.h"
#include "Sald/Renderer/Material.h"
#include "Sald/Renderer/Renderer.h"
#include "Sald/Scene/Camera.h"

#include <glm/glm.hpp>

#include <cstdint>
#include <optional>
#include <span>

namespace Sald
{
    class Mesh;
    class Model;
    class OmniShadowMap;
    class Shader;
    class Skybox;

    // Shadow maps Renderer3D keeps for a scene. It (re)creates them when these
    // values change.
    struct ShadowSettings
    {
        // Square directional shadow map size; 0: no directional shadow
        uint32_t DirectionalMapSize = 2048;
        // World space to the directional light's clip space; default:
        // Lighting::DirectionalLightTransform(Environment::Directional)
        std::optional<glm::mat4> DirectionalTransform;
        // Cube map size and depth range of each point and spot light's shadow
        uint32_t OmniMapSize = 1024;
        float OmniNearPlane = 0.01f;
        float OmniFarPlane = 100.0f;
    };

    // Lights, sky and fog of a Renderer3D scene. BeginScene copies the lights.
    struct Environment
    {
        DirectionalLight Directional;
        // At most MaxPointLights and MaxSpotLights (ShaderLayout.h); each gets
        // a shadow map
        std::span<const PointLight> PointLights;
        std::span<const SpotLight> SpotLights;
        // Drawn behind everything; nullptr: no sky. Must live until EndScene.
        const Skybox *Sky = nullptr;
        FogSettings Fog;
        ShadowSettings Shadows;
    };

    // Lit, shadowed 3D scenes with the engine's shaders. Usable in any app; a
    // Renderer2D scene can follow in the same frame as an overlay.
    class Renderer3D
    {
    public:
        SALD_API static void BeginScene(const Camera &camera, const Environment &environment);
        // Queues a draw; issues no GL calls. The mesh or model must live until
        // EndScene. A model draws with its own textures, a mesh with
        // material.Texture.
        SALD_API static void Submit(const Mesh &mesh, const Material &material, const glm::mat4 &transform);
        SALD_API static void Submit(const Model &model, const Material &material, const glm::mat4 &transform);
        // Draws the queued submissions: directional shadow pass, point and spot
        // light shadow passes, skybox, main pass. Sets the GL state it needs:
        // depth test and writes on, no blending, viewport over the framebuffer.
        SALD_API static void EndScene();

    private:
        friend class Renderer;
        // Need the GL context; called by Renderer::Init / Renderer::Shutdown
        static void Init();
        static void Shutdown();

        // Queued geometry only, for the shadow passes: the shadow shaders read
        // no material or texture
        static void DrawShadowCasters(Shader &shader);
        static void OmniShadowPass(OmniShadowMap &shadow, const glm::vec3 &lightPosition);
        // Queued submissions with their materials and textures, for the lit shader
        static void DrawSubmissions(Shader &shader);
    };
}
