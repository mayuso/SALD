#include "saldpch.h"
#include "Skybox.h"
#include "Sald/Core/Log.h"

#include "stb_image.h"

#include <utility>

Sald::Skybox::Skybox()
{
}

Sald::Skybox::~Skybox()
{
    Clear();
}

Sald::Skybox::Skybox(Skybox &&other) noexcept
    : m_Mesh(std::move(other.m_Mesh)), m_TextureID(std::exchange(other.m_TextureID, 0)),
      m_Validated(other.m_Validated)
{
}

Sald::Skybox &Sald::Skybox::operator=(Skybox &&other) noexcept
{
    if (this != &other)
    {
        Clear();
        m_Mesh = std::move(other.m_Mesh);
        m_TextureID = std::exchange(other.m_TextureID, 0);
        m_Validated = other.m_Validated;
    }
    return *this;
}

bool Sald::Skybox::Load(const Faces &faces)
{
    Clear();

    std::array<FaceImage, 6> images;
    bool decoded = true;
    for (size_t i = 0; i < faces.size() && decoded; i++)
    {
        FaceImage &image = images[i];
        image.Pixels = stbi_load(faces[i].string().c_str(), &image.Width, &image.Height, &image.Channels, 0);
        if (!image.Pixels)
        {
            SALD_CORE_ERROR("Failed to load skybox face {0}: {1}", faces[i].string(), stbi_failure_reason());
            decoded = false;
        }
    }
    if (decoded)
        UploadCubeMap(images);
    for (FaceImage &image : images)
        stbi_image_free(image.Pixels);
    if (!decoded)
        return false;

    // Mesh setup
    unsigned int skyboxIndices[] = {
        // front
        0, 1, 2,
        2, 1, 3,
        // right
        2, 3, 5,
        5, 3, 7,
        // back
        5, 7, 4,
        4, 7, 6,
        // left
        4, 6, 0,
        0, 6, 1,
        // top
        4, 0, 5,
        5, 0, 2,
        // bottom
        1, 6, 3,
        3, 6, 7};

    float skyboxVertices[] = {
        -1.0f, 1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        -1.0f, -1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        1.0f, 1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        1.0f, -1.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,

        -1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        -1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
        1.0f, -1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};

    m_Mesh = std::make_unique<Mesh>(skyboxVertices, skyboxIndices, 64, 36, true);
    return true;
}
