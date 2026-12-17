#pragma once
#include "Sald/Core/Core.h"
#include "Sald/Light/Lights.h"
#include "Sald/Light/OmniShadowMap.h"
#include "Sald/Light/ShadowMap.h"

#include <glm/glm.hpp>

#include <span>

namespace Sald
{
    // Everything the lit shader needs about lights for one frame
    struct LightSet
    {
        DirectionalLight Directional;
        // World space to the directional light's clip space, for shadow lookups
        // (Lighting::DirectionalLightTransform, or the app's own)
        glm::mat4 DirectionalLightTransform = glm::mat4(1.0f);
        const ShadowMap *DirectionalShadow = nullptr;

        // At most MaxPointLights and MaxSpotLights (ShaderLayout.h); each light
        // needs a shadow map, at the same index
        std::span<const PointLight> PointLights;
        std::span<const OmniShadowMap> PointShadows;
        std::span<const SpotLight> SpotLights;
        std::span<const OmniShadowMap> SpotShadows;

        FogSettings Fog;
    };

    namespace Lighting
    {
        // Fills the Lights uniform block and binds the shadow maps to their
        // texture units. Call it after the shadow passes, before the lit pass.
        SALD_API void Apply(const LightSet &lights);

        // Shadow camera for a directional light: a 40 x 40 square around the
        // origin, 0.1 to 100 along the light
        SALD_API glm::mat4 DirectionalLightTransform(const DirectionalLight &light);
    }
}
