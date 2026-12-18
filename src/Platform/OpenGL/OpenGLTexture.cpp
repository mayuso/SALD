// OpenGL implementation of Sald::Texture: the GL texture object.
#include "saldpch.h"
#include "Sald/Renderer/Texture.h"

void Sald::Texture::Upload(GLenum format, const unsigned char *pixels)
{
    glGenTextures(1, &m_TextureID);
    glBindTexture(GL_TEXTURE_2D, m_TextureID);

    // Rows are tightly packed; the default alignment of 4 skews (or reads
    // past the end of) images whose row size is not a multiple of 4 bytes
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, format, m_Width, m_Height, 0, format, GL_UNSIGNED_BYTE, pixels);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glGenerateMipmap(GL_TEXTURE_2D);
    SetFilter(m_Filter);
}

void Sald::Texture::SetFilter(TextureFilter filter)
{
    m_Filter = filter;
    if (m_TextureID == 0)
        return; // applied by Upload

    const bool nearest = filter == TextureFilter::Nearest;
    glBindTexture(GL_TEXTURE_2D, m_TextureID);
    // Linear samples the mipmaps; plain GL_LINEAR ignores them and textures
    // shimmer when seen from afar or at grazing angles
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, nearest ? GL_NEAREST : GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, nearest ? GL_NEAREST : GL_LINEAR);
}

void Sald::Texture::Use(GLuint textureUnit) const
{
    glActiveTexture(GL_TEXTURE0 + textureUnit);
    glBindTexture(GL_TEXTURE_2D, m_TextureID);
}

void Sald::Texture::Clear()
{
    if (m_TextureID != 0)
    {
        glDeleteTextures(1, &m_TextureID);
        m_TextureID = 0;
    }
}
