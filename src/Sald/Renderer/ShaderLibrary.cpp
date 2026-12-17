#include "saldpch.h"
#include "Sald/Renderer/ShaderLibrary.h"

#include "Sald/Core/Log.h"
#include "Sald/Renderer/EmbeddedShaders.h"
#include "Sald/Renderer/RenderCommand.h"
#include "Sald/Renderer/ShaderLayout.h"

#include <algorithm>
#include <array>
#include <memory>
#include <string>
#include <string_view>

namespace
{
    struct ShaderFiles
    {
        const char *Vertex;
        const char *Geometry; // nullptr: no geometry stage
        const char *Fragment;
    };

    // Indexed by Sald::EngineShader
    constexpr std::array<ShaderFiles, 5> kFiles = {{
        {"Lit.vert", nullptr, "Lit.frag"},
        {"DirectionalShadow.vert", nullptr, "DirectionalShadow.frag"},
        {"OmniShadow.vert", "OmniShadow.geom", "OmniShadow.frag"},
        {"Skybox.vert", nullptr, "Skybox.frag"},
        {"Sprite.vert", nullptr, "Sprite.frag"},
    }};

    std::array<std::unique_ptr<Sald::Shader>, kFiles.size()> s_Shaders;

    std::string_view Embedded(std::string_view name)
    {
        std::string_view source = Sald::FindEmbeddedShader(name);
        if (source.empty())
            SALD_CORE_ERROR("Engine shader file {0} is not embedded", name);
        return source;
    }

    // GLSL 3.30 has no #include: replace each `#include "File.glsl"` line with
    // that embedded file (one level deep)
    std::string ResolveIncludes(std::string_view source)
    {
        std::string result;
        size_t start = 0;
        while (start < source.size())
        {
            size_t end = source.find('\n', start);
            if (end == std::string_view::npos)
                end = source.size();
            else
                ++end;
            std::string_view line = source.substr(start, end - start);

            constexpr std::string_view directive = "#include \"";
            if (line.starts_with(directive))
            {
                size_t close = line.find('"', directive.size());
                std::string_view name = line.substr(directive.size(), close - directive.size());
                result += Embedded(name);
                result += '\n';
            }
            else
            {
                result += line;
            }
            start = end;
        }
        return result;
    }

    // Every engine shader starts with the same header, so the files carry no
    // #version line ("core" is also GLSL 3.30's default profile). The light
    // limits and the texture slot count come from ShaderLayout.h (and the GPU),
    // the one place they are defined.
    std::string Prepare(const char *file)
    {
        if (!file)
            return {};
        std::string source = "#version 330 core\n";
        source += "#define MAX_POINT_LIGHTS " + std::to_string(Sald::MaxPointLights) + "\n";
        source += "#define MAX_SPOT_LIGHTS " + std::to_string(Sald::MaxSpotLights) + "\n";
        source += "#define MAX_TEXTURE_SLOTS " + std::to_string(Sald::ShaderLibrary::TextureSlots()) + "\n";
        source += "#line 1\n";
        source += ResolveIncludes(Embedded(file));
        return source;
    }
}

Sald::Shader &Sald::ShaderLibrary::Get(EngineShader shader)
{
    const size_t index = static_cast<size_t>(shader);
    std::unique_ptr<Shader> &slot = s_Shaders[index];
    if (!slot)
    {
        const ShaderFiles &files = kFiles[index];
        slot = std::make_unique<Shader>();
        slot->CreateFromSource(Prepare(files.Vertex), Prepare(files.Geometry), Prepare(files.Fragment));
    }
    return *slot;
}

uint32_t Sald::ShaderLibrary::TextureSlots()
{
    static const uint32_t slots =
        std::min(static_cast<uint32_t>(MaxTextureSlots), RenderCommand::GetMaxTextureUnits());
    return slots;
}

void Sald::ShaderLibrary::Shutdown()
{
    for (std::unique_ptr<Shader> &shader : s_Shaders)
    {
        if (shader)
            shader->ClearShader();
        shader.reset();
    }
}
