#pragma once

#include <entt/entity/registry.hpp>

#include <utility>

namespace Sald
{
    // An entity of a Sald::Scene (Scene::CreateEntity): its EnTT id and the
    // scene's registry. A small value to copy and keep; it does not own the
    // entity. Default-constructed or destroyed, it converts to false.
    //
    //   Sald::Entity lamp = scene.CreateEntity();
    //   lamp.Add<Sald::PointLight>(Sald::PointLight{.Color = {1.0f, 0.8f, 0.6f}});
    //   lamp.Get<Sald::PointLight>().Enabled = false;
    class Entity
    {
    public:
        Entity() = default;
        Entity(entt::entity handle, entt::registry &registry) : m_Handle(handle), m_Registry(&registry) {}

        // Adds a component, constructed from args, and returns it
        template <typename T, typename... Args>
        T &Add(Args &&...args) const
        {
            return m_Registry->emplace<T>(m_Handle, std::forward<Args>(args)...);
        }
        template <typename T>
        T &Get() const
        {
            return m_Registry->get<T>(m_Handle);
        }
        // nullptr if the entity has no T
        template <typename T>
        T *TryGet() const
        {
            return m_Registry->try_get<T>(m_Handle);
        }
        template <typename T>
        bool Has() const
        {
            return m_Registry->all_of<T>(m_Handle);
        }
        template <typename T>
        void Remove() const
        {
            m_Registry->remove<T>(m_Handle);
        }

        entt::entity GetHandle() const { return m_Handle; }
        bool IsValid() const { return m_Registry && m_Registry->valid(m_Handle); }
        explicit operator bool() const { return IsValid(); }
        bool operator==(const Entity &other) const = default;

    private:
        entt::entity m_Handle = entt::null;
        entt::registry *m_Registry = nullptr;
    };
}
