#pragma once
#include "Sald/Core/Core.h"

#include "Sald/Assets/AssetHandle.h"
#include "Sald/Renderer/2D/Font.h"
#include "Sald/Renderer/Texture.h"

#include <glm/glm.hpp>

#include <string_view>

namespace Sald
{
    // Part of a texture in pixels from its top left, e.g. one cell of a sprite sheet
    struct TextureRegion
    {
        glm::vec2 Position = glm::vec2(0.0f);
        glm::vec2 Size = glm::vec2(0.0f);
    };
}

// Short calls over Renderer2D, for use inside a Renderer2D scene (Game2D::OnDraw
// is one). Positions are the top left corner with y pointing down, in the
// camera's units. Later calls draw over earlier ones; a colour's alpha below 1
// is see-through. Rotation is in degrees about the centre.
namespace Sald::Draw
{
    SALD_API void Rect(const glm::vec2 &position, const glm::vec2 &size, const glm::vec4 &color,
                       float rotation = 0.0f);

    // An empty handle (the file failed to load) draws a plain rectangle of the tint
    SALD_API void Sprite(const AssetHandle<Texture> &texture, const glm::vec2 &position, const glm::vec2 &size,
                         const glm::vec4 &tint = glm::vec4(1.0f), float rotation = 0.0f);
    SALD_API void Sprite(const AssetHandle<Texture> &texture, const TextureRegion &region, const glm::vec2 &position,
                         const glm::vec2 &size, const glm::vec4 &tint = glm::vec4(1.0f), float rotation = 0.0f);

    // size: the height of a line of text. Font::Measure helps to centre or
    // right-align. An empty handle draws nothing.
    SALD_API void Text(const AssetHandle<Font> &font, std::string_view text, const glm::vec2 &position, float size,
                       const glm::vec4 &color = glm::vec4(1.0f));
}
