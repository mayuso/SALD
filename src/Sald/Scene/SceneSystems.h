#pragma once
#include "Sald/Core/Core.h"

#include <entt/entity/fwd.hpp>

// Systems Scene::OnUpdate runs. Each takes the registry, so an app with its own
// registry can run them too.
namespace Sald::SceneSystems
{
    // Every entity with a Camera and a CameraController: controller.OnUpdate(camera, dt)
    SALD_API void UpdateCameraControllers(entt::registry &registry, float deltaTime);
}
