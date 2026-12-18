#pragma once
#include "Sald/Assets/AssetManager.h"
#include "Sald/Core/ApplicationOptions.h"
#include "Sald/Core/Core.h"
#include "Sald/Core/Timestep.h"

#include "Sald/Core/Layer.h"
#include "Sald/Core/LayerStack.h"
#include "Sald/Core/Window.h"
#include "Sald/Events/ApplicationEvent.h"
#include "Sald/Events/Event.h"

#include <glm/glm.hpp>

namespace Sald {

class Application {
public:
  // Opens the window and sets up the renderer. To start an app with a
  // single layer, see Sald::Run (Core/Run.h).
  SALD_API explicit Application(const WindowConfig &window,
                                const ApplicationOptions &options = {});
  SALD_API Application(GLint windowWidth, GLint windowHeight,
                       const ApplicationOptions &options = {});
  SALD_API virtual ~Application();

  static Application &GetInstance() { return *s_Instance; }

  // Returns the process exit code: 0, or 1 when a requested screenshot was
  // not written
  SALD_API int Run();
  // Quits: Run returns after the current frame
  SALD_API void Close();

  void OnEvent(Event &e);

  SALD_API void PushLayer(Layer *layer);
  SALD_API void PushOverlay(Layer *layer);

  SALD_API bool OnWindowClose(WindowCloseEvent &e);
  SALD_API bool OnWindowResize(WindowResizeEvent &e);

  SALD_API std::shared_ptr<Window> GetWindow();

  const ApplicationOptions &GetOptions() const { return m_Options; }

  // Textures and models, and the asset root (--assets <dir>)
  AssetManager &GetAssets() { return m_Assets; }

  // The colour the default framebuffer is cleared to at the start of each frame
  SALD_API void SetClearColor(const glm::vec4 &color);

private:
  // The steps of Run
  Timestep NextTimestep();
  void RenderFrame();
  // --screenshot: writes the frame just drawn and quits. Call it before the
  // window swaps the frame away: the back buffer is undefined after a swap.
  void CaptureFrame(uint32_t width, uint32_t height);
  // --size: resizes once, after the first frame, so the renderers have already
  // drawn (and sized their state for) the original size
  void ApplySizeOption();

  static Application *s_Instance;
  ApplicationOptions m_Options;
  glm::vec4 m_ClearColor = {0.1f, 0.1f, 0.1f, 1.0f};
  std::shared_ptr<Window> m_MainWindow;
  // After the window and before the layers: the layers release their asset
  // handles first, and every asset is freed while the GL context exists
  AssetManager m_Assets;
  LayerStack m_LayerStack;

  bool m_Running = true;
  bool m_Minimized = false;
  bool m_Resized = false; // --size applied
  bool m_CaptureWritten = false;
  double m_LastFrameTime = 0.0;
  uint32_t m_FrameCount = 0;
};

}