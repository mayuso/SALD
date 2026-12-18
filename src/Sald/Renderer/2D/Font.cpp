#include "saldpch.h"
#include "Sald/Renderer/2D/Font.h"

#include "Sald/Core/Log.h"

#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"

#include <algorithm>
#include <iterator>

namespace
{
    constexpr int kFirstCharacter = 32, kCharacterCount = 224; // 32 to 255: Latin-1
    // Glyphs are rendered at this height and scaled when drawn
    constexpr float kPixelHeight = 64.0f;
    // Keeps neighbours apart in the mipmaps used by small text
    constexpr int kPadding = 8;
    constexpr int kAtlasWidth = 1024, kMaxAtlasHeight = 4096;

    // The character starting at text[i], moving i past it; '?' if it is not valid UTF-8
    char32_t NextCharacter(std::string_view text, size_t &i)
    {
        const unsigned char first = static_cast<unsigned char>(text[i++]);
        if (first < 0x80)
            return first;
        const int extra = first >= 0xF0 ? 3 : first >= 0xE0 ? 2 : first >= 0xC0 ? 1 : 0;
        if (extra == 0)
            return U'?';
        char32_t character = first & (0x3F >> extra);
        for (int k = 0; k < extra; ++k)
        {
            if (i == text.size() || (static_cast<unsigned char>(text[i]) & 0xC0) != 0x80)
                return U'?';
            character = (character << 6) | (static_cast<unsigned char>(text[i++]) & 0x3F);
        }
        return character;
    }
}

bool Sald::Font::Load(const std::filesystem::path &file)
{
    std::ifstream stream(file, std::ios::binary);
    const std::vector<unsigned char> data{std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>()};
    stbtt_fontinfo info;
    const int offset = data.size() < 12 ? -1 : stbtt_GetFontOffsetForIndex(data.data(), 0);
    if (offset < 0 || !stbtt_InitFont(&info, data.data(), offset))
    {
        SALD_CORE_ERROR("Failed to load font {0}: {1}", file.string(),
                        stream.is_open() ? "not a TrueType or OpenType font with Unicode characters" : "cannot open the file");
        return false;
    }

    // The smallest atlas that holds every glyph
    std::vector<unsigned char> alpha;
    stbtt_packedchar packed[kCharacterCount];
    int height = 256;
    bool fits = false;
    while (!fits && height < kMaxAtlasHeight)
    {
        height *= 2;
        alpha.assign(static_cast<size_t>(kAtlasWidth) * height, 0);
        stbtt_pack_context context;
        if (!stbtt_PackBegin(&context, alpha.data(), kAtlasWidth, height, 0, kPadding, nullptr))
            break;
        fits = stbtt_PackFontRange(&context, data.data(), 0, kPixelHeight, kFirstCharacter, kCharacterCount, packed);
        stbtt_PackEnd(&context);
    }
    if (!fits)
    {
        SALD_CORE_ERROR("Failed to load font {0}: its characters do not fit in a texture", file.string());
        return false;
    }

    std::vector<uint8_t> pixels(alpha.size() * 4, 255);
    for (size_t i = 0; i < alpha.size(); ++i)
        pixels[i * 4 + 3] = alpha[i];
    m_Texture = Texture(kAtlasWidth, height, pixels.data());

    int ascent = 0, descent = 0, lineGap = 0;
    stbtt_GetFontVMetrics(&info, &ascent, &descent, &lineGap);
    const float fontScale = stbtt_ScaleForPixelHeight(&info, 1.0f);
    m_LineHeight = (ascent - descent + lineGap) * fontScale;

    const glm::vec2 atlasSize(kAtlasWidth, height);
    m_Glyphs.clear();
    for (const stbtt_packedchar &glyph : packed)
    {
        // stb measures from the baseline; ours is from the top of the line
        m_Glyphs.push_back({.Offset = glm::vec2(glyph.xoff, glyph.yoff) / kPixelHeight + glm::vec2(0.0f, ascent * fontScale),
                            .Size = glm::vec2(glyph.xoff2 - glyph.xoff, glyph.yoff2 - glyph.yoff) / kPixelHeight,
                            .UV = {glm::vec2(glyph.x0, glyph.y0) / atlasSize, glm::vec2(glyph.x1, glyph.y1) / atlasSize},
                            .Advance = glyph.xadvance / kPixelHeight});
    }
    return true;
}

const Sald::Font::Glyph &Sald::Font::GetGlyph(char32_t character) const
{
    if (character < kFirstCharacter || character >= kFirstCharacter + kCharacterCount)
        character = U'?';
    return m_Glyphs[character - kFirstCharacter];
}

glm::vec2 Sald::Font::Layout(std::string_view text, const GlyphFn &draw) const
{
    if (m_Glyphs.empty())
        return glm::vec2(0.0f);

    float width = 0.0f;
    glm::vec2 pen(0.0f);
    for (size_t i = 0; i < text.size();)
    {
        const char32_t character = NextCharacter(text, i);
        if (character == U'\n')
        {
            pen = {0.0f, pen.y + m_LineHeight};
            continue;
        }
        const Glyph &glyph = GetGlyph(character);
        if (draw && glyph.Size.x > 0.0f)
            draw(glyph, pen);
        pen.x += glyph.Advance;
        width = std::max(width, pen.x);
    }
    return {width, pen.y + m_LineHeight};
}

glm::vec2 Sald::Font::Measure(std::string_view text, float size) const
{
    return Layout(text, nullptr) * size;
}
