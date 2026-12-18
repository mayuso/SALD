#pragma once
#include "Sald/Core/Application.h"

#include <cstdio>
#include <utility>

namespace Sald
{
    // Runs an app made of one layer, and returns the process exit code. The
    // layer is constructed from layerArgs once the window exists. The engine's
    // command-line options (ApplicationOptions) work in every app started this way.
    //
    //   int main(int argc, char **argv)
    //   {
    //       return Sald::Run<GameLayer>({.Title = "My game", .Width = 800, .Height = 600}, argc, argv);
    //   }
    template <typename LayerType, typename... LayerArgs>
    int Run(const WindowConfig &window, int argc, char **argv, LayerArgs &&...layerArgs)
    {
        const ApplicationOptions options = ApplicationOptions::FromCommandLine(argc, argv);
        if (!options.Error.empty())
        {
            std::fprintf(stderr, "%s: %s\n", window.Title.c_str(), options.Error.c_str());
            return 2;
        }

        Application app(window, options);
        app.PushLayer(new LayerType(std::forward<LayerArgs>(layerArgs)...));
        return app.Run();
    }
}
