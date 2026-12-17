#pragma once
#include "Sald/Core/Core.h"

#include "Sald/Assets/AssetHandle.h"
#include "Sald/Renderer/3D/Mesh.h"
#include "Sald/Renderer/Texture.h"

#include <filesystem>
#include <memory>
#include <vector>

struct aiNode;
struct aiMesh;
struct aiScene;

namespace Sald
{
    class AssetManager;

    class Model
    {
    public:
        SALD_API Model();
        SALD_API ~Model();

        Model(const Model &) = delete;
        Model &operator=(const Model &) = delete;
        SALD_API Model(Model &&other) noexcept;
        SALD_API Model &operator=(Model &&other) noexcept;

        // Any format assimp reads. Each material's diffuse texture path is
        // taken relative to the model file; if there is no such file (models
        // often embed the author's absolute path), its file name is looked up
        // in the model file's folder. Textures are loaded through assets, so
        // models share them. Usually called through AssetManager::Load<Model>.
        SALD_API bool Load(const std::filesystem::path &file, AssetManager &assets);
        SALD_API void Clear();

        // The files the last Load read: the model and any it refers to, such as
        // an OBJ's .mtl (not the textures, which are assets of their own)
        const std::vector<std::filesystem::path> &GetSourceFiles() const { return m_SourceFiles; }

    private:
        // Drawn by Renderer3D (Submit); binds each mesh's texture, or fallback
        // for a material without one
        friend class Renderer3D;
        void Render(const Texture &fallback) const;

        void LoadNode(aiNode *node, const aiScene *scene);
        void LoadMesh(aiMesh *mesh, const aiScene *scene);
        void LoadMaterials(const aiScene *scene, const std::filesystem::path &folder, AssetManager &assets);

        std::vector<std::unique_ptr<Mesh>> m_MeshList;
        // One per material; empty where the material has no texture (or it failed to load)
        std::vector<AssetHandle<Texture>> m_TextureList;
        std::vector<unsigned int> m_MeshToTex;
        std::vector<std::filesystem::path> m_SourceFiles;
    };

}
