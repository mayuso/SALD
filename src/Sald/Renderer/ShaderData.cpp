#include "saldpch.h"
#include "Sald/Renderer/ShaderData.h"

#include "Sald/Core/Log.h"
#include "Sald/Renderer/UniformBuffer.h"

#include <memory>

namespace
{
    std::unique_ptr<Sald::UniformBuffer> s_CameraBuffer;
    std::unique_ptr<Sald::UniformBuffer> s_LightsBuffer;
}

void Sald::ShaderData::Init()
{
    s_CameraBuffer = UniformBuffer::Create(sizeof(Std140::Camera), static_cast<uint32_t>(UniformBinding::Camera));
    s_LightsBuffer = UniformBuffer::Create(sizeof(Std140::Lights), static_cast<uint32_t>(UniformBinding::Lights));
}

void Sald::ShaderData::Shutdown()
{
    s_CameraBuffer.reset();
    s_LightsBuffer.reset();
}

void Sald::ShaderData::SetCamera(const CameraData &camera)
{
    if (!s_CameraBuffer)
    {
        SALD_CORE_ERROR("ShaderData::SetCamera called before the renderer started");
        return;
    }
    Std140::Camera block;
    block.view = camera.View;
    block.projection = camera.Projection;
    block.eyePosition = camera.EyePosition;
    s_CameraBuffer->SetData(&block, sizeof(block));
}

void Sald::ShaderData::SetLights(const Std140::Lights &lights)
{
    if (!s_LightsBuffer)
    {
        SALD_CORE_ERROR("ShaderData::SetLights called before the renderer started");
        return;
    }
    s_LightsBuffer->SetData(&lights, sizeof(lights));
}
