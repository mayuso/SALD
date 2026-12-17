#include "saldpch.h"
#include "Sald/Scene/Scene.h"

#include "Sald/Core/Log.h"
#include "Sald/Renderer/2D/Renderer2D.h"
#include "Sald/Scene/SceneSystems.h"

#include <algorithm>
#include <limits>
#include <utility>
#include <vector>

namespace
{
    // Entities with Component in creation order; ones not made by
    // Scene::CreateEntity come last
    template <typename Component>
    std::vector<entt::entity> InCreationOrder(const entt::registry &registry)
    {
        std::vector<std::pair<uint64_t, entt::entity>> entries;
        for (entt::entity entity : registry.view<Component>())
        {
            const Sald::CreationOrder *order = registry.try_get<Sald::CreationOrder>(entity);
            entries.emplace_back(order ? order->Value : std::numeric_limits<uint64_t>::max(), entity);
        }
        std::stable_sort(entries.begin(), entries.end(),
                         [](const auto &a, const auto &b) { return a.first < b.first; });

        std::vector<entt::entity> entities;
        entities.reserve(entries.size());
        for (const auto &entry : entries)
            entities.push_back(entry.second);
        return entities;
    }

    Sald::Transform TransformOf(const entt::registry &registry, entt::entity entity)
    {
        const Sald::Transform *transform = registry.try_get<Sald::Transform>(entity);
        return transform ? *transform : Sald::Transform{};
    }
}

Sald::Scene::Scene()
{
}

Sald::Scene::~Scene()
{
}

Sald::Entity Sald::Scene::CreateEntity()
{
    const entt::entity entity = m_Registry.create();
    m_Registry.emplace<CreationOrder>(entity, m_NextCreationOrder++);
    return Entity(entity, m_Registry);
}

void Sald::Scene::DestroyEntity(Entity entity)
{
    if (entity.GetHandle() == m_PrimaryCamera)
        m_PrimaryCamera = entt::null;
    m_Registry.destroy(entity.GetHandle());
}

entt::registry &Sald::Scene::Registry()
{
    return m_Registry;
}

const entt::registry &Sald::Scene::Registry() const
{
    return m_Registry;
}

void Sald::Scene::SetPrimaryCamera(Entity entity)
{
    m_PrimaryCamera = entity.GetHandle();
}

Sald::Entity Sald::Scene::GetPrimaryCamera()
{
    if (m_PrimaryCamera == entt::null)
        return {};
    return Entity(m_PrimaryCamera, m_Registry);
}

void Sald::Scene::SetSpriteCamera(const OrthographicCamera &camera)
{
    m_SpriteCamera = camera;
}

Sald::SceneEnvironment &Sald::Scene::GetEnvironment()
{
    return m_Environment;
}

void Sald::Scene::OnUpdate(Timestep timestep)
{
    SceneSystems::UpdateCameraControllers(m_Registry, timestep);
}

void Sald::Scene::OnRender()
{
    Render3D();
    Render2D();
}

void Sald::Scene::Render3D()
{
    if (m_PrimaryCamera == entt::null || !m_Registry.valid(m_PrimaryCamera) ||
        !m_Registry.all_of<Camera>(m_PrimaryCamera))
        return;
    const Camera &camera = m_Registry.get<Camera>(m_PrimaryCamera);

    // One directional light: the first one made
    DirectionalLight directional;
    const std::vector<entt::entity> directionals = InCreationOrder<DirectionalLight>(m_Registry);
    if (!directionals.empty())
        directional = m_Registry.get<DirectionalLight>(directionals.front());
    if (directionals.size() > 1)
        SALD_CORE_WARN("Scene: {0} directional lights; only the first is used", directionals.size());

    std::vector<PointLight> pointLights;
    for (entt::entity entity : InCreationOrder<PointLight>(m_Registry))
        pointLights.push_back(m_Registry.get<PointLight>(entity));
    std::vector<SpotLight> spotLights;
    for (entt::entity entity : InCreationOrder<SpotLight>(m_Registry))
        spotLights.push_back(m_Registry.get<SpotLight>(entity));

    // Renderer3D copies the lights in BeginScene
    Renderer3D::BeginScene(camera, {.Directional = directional,
                                    .PointLights = pointLights,
                                    .SpotLights = spotLights,
                                    .Sky = m_Environment.Sky.Get(),
                                    .Fog = m_Environment.Fog,
                                    .Shadows = m_Environment.Shadows});

    for (entt::entity entity : InCreationOrder<MeshRenderer>(m_Registry))
    {
        const MeshRenderer &renderer = m_Registry.get<MeshRenderer>(entity);
        const glm::mat4 transform = TransformOf(m_Registry, entity).GetMatrix();
        if (renderer.Model)
            Renderer3D::Submit(*renderer.Model, renderer.Material, transform);
        else if (renderer.Mesh)
            Renderer3D::Submit(*renderer.Mesh, renderer.Material, transform);
    }

    Renderer3D::EndScene();
}

void Sald::Scene::Render2D()
{
    if (!m_SpriteCamera)
        return;
    const std::vector<entt::entity> sprites = InCreationOrder<Sprite>(m_Registry);
    if (sprites.empty())
        return;

    Renderer2D::BeginScene(*m_SpriteCamera);
    for (entt::entity entity : sprites)
    {
        const Sprite &sprite = m_Registry.get<Sprite>(entity);
        const Transform transform = TransformOf(m_Registry, entity);
        Renderer2D::DrawQuad(glm::vec2(transform.Translation), glm::vec2(transform.Scale), transform.Rotation.z,
                             sprite.Texture.Get(), sprite.Tint);
    }
    Renderer2D::EndScene();
}
