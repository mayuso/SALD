// OpenGL implementation of Sald::Skybox: its cube map texture and draw.
#include "saldpch.h"
#include "Sald/Skybox.h"

#include "Sald/Renderer/ShaderLayout.h"
#include "Sald/Renderer/ShaderLibrary.h"
#include "Sald/Utils/Utils.h"

void Sald::Skybox::UploadCubeMap(const std::array<FaceImage, 6> &faces)
{
    glGenTextures(1, &m_TextureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_TextureID);

    for (size_t i = 0; i < faces.size(); i++)
    {
        const FaceImage &face = faces[i];
        GLenum format = Utils::GetFormat(face.Channels);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1); // stb rows are tightly packed
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + static_cast<GLenum>(i), 0, format, face.Width, face.Height, 0,
                     format, GL_UNSIGNED_BYTE, face.Pixels);
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

void Sald::Skybox::Draw() const
{
    // Default-constructed, or a face texture failed to load
    if (!m_Mesh)
        return;

    glDepthMask(GL_FALSE);

    Shader &shader = ShaderLibrary::Get(EngineShader::Skybox);
    shader.Bind();

    glActiveTexture(GL_TEXTURE0 + TextureUnit::Skybox);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_TextureID);

    if (!m_Validated)
    {
        shader.Validate();
        m_Validated = true;
    }
    m_Mesh->RenderMesh();

    glDepthMask(GL_TRUE);
}

void Sald::Skybox::Clear()
{
    if (m_TextureID != 0)
    {
        glDeleteTextures(1, &m_TextureID);
        m_TextureID = 0;
    }
    m_Mesh.reset();
    m_Validated = false;
}
