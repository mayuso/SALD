#include "saldpch.h"
#include "Sald/Scene/SceneSystems.h"

#include "Sald/Scene/Camera.h"
#include "Sald/Scene/CameraController.h"

#include <entt/entity/registry.hpp>

void Sald::SceneSystems::UpdateCameraControllers(entt::registry &registry, float deltaTime)
{
    registry.view<Camera, CameraController>().each(
        [deltaTime](Camera &camera, CameraController &controller) { controller.OnUpdate(camera, deltaTime); });
}
