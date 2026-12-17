#pragma once
#include "saldpch.h"
#include "Sald/Core/Core.h"

#include "Sald/Renderer/RendererAPI.h"

#include <glad/glad.h>

namespace Sald
{
    class OpenGLRendererAPI : public RendererAPI
    {
    public:
        SALD_API virtual void SetClearColor(float r, float g, float b, float a) override;
        SALD_API virtual void Clear() override;
        SALD_API virtual void SetDepthTest(bool enabled) override;
        SALD_API virtual void SetDepthWrite(bool enabled) override;
        SALD_API virtual void SetBlend(bool enabled) override;
        SALD_API virtual void SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) override;
        SALD_API virtual void ReadFramebuffer(uint32_t width, uint32_t height, std::vector<uint8_t> &rgb) override;
        SALD_API virtual void DrawIndexed(uint32_t vertexArray, uint32_t indexCount, uint32_t vertexCount) override;
        SALD_API virtual uint32_t GetMaxTextureUnits() const override;
    };
}