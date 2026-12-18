#pragma once
#include "Sald/Core/Core.h"

#include "Sald/Renderer/Renderer.h"
#include "Sald/Scene/OrthographicCamera.h"

#include <glm/glm.hpp>

namespace Sald
{
    class Texture;

    // Part of a texture, from 0 to 1 on each axis; (0, 0) is the image's top left
    struct UVRect
    {
        glm::vec2 Min = glm::vec2(0.0f);
        glm::vec2 Max = glm::vec2(1.0f);
    };

    // Part of the framebuffer, in pixels from its bottom left
    struct Viewport
    {
        uint32_t X = 0, Y = 0, Width = 0, Height = 0;
    };

    // Textured, tinted quads with the engine's sprite shader; Sald::Draw
    // (Draw.h) has shorter calls for sprites, rectangles and text. Usable in any
    // app, also as an overlay after a Renderer3D scene in the same frame.
    class Renderer2D
    {
    public:
        // Sets the GL state 2D drawing needs (viewport over the whole
        // framebuffer, no depth test, alpha blending) and the camera. Quads draw in
        // submission order, so submit what is behind first.
        SALD_API static void BeginScene(const OrthographicCamera &camera);
        // The same, drawing only into part of the framebuffer
        SALD_API static void BeginScene(const OrthographicCamera &camera, const Viewport &viewport);
        // position: the quad's corner with the smallest x and y (top left when
        // y points down); size in the camera's units; rotation in degrees about
        // the quad's centre. texture nullptr: plain white. tint multiplies the
        // texture colour.
        SALD_API static void DrawQuad(const glm::vec2 &position, const glm::vec2 &size, float rotation = 0.0f,
                                      const Texture *texture = nullptr, const glm::vec4 &tint = glm::vec4(1.0f),
                                      const UVRect &uv = {});
        SALD_API static void EndScene();

    private:
        friend class Renderer;
        // Need the GL context; called by Renderer::Init / Renderer::Shutdown
        static void Init();
        static void Shutdown();
    };
}
