#pragma once
#include "saldpch.h"

#include "Sald/Renderer/RendererAPI.h"
#include "Sald/Renderer/GraphicsContext.h"

namespace Sald {

	class RenderCommand
	{
	public:
		static void SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height)
		{
			s_RendererAPI->SetViewport(x, y, width, height);
		}

		static void SetClearColor(float r, float g, float b, float a)
		{
			s_RendererAPI->SetClearColor(r, g, b, a);
		}

		static void Clear()
		{
			s_RendererAPI->Clear();
		}

		static void SetDepthTest(bool enabled)
		{
			s_RendererAPI->SetDepthTest(enabled);
		}

		static void SetDepthWrite(bool enabled)
		{
			s_RendererAPI->SetDepthWrite(enabled);
		}

		static void SetBlend(bool enabled)
		{
			s_RendererAPI->SetBlend(enabled);
		}

		static void ReadFramebuffer(uint32_t width, uint32_t height, std::vector<uint8_t> &rgb)
		{
			s_RendererAPI->ReadFramebuffer(width, height, rgb);
		}

		static void DrawIndexed(uint32_t vertexArray, uint32_t indexCount, uint32_t vertexCount)
		{
			s_RendererAPI->DrawIndexed(vertexArray, indexCount, vertexCount);
		}

		static uint32_t GetMaxTextureUnits()
		{
			return s_RendererAPI->GetMaxTextureUnits();
		}

		static const RendererStats &GetStats()
		{
			return s_RendererAPI->GetStats();
		}

		static void ResetStats()
		{
			s_RendererAPI->ResetStats();
		}

	private:
		static std::unique_ptr<RendererAPI> s_RendererAPI;
	};

}