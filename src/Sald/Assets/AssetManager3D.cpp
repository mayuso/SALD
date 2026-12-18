#include "saldpch.h"
#include "Sald/Assets/AssetManager.h"

// The 3D asset types of AssetManager: part of sald3d, not of sald

#include "Sald/Renderer/3D/Model.h"
#include "Sald/Skybox.h"

#include <algorithm>

template <>
Sald::AssetHandle<Sald::Model> Sald::AssetManager::Load<Sald::Model>(const std::filesystem::path &path)
{
    return GetOrLoad<Model>(
        {path},
        [this](const Paths &files) {
            auto model = std::make_shared<Model>();
            return model->Load(files[0], *this) ? model : nullptr;
        },
        [](const Model &model, const Paths &files) {
            Paths sources = model.GetSourceFiles();
            return sources.empty() ? files : sources;
        });
}

Sald::AssetHandle<Sald::Skybox> Sald::AssetManager::LoadSkybox(const std::array<std::filesystem::path, 6> &faces)
{
    return GetOrLoad<Skybox>(
        Paths(faces.begin(), faces.end()),
        [](const Paths &files) {
            Skybox::Faces resolved;
            std::copy(files.begin(), files.end(), resolved.begin());
            auto skybox = std::make_shared<Skybox>();
            return skybox->Load(resolved) ? skybox : nullptr;
        },
        [](const Skybox &, const Paths &files) { return files; });
}
