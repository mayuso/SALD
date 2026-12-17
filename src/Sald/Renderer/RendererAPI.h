#pragma once
#include "saldpch.h"
#include "Sald/Core/Core.h"

#include "Sald/Renderer/RendererStats.h"

#include <glm/glm.hpp>

#include <cstdint>
#include <vector>

namespace Sald
{

    class RendererAPI
    {
    public:
        virtual ~RendererAPI() = default;

        SALD_API virtual void SetClearColor(float r, float g, float b, float a) = 0;
        SALD_API virtual void SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) = 0;
        SALD_API virtual void Clear() = 0;
        // On: fragments nearer than the stored depth pass (less-than test)
        SALD_API virtual void SetDepthTest(bool enabled) = 0;
        SALD_API virtual void SetDepthWrite(bool enabled) = 0;
        // On: standard alpha blending (source alpha, one minus source alpha)
        SALD_API virtual void SetBlend(bool enabled) = 0;
        // Reads the window's back buffer (the frame drawn since the last swap)
        // as tightly packed 8-bit RGB, bottom row first
        SALD_API virtual void ReadFramebuffer(uint32_t width, uint32_t height, std::vector<uint8_t> &rgb) = 0;
        // Draws indexed triangles from a vertex array (its element buffer
        // holds the indices) and adds the call to the stats. vertexCount is
        // the number of vertices the indices refer to.
        SALD_API virtual void DrawIndexed(uint32_t vertexArray, uint32_t indexCount, uint32_t vertexCount) = 0;
        // Texture units a fragment shader can sample from
        SALD_API virtual uint32_t GetMaxTextureUnits() const = 0;

        const RendererStats &GetStats() const { return m_Stats; }
        void ResetStats() { m_Stats = {}; }

        enum class API
        {
            None = 0,
            OpenGL = 1
        };
        static API GetAPI() { return s_API; }
        static std::unique_ptr<RendererAPI> Create();

    protected:
        RendererStats m_Stats;

    private:
        static API s_API;
    };

}