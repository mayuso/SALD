#include "saldpch.h"
#include "Sald/Renderer/UniformBuffer.h"

#include "Platform/OpenGL/OpenGLUniformBuffer.h"
#include "Sald/Renderer/RendererAPI.h"

std::unique_ptr<Sald::UniformBuffer> Sald::UniformBuffer::Create(uint32_t size, uint32_t binding)
{
    switch (RendererAPI::GetAPI())
    {
        case RendererAPI::API::None:   return nullptr;
        case RendererAPI::API::OpenGL: return std::make_unique<OpenGLUniformBuffer>(size, binding);
    }
    return nullptr;
}
