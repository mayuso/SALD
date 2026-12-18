#pragma once
#include "Sald/Core/Core.h"
#include "Sald/Assets/AssetHandle.h"

#include <array>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <typeindex>
#include <utility>
#include <vector>

namespace Sald
{
    class Font;
    class Model;
    class Skybox;
    class Texture;

    // Loads asset files once and hands out shared handles to them. Owned by
    // Application (Application::GetAssets). Relative paths are under the asset
    // root: the executable's folder unless --assets <dir> or SetRoot says
    // otherwise, so the working directory never matters.
    class AssetManager
    {
    public:
        // The root is the executable's folder
        SALD_API AssetManager();
        SALD_API ~AssetManager();
        AssetManager(const AssetManager &) = delete;
        AssetManager &operator=(const AssetManager &) = delete;

        const std::filesystem::path &GetRoot() const { return m_Root; }
        // A relative root is taken relative to the current working directory
        SALD_API void SetRoot(const std::filesystem::path &root);

        // The file a path names: a relative path is under the root, an
        // absolute one is used as it is. For files the app reads itself.
        SALD_API std::filesystem::path Resolve(const std::filesystem::path &path) const;

        // The asset in the file at path (see Resolve), loaded on first use.
        // While any handle to it is alive, the same asset is returned. An empty
        // handle if the file fails to load.
        template <typename T>
        AssetHandle<T> Load(const std::filesystem::path &path);

        // A skybox from six face images (see Resolve), in cube map order: +X,
        // -X, +Y, -Y, +Z, -Z. Shared like Load: one load per set of faces.
        // Needs the sald3d library.
        SALD_API AssetHandle<Skybox> LoadSkybox(const std::array<std::filesystem::path, 6> &faces);

        // Loads again every live asset whose files changed since it was
        // loaded (for a model: the model file or, e.g., its .mtl). The asset
        // is replaced in place, so handles and raw pointers to it stay valid;
        // if the new file fails to load, the old asset stays. Returns how many
        // were reloaded. Application calls it on F5 in debug builds.
        SALD_API size_t ReloadChanged();

    private:
        using Paths = std::vector<std::filesystem::path>;
        struct SourceFile
        {
            std::filesystem::path File;
            std::filesystem::file_time_type WriteTime;
        };
        // One entry per asset type and file; it does not keep the asset alive
        using Key = std::pair<std::type_index, std::string>;
        struct Entry
        {
            std::weak_ptr<void> Asset;
            Paths Files;                     // what it was loaded from
            std::vector<SourceFile> Sources; // as they were at the last load
            // Loads Files into the live asset; returns its source files, or
            // none (and leaves the asset as it was) if the load fails
            std::function<Paths(void *asset, const Paths &files)> Reload;
        };

        // The live asset of type T made from these files (resolved here), or
        // load(files) and cache it. sources(asset, files) lists every file the
        // asset was made from (for a model, its .mtl too).
        template <typename T, typename LoadFunction, typename SourcesFunction>
        AssetHandle<T> GetOrLoad(Paths files, LoadFunction load, SourcesFunction sources);

        // Each file with its current last-write time
        SALD_API static std::vector<SourceFile> Stamp(const Paths &files);

        std::filesystem::path m_Root;
        std::map<Key, Entry> m_Assets;
    };

    template <typename T, typename LoadFunction, typename SourcesFunction>
    AssetHandle<T> AssetManager::GetOrLoad(Paths files, LoadFunction load, SourcesFunction sources)
    {
        std::string name;
        for (std::filesystem::path &file : files)
        {
            file = Resolve(file);
            name += file.generic_string() + '\n';
        }
        const Key key{std::type_index(typeid(T)), name};

        if (auto it = m_Assets.find(key); it != m_Assets.end())
        {
            if (std::shared_ptr<void> asset = it->second.Asset.lock())
                return AssetHandle<T>(std::static_pointer_cast<T>(asset));
            m_Assets.erase(it); // every handle went: load it again
        }

        std::shared_ptr<T> asset = load(files);
        if (!asset)
            return {};
        m_Assets[key] = Entry{
            .Asset = asset,
            .Files = files,
            .Sources = Stamp(sources(*asset, files)),
            .Reload = [load, sources](void *live, const Paths &files) -> Paths {
                std::shared_ptr<T> fresh = load(files);
                if (!fresh)
                    return {};
                T &asset = *static_cast<T *>(live);
                if constexpr (requires { fresh->CopySettings(asset); })
                    fresh->CopySettings(asset);
                asset = std::move(*fresh);
                return sources(asset, files);
            }};
        return AssetHandle<T>(std::move(asset));
    }

    // The asset types AssetManager::Load knows
    template <>
    SALD_API AssetHandle<Texture> AssetManager::Load<Texture>(const std::filesystem::path &path);
    template <>
    SALD_API AssetHandle<Font> AssetManager::Load<Font>(const std::filesystem::path &path);
    // Its textures are loaded through this manager too (see Model::Load). Needs
    // the sald3d library.
    template <>
    SALD_API AssetHandle<Model> AssetManager::Load<Model>(const std::filesystem::path &path);
}
