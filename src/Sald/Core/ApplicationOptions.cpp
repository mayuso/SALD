#include "saldpch.h"
#include "Sald/Core/ApplicationOptions.h"

#include <charconv>
#include <string_view>

Sald::ApplicationOptions
Sald::ApplicationOptions::FromCommandLine(int argc, char **argv) {
  ApplicationOptions options;

  for (int i = 1; i < argc; ++i) {
    std::string_view arg = argv[i];

    if (arg == "--screenshot") {
      if (i + 1 >= argc) {
        options.Error = "--screenshot needs a file path";
        break;
      }
      options.ScreenshotPath = argv[++i];
    } else if (arg == "--frames") {
      if (i + 1 >= argc) {
        options.Error = "--frames needs a frame count";
        break;
      }
      std::string_view value = argv[++i];
      uint32_t frames = 0;
      auto [end, ec] =
          std::from_chars(value.data(), value.data() + value.size(), frames);
      if (ec != std::errc() || end != value.data() + value.size() ||
          frames == 0) {
        options.Error = "--frames needs a positive whole number, got '" +
                        std::string(value) + "'";
        break;
      }
      options.Frames = frames;
    } else if (arg == "--assets") {
      if (i + 1 >= argc) {
        options.Error = "--assets needs a folder";
        break;
      }
      options.AssetRoot = argv[++i];
    } else if (arg == "--fixed-dt") {
      options.FixedTimestep = true;
    } else if (arg == "--size") {
      if (i + 1 >= argc) {
        options.Error = "--size needs a window size, e.g. 1600x900";
        break;
      }
      std::string_view value = argv[++i];
      const size_t separator = value.find('x');
      uint32_t width = 0, height = 0;
      bool valid = separator != std::string_view::npos;
      if (valid) {
        const char *first = value.data();
        const char *middle = first + separator;
        const char *last = first + value.size();
        auto [widthEnd, widthError] = std::from_chars(first, middle, width);
        auto [heightEnd, heightError] =
            std::from_chars(middle + 1, last, height);
        valid = widthError == std::errc() && widthEnd == middle &&
                heightError == std::errc() && heightEnd == last &&
                width > 0 && height > 0;
      }
      if (!valid) {
        options.Error = "--size needs WIDTHxHEIGHT in pixels, got '" +
                        std::string(value) + "'";
        break;
      }
      options.WindowWidth = width;
      options.WindowHeight = height;
    } else {
      options.Positional.emplace_back(arg);
    }
  }

  return options;
}
