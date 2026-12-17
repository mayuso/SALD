#pragma once
#include "Sald/Core/Core.h"
#include "Sald/Assets/AssetHandle.h"
#include "Sald/Renderer/Material.h"

#include <glm/glm.hpp>

#include <cstdint>
#include <optional>

// Components of a Sald::Scene. The others are engine types used as they are:
// Sald::Camera and Sald::CameraController (Scene/), Sald::DirectionalLight,
// Sald::PointLight and Sald::SpotLight (Light/Lights.h). Lights carry their
// own position and direction; they ignore Transform.
namespace Sald
{
    class Mesh;
    class Model;
    class Texture;

    // Where an entity is. The matrix is translate * rotate (Y, then X, then Z)
    // * scale, unless Matrix is set, which replaces all three.
    struct Transform
    {
        glm::vec3 Translation = glm::vec3(0.0f);
        // Degrees about each axis
        glm::vec3 Rotation = glm::vec3(0.0f);
        glm::vec3 Scale = glm::vec3(1.0f);
        // For transforms that are not translate * rotate * scale (e.g. an orbit)
        std::optional<glm::mat4> Matrix;

        SALD_API glm::mat4 GetMatrix() const;
    };

    // Drawn by Renderer3D with the entity's Transform. Set exactly one of Mesh
    // and Model. The component shares ownership of them (and of the material's
    // texture), so the app need not keep them. A model uses its own textures.
    struct MeshRenderer
    {
        AssetHandle<Sald::Mesh> Mesh;
        AssetHandle<Sald::Model> Model;
        Sald::Material Material;
    };

    // A Renderer2D quad: Transform's Translation.xy is the corner with the
    // smallest x and y, Scale.xy the size, Rotation.z the rotation in degrees
    // about the centre. Texture empty: plain white.
    struct Sprite
    {
        AssetHandle<Sald::Texture> Texture;
        glm::vec4 Tint = glm::vec4(1.0f);
    };

    // Added by Scene::CreateEntity: draw and light order follows creation order
    struct CreationOrder
    {
        uint64_t Value = 0;
    };
}
