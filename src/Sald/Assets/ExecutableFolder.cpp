// Kept apart from the rest of the engine: <windows.h> and glad.h both define
// APIENTRY
#include "saldpch.h"
#include "Sald/Assets/ExecutableFolder.h"

#include "Sald/Core/Log.h"

#include <system_error>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
#endif

namespace Sald
{
    std::filesystem::path ExecutableFolder()
    {
        std::filesystem::path executable;
#if defined(_WIN32)
        std::wstring buffer(MAX_PATH, L'\0');
        for (;;)
        {
            DWORD length = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
            if (length == 0)
                break;
            if (length < buffer.size())
            {
                buffer.resize(length);
                executable = buffer;
                break;
            }
            buffer.resize(buffer.size() * 2); // truncated
        }
#elif defined(__APPLE__)
        uint32_t size = 0;
        _NSGetExecutablePath(nullptr, &size);
        std::string buffer(size, '\0');
        if (_NSGetExecutablePath(buffer.data(), &size) == 0)
            executable = std::filesystem::path(buffer.c_str());
#elif defined(__linux__)
        std::error_code linkError;
        executable = std::filesystem::read_symlink("/proc/self/exe", linkError);
#endif
        if (executable.empty())
        {
            SALD_CORE_WARN("Executable path unknown; assets are relative to the working directory");
            return std::filesystem::current_path();
        }
        std::error_code error;
        std::filesystem::path canonical = std::filesystem::weakly_canonical(executable, error);
        return (error ? executable : canonical).parent_path();
    }
}
