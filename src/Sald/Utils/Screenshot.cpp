#include "saldpch.h"
#include "Sald/Utils/Screenshot.h"

#include "Sald/Core/Log.h"
#include "Sald/Renderer/RenderCommand.h"

#include <algorithm>
#include <fstream>
#include <vector>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

bool Sald::SaveScreenshot(const std::string &path, uint32_t width, uint32_t height)
{
    if (width == 0 || height == 0)
    {
        SALD_CORE_ERROR("Screenshot skipped: the window has no size");
        return false;
    }

    std::vector<uint8_t> pixels;
    RenderCommand::ReadFramebuffer(width, height, pixels);

    // OpenGL returns the bottom row first, PNG starts at the top
    const size_t rowSize = static_cast<size_t>(width) * 3;
    for (uint32_t top = 0, bottom = height - 1; top < bottom; ++top, --bottom)
    {
        std::swap_ranges(pixels.begin() + top * rowSize, pixels.begin() + (top + 1) * rowSize,
                         pixels.begin() + bottom * rowSize);
    }

    if (!stbi_write_png(path.c_str(), static_cast<int>(width), static_cast<int>(height), 3, pixels.data(),
                        static_cast<int>(rowSize)))
    {
        SALD_CORE_ERROR("Could not write screenshot to {}", path);
        return false;
    }

    SALD_CORE_LOG("Screenshot written to {} ({}x{})", path, width, height);
    return true;
}

bool Sald::SaveRendererStats(const std::string &path, uint64_t frame, const RendererStats &stats)
{
    std::ofstream file(path, std::ios::trunc);
    if (file)
    {
        file << "{\n"
             << "  \"frame\": " << frame << ",\n"
             << "  \"drawCalls\": " << stats.DrawCalls << ",\n"
             << "  \"vertices\": " << stats.Vertices << ",\n"
             << "  \"indices\": " << stats.Indices << "\n"
             << "}\n";
        file.flush();
    }
    if (!file)
    {
        SALD_CORE_ERROR("Could not write render stats to {}", path);
        return false;
    }

    SALD_CORE_LOG("Render stats written to {} ({} draw calls)", path, stats.DrawCalls);
    return true;
}
