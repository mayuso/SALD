#pragma once
#include "Sald/Core/Core.h"

#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

namespace Sald {

// Engine command-line options, shared by every app:
//   --screenshot <path>  capture mode: render --frames frames, write the last
//                        one to <path> as a PNG and exit. Input is ignored, so
//                        two runs produce the same image. The frame's render
//                        stats go to <path>.json.
//   --frames N           frames to render before the capture (default 120)
//   --fixed-dt           step every frame by exactly 1/60 s
//   --size WxH           after the first rendered frame, resize the window to
//                        W x H, so a capture goes through the resize path
//   --assets <dir>       asset root (AssetManager); default: the executable's
//                        folder
// Arguments that are not engine options are kept in Positional, in order, for
// the app to interpret.
struct ApplicationOptions {
  std::string ScreenshotPath;
  uint32_t Frames = 120;
  bool FixedTimestep = false;
  // 0 x 0: keep the size the app asked for
  uint32_t WindowWidth = 0, WindowHeight = 0;
  // Empty: the executable's folder
  std::string AssetRoot;

  std::vector<std::string> Positional;

  // Set when the command line could not be parsed; the app should print it
  // and exit (parsing runs before the logger exists, so it cannot log)
  std::string Error;

  bool IsCaptureMode() const { return !ScreenshotPath.empty(); }
  bool HasPositional(const std::string &arg) const {
    return std::find(Positional.begin(), Positional.end(), arg) !=
           Positional.end();
  }

  SALD_API static ApplicationOptions FromCommandLine(int argc, char **argv);
};

} // namespace Sald
