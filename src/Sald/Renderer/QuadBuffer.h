#pragma once
#include "Sald/Core/Core.h"

#include <glm/glm.hpp>

#include <cstdint>
#include <memory>

namespace Sald
{
    // One corner of a batched sprite quad. Position is in the camera's units
    // (rotation already applied); TextureSlot is the sampler the shader reads
    // (an integer stored as a float, so the vertex layout is all floats).
    struct QuadVertex
    {
        glm::vec2 Position;
        glm::vec2 UV;
        glm::vec4 Tint;
        float TextureSlot;
    };

    // The GPU side of Renderer2D's batching: a dynamic vertex buffer for up to
    // maxQuads quads (4 vertices each, in the order (0,0) (1,0) (1,1) (0,1) of
    // the unit square) and an index buffer shared by every flush. Created
    // through the renderer API (OpenGLQuadBuffer).
    class QuadBuffer
    {
    public:
        virtual ~QuadBuffer() = default;

        // Uploads quadCount * 4 vertices and draws them as 2 triangles per
        // quad, through RenderCommand::DrawIndexed (so the stats count it)
        virtual void Draw(const QuadVertex *vertices, uint32_t quadCount) = 0;

        static std::unique_ptr<QuadBuffer> Create(uint32_t maxQuads);
    };
}
