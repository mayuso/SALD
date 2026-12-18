#include "saldpch.h"
#include "Renderer2D.h"

#include "Sald/Core/Log.h"
#include "Sald/Renderer/QuadBuffer.h"
#include "Sald/Renderer/RenderCommand.h"
#include "Sald/Renderer/ShaderData.h"
#include "Sald/Renderer/ShaderLayout.h"
#include "Sald/Renderer/ShaderLibrary.h"
#include "Sald/Renderer/Texture.h"

#include <glm/gtc/matrix_transform.hpp>

#include <array>
#include <memory>
#include <vector>

namespace
{
    // Quads per flush: 40000 vertices, 1.4 MB
    constexpr uint32_t kMaxQuads = 10000;

    struct Renderer2DData
    {
        std::unique_ptr<Sald::QuadBuffer> Buffer;
        std::unique_ptr<Sald::Texture> White; // for untextured quads, always slot 0
        // The quads waiting for the next flush, in draw order
        std::vector<Sald::QuadVertex> Vertices;
        uint32_t QuadCount = 0;
        // Textures of the waiting quads; the sampler slot is the index
        std::array<const Sald::Texture *, Sald::MaxTextureSlots> Slots{};
        uint32_t SlotCount = 0;
        uint32_t MaxSlots = 0; // MaxTextureSlots, or fewer if the GPU has fewer
        bool InScene = false;
    };

    std::unique_ptr<Renderer2DData> s_Data;

    // Draws the waiting quads, one draw call, and starts a new batch
    void Flush()
    {
        if (s_Data->QuadCount == 0)
            return;

        for (uint32_t slot = 0; slot < s_Data->SlotCount; ++slot)
            s_Data->Slots[slot]->Use(Sald::TextureUnit::Sprite + slot);
        s_Data->Buffer->Draw(s_Data->Vertices.data(), s_Data->QuadCount);

        s_Data->QuadCount = 0;
        s_Data->SlotCount = 1; // slot 0 stays the white texture
    }

    // The sampler slot of a texture in the current batch; flushes first if all slots are taken
    uint32_t SlotOf(const Sald::Texture *texture)
    {
        if (!texture || texture == s_Data->White.get())
            return 0;
        for (uint32_t slot = 1; slot < s_Data->SlotCount; ++slot)
            if (s_Data->Slots[slot] == texture)
                return slot;

        if (s_Data->SlotCount == s_Data->MaxSlots)
            Flush();
        const uint32_t slot = s_Data->SlotCount++;
        s_Data->Slots[slot] = texture;
        return slot;
    }
}

void Sald::Renderer2D::Init()
{
    s_Data = std::make_unique<Renderer2DData>();

    s_Data->Buffer = QuadBuffer::Create(kMaxQuads);
    s_Data->Vertices.resize(static_cast<size_t>(kMaxQuads) * 4);

    const uint8_t white[] = {255, 255, 255, 255};
    s_Data->White = std::make_unique<Texture>(1, 1, white);
    s_Data->MaxSlots = ShaderLibrary::TextureSlots();
    s_Data->Slots[0] = s_Data->White.get();
    s_Data->SlotCount = 1;
}

void Sald::Renderer2D::Shutdown()
{
    s_Data.reset();
}

void Sald::Renderer2D::BeginScene(const OrthographicCamera &camera)
{
    const glm::uvec2 size = Renderer::GetFramebufferSize();
    BeginScene(camera, {.Width = size.x, .Height = size.y});
}

void Sald::Renderer2D::BeginScene(const OrthographicCamera &camera, const Viewport &viewport)
{
    if (s_Data->InScene)
        SALD_CORE_ERROR("Renderer2D::BeginScene called twice without EndScene");
    s_Data->InScene = true;

    RenderCommand::SetViewport(viewport.X, viewport.Y, viewport.Width, viewport.Height);
    RenderCommand::SetDepthTest(false);
    RenderCommand::SetBlend(true);

    ShaderData::SetCamera({.Projection = camera.GetProjectionMatrix()});
    ShaderLibrary::Get(EngineShader::Sprite).Bind();
}

void Sald::Renderer2D::DrawQuad(const glm::vec2 &position, const glm::vec2 &size, float rotation,
                                const Texture *texture, const glm::vec4 &tint, const UVRect &uv)
{
    if (!s_Data->InScene)
    {
        SALD_CORE_ERROR("Renderer2D::DrawQuad called outside BeginScene / EndScene");
        return;
    }

    // Either may flush the quads queued so far, which also empties the slots:
    // the buffer check comes first so the slot it hands out stays valid
    if (s_Data->QuadCount == kMaxQuads)
        Flush();
    const float slot = static_cast<float>(SlotOf(texture));

    // Scale first, then rotate about the centre, then move into place
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(position, 0.0f));
    model = glm::translate(model, glm::vec3(0.5f * size.x, 0.5f * size.y, 0.0f));
    model = glm::rotate(model, glm::radians(rotation), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::translate(model, glm::vec3(-0.5f * size.x, -0.5f * size.y, 0.0f));
    model = glm::scale(model, glm::vec3(size, 1.0f));

    // Corners of the unit square
    static constexpr glm::vec2 corners[4] = {{0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f}, {0.0f, 1.0f}};
    QuadVertex *vertex = &s_Data->Vertices[static_cast<size_t>(s_Data->QuadCount) * 4];
    for (const glm::vec2 &corner : corners)
    {
        *vertex++ = {glm::vec2(model * glm::vec4(corner, 0.0f, 1.0f)), glm::mix(uv.Min, uv.Max, corner), tint, slot};
    }
    ++s_Data->QuadCount;
}

void Sald::Renderer2D::EndScene()
{
    if (!s_Data->InScene)
        SALD_CORE_ERROR("Renderer2D::EndScene called without BeginScene");
    Flush();
    s_Data->InScene = false;
}
