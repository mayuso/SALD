#pragma once
#include "Sald/Core/Core.h"

#include "Sald/Renderer/2D/Renderer2D.h"
#include "Sald/Renderer/Texture.h"

#include <glm/glm.hpp>

#include <filesystem>
#include <functional>
#include <string_view>
#include <vector>

namespace Sald
{
    // A TrueType font, drawn at any size with Draw::Text. Has the characters
    // of Latin-1 (English and most Western European languages); others show
    // as '?'. Text is UTF-8, and '\n' starts a new line. Usually loaded through
    // AssetManager::Load<Font>.
    class Font
    {
    public:
        // Sizes and distances are for text of size 1
        struct Glyph
        {
            glm::vec2 Offset = glm::vec2(0.0f); // from the pen to the quad's top left
            glm::vec2 Size = glm::vec2(0.0f);
            UVRect UV;
            float Advance = 0.0f; // how far the pen moves
        };

        SALD_API bool Load(const std::filesystem::path &file);

        // Width and height that text takes when drawn at this size; subtract
        // half of it from a position to centre the text there
        SALD_API glm::vec2 Measure(std::string_view text, float size) const;

        // Calls draw with each glyph and its pen position (from the text's top
        // left, for size 1), and returns the size of the whole text
        using GlyphFn = std::function<void(const Glyph &glyph, const glm::vec2 &pen)>;
        SALD_API glm::vec2 Layout(std::string_view text, const GlyphFn &draw) const;

        const Texture &GetTexture() const { return m_Texture; }

    private:
        const Glyph &GetGlyph(char32_t character) const;

        Texture m_Texture; // every glyph, white with the shape in alpha
        std::vector<Glyph> m_Glyphs;
        float m_LineHeight = 1.0f;
    };
}
