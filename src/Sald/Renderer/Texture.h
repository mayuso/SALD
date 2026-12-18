#pragma once
#include "Sald/Core/Core.h"

#include "stb_image.h"

#include <glad/glad.h>

namespace Sald
{
    enum class TextureFilter
    {
        Linear, // smooth, with mipmaps
        Nearest // hard pixel edges, for pixel art
    };

    class Texture
    {
    public:
        SALD_API Texture();
        // From tightly packed 8-bit RGBA pixels, bottom row first
        SALD_API Texture(uint32_t width, uint32_t height, const uint8_t *rgbaPixels);
        SALD_API ~Texture();

        // One GL texture, one owner: moves only
        Texture(const Texture &) = delete;
        Texture &operator=(const Texture &) = delete;
        SALD_API Texture(Texture &&other) noexcept;
        SALD_API Texture &operator=(Texture &&other) noexcept;

        // From an image file (stb_image formats). Files are usually loaded
        // through AssetManager::Load<Texture>, which shares them.
        SALD_API bool Load(const std::string &fileLocation);

        // Binds to texture unit GL_TEXTURE0 + textureUnit (and leaves it active)
        SALD_API void Use(GLuint textureUnit = 0) const;
        SALD_API void Clear();

        // Pixels; 0 x 0 before a successful Load
        int GetWidth() const { return m_Width; }
        int GetHeight() const { return m_Height; }

        // Linear by default. Applies to everything that draws this texture.
        SALD_API void SetFilter(TextureFilter filter);
        // AssetManager: a reloaded file keeps the settings of the old texture
        void CopySettings(const Texture &other) { SetFilter(other.m_Filter); }

    private:
        void Upload(GLenum format, const unsigned char *pixels);

        GLuint m_TextureID = 0;
        int m_Width = 0, m_Height = 0, m_BitDepth = 0;
        TextureFilter m_Filter = TextureFilter::Linear;
    };

}