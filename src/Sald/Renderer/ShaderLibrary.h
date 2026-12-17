#pragma once
#include "Sald/Core/Core.h"
#include "Sald/Renderer/Shader.h"

namespace Sald
{
    // The engine's own shaders. Their sources are compiled into the library
    // (SALD/src/Shaders), so apps ship no shader files.
    enum class EngineShader
    {
        Lit,               // main 3D pass: textured, lit, shadowed, fogged
        DirectionalShadow, // depth from the directional light
        OmniShadow,        // distance from a point or spot light, into a cube map
        Skybox,
        Sprite,            // 2D textured quads
    };

    class ShaderLibrary
    {
    public:
        // Compiled on first use, which needs the GL context (after Application starts)
        SALD_API static Shader &Get(EngineShader shader);

        // Textures a Renderer2D batch can use: MaxTextureSlots, or the GPU's
        // texture unit count if that is lower. Needs the GL context.
        SALD_API static uint32_t TextureSlots();

        // Deletes the compiled programs; called by Renderer::Shutdown while the
        // GL context still exists
        static void Shutdown();
    };
}
