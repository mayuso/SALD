#include "Sald/Core/Application.h"
#include "Sald/Core/Input.h"
#include "Sald/Core/KeyCodes.h"
#include "Sald/Core/Log.h"
#include "Sald/Events/KeyEvent.h"
#include "saldpch.h"

#include <algorithm>

#include "Sald/Renderer/Renderer.h"
#include "Sald/Utils/Screenshot.h"

Sald::Application *Sald::Application::s_Instance = nullptr;

Sald::Application::Application(GLint windowWidth, GLint windowHeight,
                               const ApplicationOptions &options)
    : m_Options(options) {
  Log::Init();

  if (s_Instance)
    SALD_CORE_ERROR("Application already exists");
  s_Instance = this;

  if (!m_Options.AssetRoot.empty())
    m_Assets.SetRoot(m_Options.AssetRoot);
  SALD_CORE_LOG("Asset root: {0}", m_Assets.GetRoot().string());

  m_MainWindow = std::make_shared<Window>(windowWidth, windowHeight);
  m_MainWindow->Init();
  m_MainWindow->SetEventCallback(BIND_EVENT_FN(Application::OnEvent));
  m_MainWindow->SetCursorEnabled(true);
  m_MainWindow->SetVSync(true);

  Renderer::Init();
}

Sald::Application::~Application() {
  // Before the window (and its GL context) is destroyed
  Renderer::Shutdown();
  if (s_Instance == this)
    s_Instance = nullptr;
}

int Sald::Application::Run() {
  bool screenshotWritten = false;

  while (m_Running) {
    // Keep the absolute time as a double: a float loses sub-millisecond
    // precision after a few hours of uptime, only the delta fits in one
    double time = glfwGetTime();
    // Cap the step so a stall (window drag, breakpoint, first frame) does not
    // produce a huge delta that makes fast objects tunnel through others
    constexpr double maxTimestep = 1.0 / 30.0;
    Timestep timestep =
        static_cast<float>(std::min(time - m_LastFrameTime, maxTimestep));
    m_LastFrameTime = time;
    // --fixed-dt: the same steps every run, whatever the frame rate
    if (m_Options.FixedTimestep)
      timestep = 1.0f / 60.0f;

    if (!m_Minimized) {
      for (Layer *layer : m_LayerStack)
        layer->OnUpdate(timestep);

      // Framebuffer size in pixels: differs from the window size on HiDPI
      // displays, and is 0 x 0 while minimized
      const uint32_t bufferWidth =
          static_cast<uint32_t>(m_MainWindow->GetBufferWidth());
      const uint32_t bufferHeight =
          static_cast<uint32_t>(m_MainWindow->GetBufferHeight());
      if (bufferWidth > 0 && bufferHeight > 0) {
        Renderer::BeginFrame(bufferWidth, bufferHeight, m_ClearColor);
        for (Layer *layer : m_LayerStack)
          layer->OnRender();
        ++m_FrameCount;

        // Read the frame before the window swaps it away: the back buffer is
        // undefined after a swap
        if (m_Options.IsCaptureMode() && m_FrameCount >= m_Options.Frames) {
          screenshotWritten = SaveScreenshot(m_Options.ScreenshotPath,
                                             bufferWidth, bufferHeight);
          // The stats of the captured frame, next to the PNG
          if (!SaveRendererStats(m_Options.ScreenshotPath + ".json",
                                 m_FrameCount, Renderer::GetStats()))
            screenshotWritten = false;
          m_Running = false;
        }
      }
    }
    m_MainWindow->OnUpdate();

    // --size: resize after the first frame, so the renderers have already
    // drawn (and sized their state for) the original size
    if (m_FrameCount == 1 && m_Options.WindowWidth > 0 && !m_Resized) {
      m_MainWindow->SetSize(static_cast<int>(m_Options.WindowWidth),
                            static_cast<int>(m_Options.WindowHeight));
      m_Resized = true;
    }
  }

  if (m_Options.IsCaptureMode() && !screenshotWritten)
    return 1;
  return 0;
}

void Sald::Application::OnEvent(Event &e) {
  EventDispatcher dispatcher(e);
  dispatcher.Dispatch<Sald::WindowCloseEvent>(BIND_EVENT_FN(OnWindowClose));
  dispatcher.Dispatch<Sald::WindowResizeEvent>(BIND_EVENT_FN(OnWindowResize));

  // Capture mode ignores the keyboard and mouse, so runs repeat exactly
  if (m_Options.IsCaptureMode() && e.IsInCategory(EventCategoryInput))
    return;

#ifdef SALD_DEBUG
  // F5 reloads the textures and models whose files changed (debug builds)
  dispatcher.Dispatch<Sald::KeyPressedEvent>([this](KeyPressedEvent &key) {
    if (key.GetKeyCode() == Key::F5 && !key.IsRepeat())
      SALD_CORE_LOG("F5: {0} assets reloaded", m_Assets.ReloadChanged());
    return false;
  });
#endif

  for (auto it = m_LayerStack.end(); it != m_LayerStack.begin();) {
    (*--it)->OnEvent(e);
    if (e.Handled)
      break;
  }
}

bool Sald::Application::OnWindowClose(Sald::WindowCloseEvent &e) {
  m_Running = false;
  return true;
}

bool Sald::Application::OnWindowResize(Sald::WindowResizeEvent &e) {

  if (e.GetWidth() == 0 || e.GetHeight() == 0) {
    m_Minimized = true;
    return false;
  }
  // The viewport follows the framebuffer size, read every frame (Run)
  m_Minimized = false;
  return false;
}

std::shared_ptr<Sald::Window> Sald::Application::GetWindow() {
  return m_MainWindow;
}

void Sald::Application::SetClearColor(const glm::vec4 &color) {
  m_ClearColor = color;
}

void Sald::Application::PushLayer(Layer *layer) {
  m_LayerStack.PushLayer(layer);
}
void Sald::Application::PushOverlay(Layer *layer) {
  m_LayerStack.PushOverlay(layer);
}