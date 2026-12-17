#pragma once

#include <string_view>

namespace Sald
{
    // Source of a file from SALD/src/Shaders, compiled into the library at build
    // time (cmake/EmbedShaders.cmake). Empty when there is no such file.
    std::string_view FindEmbeddedShader(std::string_view name);
}
