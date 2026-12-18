#include "saldpch.h"
#include "Sald/Assets/AssetManager.h"

#include "Sald/Assets/ExecutableFolder.h"
#include "Sald/Core/Log.h"
#include "Sald/Renderer/2D/Font.h"
#include "Sald/Renderer/Texture.h"

#include <algorithm>
#include <system_error>

Sald::AssetManager::AssetManager()
    : m_Root(ExecutableFolder())
{
}

Sald::AssetManager::~AssetManager()
{
}

void Sald::AssetManager::SetRoot(const std::filesystem::path &root)
{
    m_Root = std::filesystem::absolute(root).lexically_normal();
}

std::filesystem::path Sald::AssetManager::Resolve(const std::filesystem::path &path) const
{
    if (path.is_absolute())
        return path.lexically_normal();
    return (m_Root / path).lexically_normal();
}

std::vector<Sald::AssetManager::SourceFile> Sald::AssetManager::Stamp(const Paths &files)
{
    std::vector<SourceFile> stamped;
    stamped.reserve(files.size());
    for (const std::filesystem::path &file : files)
    {
        std::error_code error;
        std::filesystem::file_time_type time = std::filesystem::last_write_time(file, error);
        stamped.push_back({file, error ? std::filesystem::file_time_type::min() : time});
    }
    return stamped;
}

size_t Sald::AssetManager::ReloadChanged()
{
    // Reloading a model loads its textures, which may add entries: walk a copy
    // of the keys and look each one up again
    std::vector<Key> keys;
    keys.reserve(m_Assets.size());
    for (const auto &[key, entry] : m_Assets)
        keys.push_back(key);

    size_t reloaded = 0;
    for (const Key &key : keys)
    {
        auto it = m_Assets.find(key);
        if (it == m_Assets.end())
            continue;
        std::shared_ptr<void> asset = it->second.Asset.lock();
        if (!asset)
            continue;

        Paths sourceFiles;
        for (const SourceFile &source : it->second.Sources)
            sourceFiles.push_back(source.File);
        std::vector<SourceFile> now = Stamp(sourceFiles);
        bool changed = false;
        for (size_t i = 0; i < now.size(); ++i)
            changed |= now[i].WriteTime != it->second.Sources[i].WriteTime;
        if (!changed)
            continue;

        const Paths files = it->second.Files;
        std::string name = files.front().string();
        if (files.size() > 1)
            name += " and " + std::to_string(files.size() - 1) + " more";
        auto reload = it->second.Reload; // the entry may move while it runs
        Paths sources = reload(asset.get(), files);
        Entry &entry = m_Assets[key];
        if (sources.empty())
        {
            SALD_CORE_ERROR("Reloading {0} failed; keeping the loaded one", name);
            entry.Sources = std::move(now); // try again only after the next change
            continue;
        }
        entry.Sources = Stamp(sources);
        SALD_CORE_LOG("Reloaded {0}", name);
        ++reloaded;
    }
    return reloaded;
}

template <>
Sald::AssetHandle<Sald::Texture> Sald::AssetManager::Load<Sald::Texture>(const std::filesystem::path &path)
{
    return GetOrLoad<Texture>(
        {path},
        [](const Paths &files) {
            auto texture = std::make_shared<Texture>();
            return texture->Load(files[0].string()) ? texture : nullptr;
        },
        [](const Texture &, const Paths &files) { return files; });
}

template <>
Sald::AssetHandle<Sald::Font> Sald::AssetManager::Load<Sald::Font>(const std::filesystem::path &path)
{
    return GetOrLoad<Font>(
        {path},
        [](const Paths &files) {
            auto font = std::make_shared<Font>();
            return font->Load(files[0]) ? font : nullptr;
        },
        [](const Font &, const Paths &files) { return files; });
}
