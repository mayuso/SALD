#define STB_IMAGE_IMPLEMENTATION

#include "saldpch.h"
#include "Sald/Renderer/Texture.h"
#include "Sald/Utils/Utils.h"
#include "Sald/Core/Log.h"

#include <utility>

Sald::Texture::Texture()
{
}

Sald::Texture::Texture(uint32_t width, uint32_t height, const uint8_t *rgbaPixels)
    : m_Width(static_cast<int>(width)), m_Height(static_cast<int>(height)), m_BitDepth(4)
{
    Upload(GL_RGBA, rgbaPixels);
}

Sald::Texture::~Texture()
{
    Clear();
}

Sald::Texture::Texture(Texture &&other) noexcept
    : m_TextureID(std::exchange(other.m_TextureID, 0)),
      m_Width(other.m_Width), m_Height(other.m_Height), m_BitDepth(other.m_BitDepth),
      m_Filter(other.m_Filter)
{
}

Sald::Texture &Sald::Texture::operator=(Texture &&other) noexcept
{
    if (this != &other)
    {
        Clear();
        m_TextureID = std::exchange(other.m_TextureID, 0);
        m_Width = other.m_Width;
        m_Height = other.m_Height;
        m_BitDepth = other.m_BitDepth;
        m_Filter = other.m_Filter;
    }
    return *this;
}

bool Sald::Texture::Load(const std::string &fileLocation)
{
    Clear();
    unsigned char *texData = stbi_load(fileLocation.c_str(), &m_Width, &m_Height, &m_BitDepth, 0);
    if (!texData)
    {
        SALD_CORE_ERROR("Failed to load texture {0}: {1}", fileLocation, stbi_failure_reason());
        return false;
    }
    Upload(Utils::GetFormat(m_BitDepth), texData);

    stbi_image_free(texData);
    return true;
}
