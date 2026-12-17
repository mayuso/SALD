#pragma once
#include "Sald/Core/Core.h"

#include "Sald/Renderer/Renderer.h"
#include "Sald/Scene/OrthographicCamera.h"

#include <glm/glm.hpp>

namespace Sald
{
    class Texture;

    // Textured, tinted quads with the engine's sprite shader. Usable in any
    // app, also as an overlay after a Renderer3D scene in the same frame.
    class Renderer2D
    {
    public:
        // Sets the GL state 2D drawing needs (viewport over the whole
        // framebuffer, no depth test, no blending) and the camera
        SALD_API static void BeginScene(const OrthographicCamera &camera);
        // position: the quad's corner with the smallest x and y (top left when
        // y points down); size in the camera's units; rotation in degrees about
        // the quad's centre. texture nullptr: plain white. tint multiplies the
        // texture colour.
        SALD_API static void DrawQuad(const glm::vec2 &position, const glm::vec2 &size, float rotation = 0.0f,
                                      const Texture *texture = nullptr, const glm::vec4 &tint = glm::vec4(1.0f));
        SALD_API static void EndScene();

    private:
        friend class Renderer;
        // Need the GL context; called by Renderer::Init / Renderer::Shutdown
        static void Init();
        static void Shutdown();
    };
}
