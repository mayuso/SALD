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
    : Application(WindowConfig{.Width = windowWidth, .Height = windowHeight},
                  options) {}

Sald::Application::Application(const WindowConfig &window,
                               const ApplicationOptions &options)
    : m_Options(options) {
  Log::Init();

  if (s_Instance)
    SALD_CORE_ERROR("Application already exists");
  s_Instance = this;

  if (!m_Options.AssetRoot.empty())
    m_Assets.SetRoot(m_Options.AssetRoot);
  SALD_CORE_LOG("Asset root: {0}", m_Assets.GetRoot().string());

  m_MainWindow = std::make_shared<Window>(window);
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
  while (m_Running) {
    const Timestep timestep = NextTimestep();
    Input::BeginFrame(timestep);

    if (!m_Minimized) {
      for (Layer *layer : m_LayerStack)
        layer->OnUpdate(timestep);
      RenderFrame();
    }
    m_MainWindow->OnUpdate();
    ApplySizeOption();
  }

  return m_Options.IsCaptureMode() && !m_CaptureWritten ? 1 : 0;
}

Sald::Timestep Sald::Application::NextTimestep() {
  // Keep the absolute time as a double: a float loses sub-millisecond
  // precision after a few hours of uptime, only the delta fits in one
  const double time = glfwGetTime();
  const double elapsed = time - m_LastFrameTime;
  m_LastFrameTime = time;

  // --fixed-dt: the same steps every run, whatever the frame rate
  if (m_Options.FixedTimestep)
    return 1.0f / 60.0f;

  // Cap the step so a stall (window drag, breakpoint, first frame) does not
  // produce a huge delta that makes fast objects tunnel through others
  constexpr double maxTimestep = 1.0 / 30.0;
  return static_cast<float>(std::min(elapsed, maxTimestep));
}

void Sald::Application::RenderFrame() {
  // Framebuffer size in pixels: differs from the window size on HiDPI
  // displays, and is 0 x 0 while minimized
  const uint32_t width = static_cast<uint32_t>(m_MainWindow->GetBufferWidth());
  const uint32_t height =
      static_cast<uint32_t>(m_MainWindow->GetBufferHeight());
  if (width == 0 || height == 0)
    return;

  Renderer::BeginFrame(width, height, m_ClearColor);
  for (Layer *layer : m_LayerStack)
    layer->OnRender();
  ++m_FrameCount;

  if (m_Options.IsCaptureMode() && m_FrameCount >= m_Options.Frames)
    CaptureFrame(width, height);
}

void Sald::Application::CaptureFrame(uint32_t width, uint32_t height) {
  const std::string &path = m_Options.ScreenshotPath;
  const bool imageWritten = SaveScreenshot(path, width, height);
  // The stats of the captured frame, next to the PNG
  const bool statsWritten =
      SaveRendererStats(path + ".json", m_FrameCount, Renderer::GetStats());
  m_CaptureWritten = imageWritten && statsWritten;
  Close();
}

void Sald::Application::ApplySizeOption() {
  if (m_Resized || m_FrameCount != 1 || m_Options.WindowWidth == 0)
    return;
  m_MainWindow->SetSize(static_cast<int>(m_Options.WindowWidth),
                        static_cast<int>(m_Options.WindowHeight));
  m_Resized = true;
}

void Sald::Application::OnEvent(Event &e) {
  EventDispatcher dispatcher(e);
  dispatcher.Dispatch<Sald::WindowCloseEvent>(BIND_EVENT_FN(OnWindowClose));
  dispatcher.Dispatch<Sald::WindowResizeEvent>(BIND_EVENT_FN(OnWindowResize));

  // Capture mode ignores the keyboard and mouse, so runs repeat exactly
  if (m_Options.IsCaptureMode() && e.IsInCategory(EventCategoryInput))
    return;

  // Input sees every key, whether or not a layer handles the event
  dispatcher.Dispatch<Sald::KeyPressedEvent>([](KeyPressedEvent &key) {
    if (!key.IsRepeat())
      Input::OnKeyPressed(key.GetKeyCode());
    return false;
  });
  dispatcher.Dispatch<Sald::KeyReleasedEvent>([](KeyReleasedEvent &key) {
    Input::OnKeyReleased(key.GetKeyCode());
    return false;
  });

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

void Sald::Application::Close() { m_Running = false; }

bool Sald::Application::OnWindowClose(Sald::WindowCloseEvent &e) {
  Close();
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