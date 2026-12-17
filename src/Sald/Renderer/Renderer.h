#pragma once
#include "saldpch.h"
#include "Sald/Core/Core.h"

#include "Sald/Renderer/RendererStats.h"

#include <glm/glm.hpp>

namespace Sald
{
    class Renderer
    {
    public:
        // Sets up both renderers (Renderer2D, Renderer3D); called once by Application
        SALD_API static void Init();
        // Frees the engine's GPU resources (renderer state, shaders); needs the GL context
        static void Shutdown();

        // Called by Application at the start of each frame, before the layers
        // render: remembers the framebuffer size, points the viewport at all
        // of it and clears it
        static void BeginFrame(uint32_t width, uint32_t height, const glm::vec4 &clearColor);
        // Size in pixels of the default framebuffer this frame
        SALD_API static glm::uvec2 GetFramebufferSize();

        // Draw calls and vertices submitted since BeginFrame: the frame so
        // far while rendering, the whole frame once the layers have rendered
        SALD_API static const RendererStats &GetStats();
    };
}
