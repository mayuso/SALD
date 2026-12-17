#pragma once
#include "Sald/Core/Core.h"
#include "Sald/Assets/AssetHandle.h"
#include "Sald/Core/Timestep.h"
#include "Sald/Light/Lights.h"
#include "Sald/Renderer/3D/Renderer3D.h"
#include "Sald/Scene/Camera.h"
#include "Sald/Scene/CameraController.h"
#include "Sald/Scene/Components.h"
#include "Sald/Scene/Entity.h"
#include "Sald/Scene/OrthographicCamera.h"

#include <entt/entity/registry.hpp>

#include <cstdint>
#include <optional>

namespace Sald
{
    class Skybox;

    // Scene-wide settings for the Renderer3D pass
    struct SceneEnvironment
    {
        // Drawn behind everything; empty: no sky (AssetManager::LoadSkybox)
        AssetHandle<Skybox> Sky;
        FogSettings Fog;
        // DirectionalTransform may be changed every frame (e.g. to follow the player)
        ShadowSettings Shadows;
    };

    // Optional entity-component layer over the renderers. A scene owns an EnTT
    // registry; CreateEntity returns a Sald::Entity, and components go on with
    // entity.Add<T>(...). Registry() is there for views and systems. Apps can
    // still call Renderer2D and Renderer3D directly instead, or as well.
    class Scene
    {
    public:
        SALD_API Scene();
        SALD_API ~Scene();

        // Entities made here are drawn and lit in creation order
        SALD_API Entity CreateEntity();
        SALD_API void DestroyEntity(Entity entity);
        SALD_API entt::registry &Registry();
        SALD_API const entt::registry &Registry() const;

        // The entity whose Camera the 3D pass uses; none: no 3D pass
        SALD_API void SetPrimaryCamera(Entity entity);
        SALD_API Entity GetPrimaryCamera();
        // Projection for Sprite entities; without one, sprites are not drawn
        SALD_API void SetSpriteCamera(const OrthographicCamera &camera);

        SALD_API SceneEnvironment &GetEnvironment();

        // Runs the systems: camera controllers
        SALD_API void OnUpdate(Timestep timestep);
        // Renderer3D scene from the primary camera (lights, MeshRenderers),
        // then a Renderer2D scene of the Sprites
        SALD_API void OnRender();

    private:
        void Render3D();
        void Render2D();

        entt::registry m_Registry;
        entt::entity m_PrimaryCamera = entt::null;
        std::optional<OrthographicCamera> m_SpriteCamera;
        SceneEnvironment m_Environment;
        uint64_t m_NextCreationOrder = 0;
    };
}
