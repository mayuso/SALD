#include "saldpch.h"
#include "Renderer3D.h"

#include "Sald/Core/Log.h"
#include "Sald/Light/Lighting.h"
#include "Sald/Light/OmniShadowMap.h"
#include "Sald/Light/ShadowMap.h"
#include "Sald/Renderer/3D/Mesh.h"
#include "Sald/Renderer/3D/Model.h"
#include "Sald/Renderer/RenderCommand.h"
#include "Sald/Renderer/ShaderData.h"
#include "Sald/Renderer/ShaderLayout.h"
#include "Sald/Renderer/ShaderLibrary.h"
#include "Sald/Renderer/Texture.h"
#include "Sald/Skybox.h"

#include <algorithm>
#include <memory>
#include <vector>

namespace
{
    // One Submit; exactly one of Mesh and Model is set
    struct DrawItem
    {
        const Sald::Mesh *Mesh = nullptr;
        const Sald::Model *Model = nullptr;
        Sald::Material Material;
        glm::mat4 Transform = glm::mat4(1.0f);
        glm::mat4 NormalMatrix = glm::mat4(1.0f);
    };

    struct Renderer3DData
    {
        // The open scene
        bool InScene = false;
        Sald::CameraData Camera;
        Sald::DirectionalLight Directional;
        std::vector<Sald::PointLight> PointLights;
        std::vector<Sald::SpotLight> SpotLights;
        const Sald::Skybox *Sky = nullptr;
        Sald::FogSettings Fog;
        Sald::ShadowSettings Shadows;
        std::vector<DrawItem> Queue;

        // Shadow maps, kept between frames. Each light has the map at its index.
        std::unique_ptr<Sald::ShadowMap> DirectionalShadow;
        std::vector<Sald::OmniShadowMap> PointShadows;
        std::vector<Sald::OmniShadowMap> SpotShadows;
        // Settings the omni maps were created with
        uint32_t OmniMapSize = 0;
        float OmniNearPlane = 0.0f, OmniFarPlane = 0.0f;

        std::unique_ptr<Sald::Texture> White; // meshes without a texture
        // glValidateProgram is a debug check; run it on the first frame only
        bool Validated = false;
    };

    std::unique_ptr<Renderer3DData> s_Data;

    void EnsureOmniShadows(std::vector<Sald::OmniShadowMap> &maps, size_t count)
    {
        const Sald::ShadowSettings &settings = s_Data->Shadows;
        while (maps.size() < count)
            maps.emplace_back(settings.OmniMapSize, settings.OmniNearPlane, settings.OmniFarPlane);
    }

    // Creates the shadow maps the open scene needs, recreating them when the
    // settings changed since they were made
    void UpdateShadowMaps()
    {
        const Sald::ShadowSettings &settings = s_Data->Shadows;

        const uint32_t directionalSize = settings.DirectionalMapSize;
        if (directionalSize == 0)
            s_Data->DirectionalShadow.reset();
        else if (!s_Data->DirectionalShadow || s_Data->DirectionalShadow->GetShadowWidth() != directionalSize)
            s_Data->DirectionalShadow = std::make_unique<Sald::ShadowMap>(directionalSize, directionalSize);

        if (settings.OmniMapSize != s_Data->OmniMapSize || settings.OmniNearPlane != s_Data->OmniNearPlane ||
            settings.OmniFarPlane != s_Data->OmniFarPlane)
        {
            s_Data->PointShadows.clear();
            s_Data->SpotShadows.clear();
            s_Data->OmniMapSize = settings.OmniMapSize;
            s_Data->OmniNearPlane = settings.OmniNearPlane;
            s_Data->OmniFarPlane = settings.OmniFarPlane;
        }
        EnsureOmniShadows(s_Data->PointShadows, s_Data->PointLights.size());
        EnsureOmniShadows(s_Data->SpotShadows, s_Data->SpotLights.size());
    }

    void Validate(Sald::Shader &shader)
    {
        if (!s_Data->Validated)
            shader.Validate();
    }
}

void Sald::Renderer3D::DrawShadowCasters(Shader &shader)
{
    for (const DrawItem &item : s_Data->Queue)
    {
        shader.SetModel(item.Transform);
        if (item.Model)
            item.Model->Render(*s_Data->White);
        else
            item.Mesh->RenderMesh();
    }
}

void Sald::Renderer3D::OmniShadowPass(OmniShadowMap &shadow, const glm::vec3 &lightPosition)
{
    Shader &shader = shadow.BeginPass(lightPosition);
    Validate(shader);
    DrawShadowCasters(shader);
    shadow.EndPass();
}

void Sald::Renderer3D::DrawSubmissions(Shader &shader)
{
    for (const DrawItem &item : s_Data->Queue)
    {
        shader.SetModel(item.Transform);
        shader.SetNormalMatrix(item.NormalMatrix);
        shader.SetMaterial(item.Material);
        if (item.Model)
        {
            item.Model->Render(*s_Data->White); // binds its own textures; white where a material has none
        }
        else
        {
            const Texture *texture = item.Material.Texture ? item.Material.Texture.Get() : s_Data->White.get();
            texture->Use(TextureUnit::ObjectTexture);
            item.Mesh->RenderMesh();
        }
    }
}

void Sald::Renderer3D::Init()
{
    s_Data = std::make_unique<Renderer3DData>();
    const uint8_t white[] = {255, 255, 255, 255};
    s_Data->White = std::make_unique<Texture>(1, 1, white);
    Renderer::AtShutdown(&Renderer3D::Shutdown);
}

void Sald::Renderer3D::Shutdown()
{
    s_Data.reset();
}

void Sald::Renderer3D::BeginScene(const Camera &camera, const Environment &environment)
{
    if (!s_Data)
        Init();
    if (s_Data->InScene)
        SALD_CORE_ERROR("Renderer3D::BeginScene called twice without EndScene");
    s_Data->InScene = true;
    s_Data->Queue.clear();

    const glm::uvec2 size = Renderer::GetFramebufferSize();
    const float aspectRatio = (float)size.x / (float)size.y;
    s_Data->Camera = {.View = camera.CalculateViewMatrix(),
                      .Projection = camera.GetProjectionMatrix(aspectRatio),
                      .EyePosition = camera.GetCameraPosition()};

    if (environment.PointLights.size() > MaxPointLights || environment.SpotLights.size() > MaxSpotLights)
        SALD_CORE_WARN("Renderer3D: {0} point and {1} spot lights; only {2} and {3} are drawn",
                       environment.PointLights.size(), environment.SpotLights.size(), MaxPointLights,
                       MaxSpotLights);
    const size_t pointCount = std::min<size_t>(environment.PointLights.size(), MaxPointLights);
    const size_t spotCount = std::min<size_t>(environment.SpotLights.size(), MaxSpotLights);

    s_Data->Directional = environment.Directional;
    s_Data->PointLights.assign(environment.PointLights.begin(), environment.PointLights.begin() + pointCount);
    s_Data->SpotLights.assign(environment.SpotLights.begin(), environment.SpotLights.begin() + spotCount);
    s_Data->Sky = environment.Sky;
    s_Data->Fog = environment.Fog;
    s_Data->Shadows = environment.Shadows;
}

void Sald::Renderer3D::Submit(const Mesh &mesh, const Material &material, const glm::mat4 &transform)
{
    if (!s_Data || !s_Data->InScene)
    {
        SALD_CORE_ERROR("Renderer3D::Submit called outside BeginScene / EndScene");
        return;
    }
    s_Data->Queue.push_back({.Mesh = &mesh,
                             .Material = material,
                             .Transform = transform,
                             .NormalMatrix = glm::mat4(glm::transpose(glm::inverse(glm::mat3(transform))))});
}

void Sald::Renderer3D::Submit(const Model &model, const Material &material, const glm::mat4 &transform)
{
    if (!s_Data || !s_Data->InScene)
    {
        SALD_CORE_ERROR("Renderer3D::Submit called outside BeginScene / EndScene");
        return;
    }
    s_Data->Queue.push_back({.Model = &model,
                             .Material = material,
                             .Transform = transform,
                             .NormalMatrix = glm::mat4(glm::transpose(glm::inverse(glm::mat3(transform))))});
}

void Sald::Renderer3D::EndScene()
{
    if (!s_Data || !s_Data->InScene)
    {
        SALD_CORE_ERROR("Renderer3D::EndScene called without BeginScene");
        return;
    }
    s_Data->InScene = false;

    RenderCommand::SetDepthTest(true);
    RenderCommand::SetDepthWrite(true);
    RenderCommand::SetBlend(false);

    // Shadow passes; each binds its own framebuffer and viewport
    UpdateShadowMaps();
    const glm::mat4 directionalTransform =
        s_Data->Shadows.DirectionalTransform.value_or(Lighting::DirectionalLightTransform(s_Data->Directional));
    if (s_Data->DirectionalShadow)
    {
        Shader &shader = s_Data->DirectionalShadow->BeginPass(directionalTransform);
        Validate(shader);
        DrawShadowCasters(shader);
        s_Data->DirectionalShadow->EndPass();
    }
    for (size_t i = 0; i < s_Data->PointLights.size(); i++)
        OmniShadowPass(s_Data->PointShadows[i], s_Data->PointLights[i].Position);
    for (size_t i = 0; i < s_Data->SpotLights.size(); i++)
        OmniShadowPass(s_Data->SpotShadows[i], s_Data->SpotLights[i].Position);

    // Main pass, into the default framebuffer
    const glm::uvec2 size = Renderer::GetFramebufferSize();
    RenderCommand::SetViewport(0, 0, size.x, size.y);
    ShaderData::SetCamera(s_Data->Camera);

    if (s_Data->Sky)
        s_Data->Sky->Draw();

    Shader &shader = ShaderLibrary::Get(EngineShader::Lit);
    shader.Bind();
    Lighting::Apply({.Directional = s_Data->Directional,
                     .DirectionalLightTransform = directionalTransform,
                     .DirectionalShadow = s_Data->DirectionalShadow.get(),
                     .PointLights = s_Data->PointLights,
                     .PointShadows = std::span<const OmniShadowMap>(s_Data->PointShadows.data(),
                                                                    s_Data->PointLights.size()),
                     .SpotLights = s_Data->SpotLights,
                     .SpotShadows = std::span<const OmniShadowMap>(s_Data->SpotShadows.data(),
                                                                   s_Data->SpotLights.size()),
                     .Fog = s_Data->Fog});
    Validate(shader);
    DrawSubmissions(shader);

    s_Data->Queue.clear();
    s_Data->Validated = true;
}
