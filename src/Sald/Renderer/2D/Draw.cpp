#include "saldpch.h"
#include "Sald/Renderer/2D/Draw.h"

#include "Sald/Renderer/2D/Renderer2D.h"

void Sald::Draw::Rect(const glm::vec2 &position, const glm::vec2 &size, const glm::vec4 &color, float rotation)
{
    Renderer2D::DrawQuad(position, size, rotation, nullptr, color);
}

void Sald::Draw::Sprite(const AssetHandle<Texture> &texture, const glm::vec2 &position, const glm::vec2 &size,
                        const glm::vec4 &tint, float rotation)
{
    Renderer2D::DrawQuad(position, size, rotation, texture.Get(), tint);
}

void Sald::Draw::Sprite(const AssetHandle<Texture> &texture, const TextureRegion &region, const glm::vec2 &position,
                        const glm::vec2 &size, const glm::vec4 &tint, float rotation)
{
    UVRect uv;
    if (texture)
    {
        const glm::vec2 textureSize(texture->GetWidth(), texture->GetHeight());
        uv = {region.Position / textureSize, (region.Position + region.Size) / textureSize};
    }
    Renderer2D::DrawQuad(position, size, rotation, texture.Get(), tint, uv);
}

void Sald::Draw::Text(const AssetHandle<Font> &font, std::string_view text, const glm::vec2 &position, float size,
                      const glm::vec4 &color)
{
    if (!font)
        return;
    font->Layout(text, [&](const Font::Glyph &glyph, const glm::vec2 &pen) {
        Renderer2D::DrawQuad(position + (pen + glyph.Offset) * size, glyph.Size * size, 0.0f, &font->GetTexture(),
                             color, glyph.UV);
    });
}
