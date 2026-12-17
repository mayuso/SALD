#pragma once
#include "Sald/Core/Core.h"

#include "Sald/Renderer/RendererStats.h"

#include <cstdint>
#include <string>

namespace Sald
{
    // Writes the frame drawn since the last buffer swap to `path` as an RGB PNG.
    // Call it after rendering and before the swap. Returns false (and logs why)
    // when the file could not be written.
    SALD_API bool SaveScreenshot(const std::string &path, uint32_t width, uint32_t height);

    // Writes the stats of the frame just rendered to `path` as JSON:
    // {"frame": N, "drawCalls": N, "vertices": N, "indices": N}. Capture mode
    // writes them to <screenshot>.json. Returns false (and logs why) when the
    // file could not be written.
    SALD_API bool SaveRendererStats(const std::string &path, uint64_t frame, const RendererStats &stats);
}
