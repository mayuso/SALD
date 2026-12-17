#include "saldpch.h"
#include "Sald/Renderer/3D/Model.h"

#include "Sald/Assets/AssetManager.h"
#include "Sald/Core/Log.h"
#include "Sald/Renderer/ShaderLayout.h"

#include <assimp/DefaultIOSystem.h>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>

namespace
{
    // Assimp's file access, noting each file it opens (the model and, for an
    // OBJ, its .mtl), so a reload can tell when any of them changed
    class RecordingIOSystem : public Assimp::IOSystem
    {
    public:
        std::vector<std::filesystem::path> Files;

        bool Exists(const char *file) const override { return m_Default.Exists(file); }
        char getOsSeparator() const override { return m_Default.getOsSeparator(); }
        bool ComparePaths(const char *one, const char *second) const override { return m_Default.ComparePaths(one, second); }
        void Close(Assimp::IOStream *stream) override { m_Default.Close(stream); }

        Assimp::IOStream *Open(const char *file, const char *mode = "rb") override
        {
            Assimp::IOStream *stream = m_Default.Open(file, mode);
            if (stream)
                Files.push_back(std::filesystem::path(file).lexically_normal());
            return stream;
        }

    private:
        Assimp::DefaultIOSystem m_Default; // final: wrapped, not derived from
    };
}

Sald::Model::Model()
{
}

Sald::Model::~Model()
{
}

Sald::Model::Model(Model &&other) noexcept = default;
Sald::Model &Sald::Model::operator=(Model &&other) noexcept = default;

void Sald::Model::Render(const Texture &fallback) const
{
    for (size_t i = 0; i < m_MeshList.size(); i++)
    {
        unsigned int materialIndex = m_MeshToTex[i];
        const Texture *texture = &fallback;
        if (materialIndex < m_TextureList.size() && m_TextureList[materialIndex])
            texture = m_TextureList[materialIndex].Get();
        texture->Use(TextureUnit::ObjectTexture);
        m_MeshList[i]->RenderMesh();
    }
}

bool Sald::Model::Load(const std::filesystem::path &file, AssetManager &assets)
{
    Clear();

    Assimp::Importer importer;
    auto io = std::make_unique<RecordingIOSystem>();
    const RecordingIOSystem &opened = *io;
    importer.SetIOHandler(io.release()); // the importer owns and deletes it
    const aiScene *scene = importer.ReadFile(file.string(), aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenSmoothNormals | aiProcess_JoinIdenticalVertices);
    m_SourceFiles = opened.Files;

    if (!scene)
    {
        SALD_CORE_ERROR("Model ({0}) failed to load: {1}", file.string(), importer.GetErrorString());
        return false;
    }
    LoadNode(scene->mRootNode, scene);
    LoadMaterials(scene, file.parent_path(), assets);
    return true;
}

void Sald::Model::LoadNode(aiNode *node, const aiScene *scene)
{
    for (size_t i = 0; i < node->mNumMeshes; i++)
    {
        LoadMesh(scene->mMeshes[node->mMeshes[i]], scene);
    }

    for (size_t i = 0; i < node->mNumChildren; i++)
    {
        LoadNode(node->mChildren[i], scene);
    }
}
void Sald::Model::LoadMesh(aiMesh *mesh, const aiScene *scene)
{
    std::vector<GLfloat> vertices;
    std::vector<unsigned int> indices;
    vertices.reserve((size_t)mesh->mNumVertices * 8); // position + uv + normal
    indices.reserve((size_t)mesh->mNumFaces * 3);     // triangulated on import

    for (size_t i = 0; i < mesh->mNumVertices; i++)
    {
        vertices.insert(vertices.end(), {mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z});
        if (mesh->mTextureCoords[0])
        {
            vertices.insert(vertices.end(), {mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y});
        }
        else
        {
            vertices.insert(vertices.end(), {0.0f, 0.0f});
        }
        // Outward normals, as imported (the lighting shader expects them so)
        vertices.insert(vertices.end(), {mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z});
    }
    for (size_t i = 0; i < mesh->mNumFaces; i++)
    {
        const aiFace &face = mesh->mFaces[i]; // copying an aiFace reallocates its index array
        for (size_t j = 0; j < face.mNumIndices; j++)
        {
            indices.push_back(face.mIndices[j]);
        }
    }

    if (vertices.empty() || indices.empty())
    {
        SALD_CORE_WARN("Skipping empty mesh '{0}'", mesh->mName.C_Str());
        return;
    }

    m_MeshList.push_back(std::make_unique<Mesh>(vertices.data(), indices.data(), (unsigned int)vertices.size(), (unsigned int)indices.size(), true));
    m_MeshToTex.push_back(mesh->mMaterialIndex);
}

void Sald::Model::LoadMaterials(const aiScene *scene, const std::filesystem::path &folder, AssetManager &assets)
{
    m_TextureList.resize(scene->mNumMaterials);

    for (size_t i = 0; i < scene->mNumMaterials; i++)
    {
        aiMaterial *material = scene->mMaterials[i];
        if (!material->GetTextureCount(aiTextureType_DIFFUSE))
            continue;

        aiString path;
        if (material->GetTexture(aiTextureType_DIFFUSE, 0, &path) != AI_SUCCESS)
            continue;

        // Relative to the model file. Failing that, its file name in the model's
        // folder: models often embed the author's absolute path (on another OS
        // it may not even parse as absolute)
        std::string name(path.data);
        std::filesystem::path texture = folder / name;
        std::error_code error;
        if (std::filesystem::path(name).is_absolute() || !std::filesystem::is_regular_file(texture, error))
        {
            size_t separator = name.find_last_of("/\\");
            if (separator != std::string::npos)
            {
                name.erase(0, separator + 1);
            }
            texture = folder / name;
        }
        // Empty if it fails to load: Render uses the fallback
        m_TextureList[i] = assets.Load<Texture>(texture);
    }
}

void Sald::Model::Clear()
{
    m_MeshList.clear();
    m_TextureList.clear();
    m_MeshToTex.clear();
    m_SourceFiles.clear();
}
