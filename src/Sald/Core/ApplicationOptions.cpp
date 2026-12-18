#include "saldpch.h"
#include "Sald/Core/ApplicationOptions.h"

#include <algorithm>
#include <charconv>
#include <iterator>
#include <optional>
#include <string_view>

namespace {
using Sald::ApplicationOptions;

// The whole text as a number above 0
std::optional<uint32_t> ParsePositive(std::string_view text) {
  const char *last = text.data() + text.size();
  uint32_t value = 0;
  auto [end, error] = std::from_chars(text.data(), last, value);
  if (error != std::errc() || end != last || value == 0)
    return std::nullopt;
  return value;
}

bool SetScreenshot(ApplicationOptions &options, std::string_view value) {
  options.ScreenshotPath = value;
  return true;
}

bool SetAssets(ApplicationOptions &options, std::string_view value) {
  options.AssetRoot = value;
  return true;
}

bool SetFrames(ApplicationOptions &options, std::string_view value) {
  const std::optional<uint32_t> frames = ParsePositive(value);
  if (frames)
    options.Frames = *frames;
  return frames.has_value();
}

bool SetSize(ApplicationOptions &options, std::string_view value) {
  const size_t separator = value.find('x');
  if (separator == std::string_view::npos)
    return false;
  const std::optional<uint32_t> width = ParsePositive(value.substr(0, separator));
  const std::optional<uint32_t> height = ParsePositive(value.substr(separator + 1));
  if (!width || !height)
    return false;
  options.WindowWidth = *width;
  options.WindowHeight = *height;
  return true;
}

// An option followed by a value
struct ValueOption {
  std::string_view Name;
  // For the error messages: "<Name> needs <Value>" when there is no value,
  // "<Name> needs <Format>, got '...'" when Set rejects it
  const char *Value;
  const char *Format;
  bool (*Set)(ApplicationOptions &options, std::string_view value);
};

constexpr ValueOption kValueOptions[] = {
    {"--screenshot", "a file path", "a file path", SetScreenshot},
    {"--assets", "a folder", "a folder", SetAssets},
    {"--frames", "a frame count", "a positive whole number", SetFrames},
    {"--size", "a window size, e.g. 1600x900", "WIDTHxHEIGHT in pixels", SetSize},
};

// value: nullptr if the command line ended. Returns the error, or nothing.
std::string Apply(const ValueOption &option, const char *value, ApplicationOptions &options) {
  const std::string needs = std::string(option.Name) + " needs ";
  if (!value)
    return needs + option.Value;
  if (!option.Set(options, value))
    return needs + option.Format + ", got '" + value + "'";
  return {};
}
} // namespace

Sald::ApplicationOptions
Sald::ApplicationOptions::FromCommandLine(int argc, char **argv) {
  ApplicationOptions options;

  for (int i = 1; i < argc && options.Error.empty(); ++i) {
    const std::string_view arg = argv[i];
    const auto option = std::find_if(std::begin(kValueOptions), std::end(kValueOptions),
                                     [arg](const ValueOption &candidate) { return candidate.Name == arg; });

    if (option != std::end(kValueOptions))
      options.Error = Apply(*option, ++i < argc ? argv[i] : nullptr, options);
    else if (arg == "--fixed-dt")
      options.FixedTimestep = true;
    else
      options.Positional.emplace_back(arg);
  }

  return options;
}
