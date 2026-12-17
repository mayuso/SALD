#pragma once

#include <filesystem>

namespace Sald
{
    // The folder of the running executable; the working directory if the OS
    // cannot tell. Used by AssetManager for its default root.
    std::filesystem::path ExecutableFolder();
}
