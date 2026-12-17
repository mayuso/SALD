#pragma once
#include "Sald/Core/Core.h"
#include "Sald/Renderer/ShaderLayout.h"

namespace Sald
{
    // Fills the uniform blocks every engine shader reads (ShaderLayout.h)
    class ShaderData
    {
    public:
        SALD_API static void SetCamera(const CameraData &camera);
        SALD_API static void SetLights(const Std140::Lights &lights);

        // Called by Renderer::Init / Renderer::Shutdown, with the GL context current
        static void Init();
        static void Shutdown();
    };
}
