#include "saldpch.h"
#include "Sald/Renderer/Renderer.h"
#include "Sald/Renderer/2D/Renderer2D.h"
#include "Sald/Renderer/RenderCommand.h"
#include "Sald/Renderer/ShaderData.h"
#include "Sald/Renderer/ShaderLibrary.h"

namespace
{
    glm::uvec2 s_FramebufferSize = {0, 0};
    std::vector<void (*)()> s_ShutdownFunctions;
}

void Sald::Renderer::Init()
{
    ShaderData::Init();
    Renderer2D::Init();
}

void Sald::Renderer::Shutdown()
{
    for (void (*shutdown)() : s_ShutdownFunctions)
        shutdown();
    s_ShutdownFunctions.clear();
    Renderer2D::Shutdown();
    ShaderLibrary::Shutdown();
    ShaderData::Shutdown();
}

void Sald::Renderer::AtShutdown(void (*shutdown)())
{
    s_ShutdownFunctions.push_back(shutdown);
}

void Sald::Renderer::BeginFrame(uint32_t width, uint32_t height, const glm::vec4 &clearColor)
{
    s_FramebufferSize = {width, height};
    RenderCommand::ResetStats();
    RenderCommand::SetViewport(0, 0, width, height);
    // glClear only clears depth where depth writes are on
    RenderCommand::SetDepthWrite(true);
    RenderCommand::SetClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
    RenderCommand::Clear();
}

glm::uvec2 Sald::Renderer::GetFramebufferSize()
{
    return s_FramebufferSize;
}

const Sald::RendererStats &Sald::Renderer::GetStats()
{
    return RenderCommand::GetStats();
}
