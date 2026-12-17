#pragma once
#include <cstdint>

namespace Sald
{
    // What the renderer submitted to the GPU since Renderer::BeginFrame. Counted
    // where the draw calls are issued (Platform/OpenGL), so every pass counts:
    // shadow passes, the main pass, the skybox and 2D.
    struct RendererStats
    {
        uint32_t DrawCalls = 0;
        // Vertices of the vertex buffer ranges the draw calls refer to (a
        // vertex shared by several triangles counts once)
        uint32_t Vertices = 0;
        // Indices drawn: three per triangle
        uint32_t Indices = 0;
    };
}
