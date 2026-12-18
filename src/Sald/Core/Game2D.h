#pragma once
#include "Sald/Core/Core.h"

#include "Sald/Assets/AssetManager.h"
#include "Sald/Core/Layer.h"
#include "Sald/Renderer/2D/Draw.h"
#include "Sald/Scene/OrthographicCamera.h"

#include <glm/glm.hpp>

#include <filesystem>

namespace Sald
{
    // Base class for a 2D game. Override OnUpdate for the game's logic and
    // OnDraw to draw it with Sald::Draw; start it with Sald::Run.
    //
    // The game always sees a view of the same size, with (0, 0) at the top left
    // and y pointing down. The view is scaled to the window keeping its shape;
    // what is left over shows the clear colour (Application::SetClearColor).
    class Game2D : public Layer
    {
    public:
        // The view has the size the window was created with
        SALD_API Game2D();
        SALD_API Game2D(float viewWidth, float viewHeight);

        SALD_API void OnRender() final;

    protected:
        // Inside a Renderer2D scene of the view
        virtual void OnDraw() = 0;

        const glm::vec2 &GetViewSize() const { return m_ViewSize; }

        // These can initialise members. Paths are under the asset root, the
        // executable's folder. An empty handle if the file fails to load.
        SALD_API static AssetHandle<Texture> LoadTexture(const std::filesystem::path &path,
                                                         TextureFilter filter = TextureFilter::Linear);
        SALD_API static AssetHandle<Font> LoadFont(const std::filesystem::path &path);
        // Where an asset file is, for files the game reads itself
        SALD_API static std::filesystem::path ResolvePath(const std::filesystem::path &path);

    private:
        glm::vec2 m_ViewSize;
        OrthographicCamera m_Camera;
    };
}
