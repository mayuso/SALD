#pragma once
#include "Sald/Assets/AssetHandle.h"

namespace Sald
{
    class Texture;

    // How Renderer3D shades a surface: its specular response (read by the lit
    // shader, Shader::SetMaterial) and its texture
    struct Material
    {
        float SpecularIntensity = 0.0f;
        float Shininess = 0.0f; // A.K.A specular power
        // Used for meshes; empty: plain white. Models use their own textures.
        AssetHandle<Sald::Texture> Texture;
    };

}
