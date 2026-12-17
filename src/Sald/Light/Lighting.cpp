#include "saldpch.h"
#include "Sald/Light/Lighting.h"

#include "Sald/Core/Log.h"
#include "Sald/Renderer/ShaderData.h"
#include "Sald/Renderer/ShaderLayout.h"

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>

void Sald::Lighting::Apply(const LightSet &set)
{
    Std140::Lights block;

    block.directionalLight.base.color = set.Directional.Color;
    block.directionalLight.base.ambientIntensity = set.Directional.AmbientIntensity;
    block.directionalLight.base.diffuseIntensity = set.Directional.DiffuseIntensity;
    block.directionalLight.direction = set.Directional.Direction;
    block.directionalLightTransform = set.DirectionalLightTransform;

    if (set.PointLights.size() > MaxPointLights || set.SpotLights.size() > MaxSpotLights)
        SALD_CORE_WARN("Lighting::Apply: {0} point and {1} spot lights; only {2} and {3} are drawn",
                       set.PointLights.size(), set.SpotLights.size(), MaxPointLights, MaxSpotLights);
    if (set.PointShadows.size() < set.PointLights.size() || set.SpotShadows.size() < set.SpotLights.size())
        SALD_CORE_ERROR("Lighting::Apply: every point and spot light needs a shadow map");

    // Omni shadow slots: point lights first, then spot lights
    const size_t pointCount = std::min<size_t>(set.PointLights.size(), MaxPointLights);
    block.pointLightCount = static_cast<int32_t>(pointCount);
    for (size_t i = 0; i < pointCount; i++)
    {
        const PointLight &light = set.PointLights[i];
        Std140::PointLight &out = block.pointLights[i];
        out.base.color = light.Color;
        out.base.ambientIntensity = light.AmbientIntensity;
        out.base.diffuseIntensity = light.DiffuseIntensity;
        out.position = light.Position;
        out.constant = light.Constant;
        out.linear = light.Linear;
        out.exponent = light.Exponent;

        if (i < set.PointShadows.size())
        {
            const size_t slot = i;
            set.PointShadows[i].Read(GL_TEXTURE0 + TextureUnit::FirstOmniShadow + static_cast<GLenum>(slot));
            block.omniShadowFarPlanes[slot].x = set.PointShadows[i].GetFarPlane();
        }
    }

    const size_t spotCount = std::min<size_t>(set.SpotLights.size(), MaxSpotLights);
    block.spotLightCount = static_cast<int32_t>(spotCount);
    for (size_t i = 0; i < spotCount; i++)
    {
        const SpotLight &light = set.SpotLights[i];
        Std140::SpotLight &out = block.spotLights[i];
        out.base.base.color = light.Color;
        // Switched off: no light, but the colour stays
        out.base.base.ambientIntensity = light.Enabled ? light.AmbientIntensity : 0.0f;
        out.base.base.diffuseIntensity = light.Enabled ? light.DiffuseIntensity : 0.0f;
        out.base.position = light.Position;
        out.base.constant = light.Constant;
        out.base.linear = light.Linear;
        out.base.exponent = light.Exponent;
        out.direction = light.Direction;
        out.edge = cosf(glm::radians(light.EdgeDegrees));

        if (i < set.SpotShadows.size())
        {
            const size_t slot = pointCount + i;
            set.SpotShadows[i].Read(GL_TEXTURE0 + TextureUnit::FirstOmniShadow + static_cast<GLenum>(slot));
            block.omniShadowFarPlanes[slot].x = set.SpotShadows[i].GetFarPlane();
        }
    }

    block.fogColor = set.Fog.Color;
    block.fogDensity = set.Fog.Density;

    ShaderData::SetLights(block);

    if (set.DirectionalShadow)
        set.DirectionalShadow->Read(GL_TEXTURE0 + TextureUnit::DirectionalShadow);
}

glm::mat4 Sald::Lighting::DirectionalLightTransform(const DirectionalLight &light)
{
    glm::mat4 projection = glm::ortho(-20.0f, 20.0f, -20.0f, 20.0f, 0.1f, 100.0f);
    return projection * glm::lookAt(-light.Direction, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
}
