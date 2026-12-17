#pragma once
#include "Sald/Core/Core.h"

#include "Sald/Renderer/3D/Mesh.h"

#include <glad/glad.h>

#include <array>
#include <filesystem>
#include <memory>

namespace Sald
{
    // A cube map drawn behind everything (Environment::Sky). Usually loaded
    // through AssetManager::LoadSkybox, which shares it.
    class Skybox
    {
    public:
        // The six faces, in cube map order: +X, -X, +Y, -Y, +Z, -Z
        using Faces = std::array<std::filesystem::path, 6>;

        SALD_API Skybox();
        SALD_API ~Skybox();

        // Owns GL objects: moves, does not copy
        Skybox(const Skybox &) = delete;
        Skybox &operator=(const Skybox &) = delete;
        SALD_API Skybox(Skybox &&other) noexcept;
        SALD_API Skybox &operator=(Skybox &&other) noexcept;

        // Replaces this skybox; on failure it is left empty (draws nothing)
        SALD_API bool Load(const Faces &faces);

    private:
        // Drawn by Renderer3D (Environment::Sky), with the camera it set
        friend class Renderer3D;
        void Draw() const;

        // Decoded face image (stb_image), tightly packed, top row first
        struct FaceImage
        {
            int Width = 0, Height = 0, Channels = 0;
            unsigned char *Pixels = nullptr;
        };
        // GL side (Platform/OpenGL/OpenGLSkybox.cpp)
        void UploadCubeMap(const std::array<FaceImage, 6> &faces);
        void Clear();

        std::unique_ptr<Mesh> m_Mesh;
        GLuint m_TextureID = 0;
        // glValidateProgram is a debug check; run it on the first draw only
        mutable bool m_Validated = false;
    };

}
