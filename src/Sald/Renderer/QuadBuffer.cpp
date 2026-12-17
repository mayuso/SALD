#include "saldpch.h"
#include "Sald/Renderer/QuadBuffer.h"

#include "Platform/OpenGL/OpenGLQuadBuffer.h"
#include "Sald/Renderer/RendererAPI.h"

std::unique_ptr<Sald::QuadBuffer> Sald::QuadBuffer::Create(uint32_t maxQuads)
{
    switch (RendererAPI::GetAPI())
    {
        case RendererAPI::API::None:   return nullptr;
        case RendererAPI::API::OpenGL: return std::make_unique<OpenGLQuadBuffer>(maxQuads);
    }
    return nullptr;
}
