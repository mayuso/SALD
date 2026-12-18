#include "saldpch.h"
#include "Sald/Core/Game2D.h"

#include "Sald/Core/Application.h"
#include "Sald/Renderer/2D/Renderer2D.h"

#include <algorithm>

Sald::Game2D::Game2D()
    : Game2D(static_cast<float>(Application::GetInstance().GetWindow()->GetWidth()),
             static_cast<float>(Application::GetInstance().GetWindow()->GetHeight()))
{
}

Sald::Game2D::Game2D(float viewWidth, float viewHeight)
    : Layer("Game2D"), m_ViewSize(viewWidth, viewHeight), m_Camera(0.0f, viewWidth, viewHeight, 0.0f)
{
}

void Sald::Game2D::OnRender()
{
    // The largest centred rectangle with the view's shape
    const glm::vec2 framebuffer(Renderer::GetFramebufferSize());
    const float scale = std::min(framebuffer.x / m_ViewSize.x, framebuffer.y / m_ViewSize.y);
    const glm::uvec2 size(glm::round(m_ViewSize * scale));
    const glm::uvec2 position = (Renderer::GetFramebufferSize() - glm::min(size, Renderer::GetFramebufferSize())) / 2u;

    Renderer2D::BeginScene(m_Camera, {.X = position.x, .Y = position.y, .Width = size.x, .Height = size.y});
    OnDraw();
    Renderer2D::EndScene();
}

Sald::AssetHandle<Sald::Texture> Sald::Game2D::LoadTexture(const std::filesystem::path &path, TextureFilter filter)
{
    AssetHandle<Texture> texture = Application::GetInstance().GetAssets().Load<Texture>(path);
    if (texture)
        texture->SetFilter(filter);
    return texture;
}

Sald::AssetHandle<Sald::Font> Sald::Game2D::LoadFont(const std::filesystem::path &path)
{
    return Application::GetInstance().GetAssets().Load<Font>(path);
}

std::filesystem::path Sald::Game2D::ResolvePath(const std::filesystem::path &path)
{
    return Application::GetInstance().GetAssets().Resolve(path);
}
