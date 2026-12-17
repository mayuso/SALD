#pragma once
#include "Sald/Core/Core.h"

#include <cstdint>
#include <memory>

namespace Sald
{
    // A uniform block's backing buffer, attached to one binding point for its
    // whole life. Created through the renderer API (OpenGLUniformBuffer).
    class UniformBuffer
    {
    public:
        virtual ~UniformBuffer() = default;

        virtual void SetData(const void *data, uint32_t size, uint32_t offset = 0) = 0;

        // Starts zero-filled, like uniforms nobody has set
        static std::unique_ptr<UniformBuffer> Create(uint32_t size, uint32_t binding);
    };
}
