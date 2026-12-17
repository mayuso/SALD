#pragma once

#include <memory>
#include <utility>

namespace Sald
{
    class AssetManager;

    // A shared reference to an asset, usually loaded by AssetManager. Copies
    // share the asset, which is freed when the last handle to it goes. An empty
    // handle (default-constructed, or from a failed load) converts to false.
    template <typename T>
    class AssetHandle
    {
    public:
        AssetHandle() = default;

        // An asset made in code (e.g. a Mesh from vertices) rather than loaded
        // from a file: shared and freed the same way, but not cached or
        // reloaded by AssetManager
        template <typename... Args>
        static AssetHandle Create(Args &&...args)
        {
            return AssetHandle(std::make_shared<T>(std::forward<Args>(args)...));
        }

        T *Get() const { return m_Asset.get(); }
        T *operator->() const { return m_Asset.get(); }
        T &operator*() const { return *m_Asset; }
        explicit operator bool() const { return m_Asset != nullptr; }
        bool operator==(const AssetHandle &other) const = default;

    private:
        friend class AssetManager;
        explicit AssetHandle(std::shared_ptr<T> asset) : m_Asset(std::move(asset)) {}

        std::shared_ptr<T> m_Asset;
    };
}
