#include "saldpch.h"
#include "Sald/Core/Window.h"
#include "Sald/Utils/Utils.h"
#include "Sald/Utils/TimeManager.h"

#include "Sald/Core/Log.h"

#include "Sald/Events/ApplicationEvent.h"
#include "Sald/Events/KeyEvent.h"
#include "Sald/Events/MouseEvent.h"

Sald::Window::Window(const WindowConfig &config)
    : m_ShowFPS(config.ShowFPS)
{
    m_Data.Title = config.Title;
    m_Data.Width = config.Width;
    m_Data.Height = config.Height;
}

Sald::Window::~Window()
{
    if (m_MainWindow)
        glfwDestroyWindow(m_MainWindow);
    glfwTerminate();
}

int Sald::Window::Init()
{
    // Initialize GLFW
    if (!glfwInit())
    {
        SALD_CORE_ERROR("GLFW Initialization failed!");
        glfwTerminate();
        return 1;
    }

    // Setup GLFW window properties
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    // Core profile = No backwards compatibility
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    // Allow forward compatibility
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    m_MainWindow = glfwCreateWindow((int)m_Data.Width, (int)m_Data.Height, m_Data.Title.c_str(), NULL, NULL);
    if (!m_MainWindow)
    {
        SALD_CORE_ERROR("GLFW Window creation failed!");
        glfwTerminate();
        return 1;
    }

    m_Context = GraphicsContext::Create(m_MainWindow);
    m_Context->Init();

    // Get Buffer size information
    glfwGetFramebufferSize(m_MainWindow, &m_Data.BufferWidth, &m_Data.BufferHeight);

    glfwSetWindowUserPointer(m_MainWindow, &m_Data);

    // Set GLFW callbacks
    glfwSetFramebufferSizeCallback(m_MainWindow, [](GLFWwindow *window, int width, int height)
                                   {
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

        data.BufferWidth = width;
        data.BufferHeight = height; });

    glfwSetWindowSizeCallback(m_MainWindow, [](GLFWwindow *window, int width, int height)
                              {
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

        data.Width = width;
        data.Height = height;

        WindowResizeEvent event(width, height);
        data.eventCallback(event); });

    glfwSetWindowCloseCallback(m_MainWindow, [](GLFWwindow *window)
                               {
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
        WindowCloseEvent event;
        data.eventCallback(event); });

    glfwSetKeyCallback(m_MainWindow, [](GLFWwindow *window, int key, int scancode, int action, int mods)
                       {
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

        switch (action)
        {
            case GLFW_PRESS:
            {
                KeyPressedEvent event(key, false);
                data.eventCallback(event);
                break;
            }
            case GLFW_RELEASE:
            {
                KeyReleasedEvent event(key);
                data.eventCallback(event);
                break;
            }
            case GLFW_REPEAT:
            {
                KeyPressedEvent event(key, true);
                data.eventCallback(event);
                break;
            }
        } });

    glfwSetCharCallback(m_MainWindow, [](GLFWwindow *window, unsigned int keycode)
                        {
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

        KeyTypedEvent event(keycode);
        data.eventCallback(event); });

    glfwSetMouseButtonCallback(m_MainWindow, [](GLFWwindow *window, int button, int action, int mods)
                               {
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

        switch (action)
        {
            case GLFW_PRESS:
            {
                MouseButtonPressedEvent event(button);
                data.eventCallback(event);
                break;
            }
            case GLFW_RELEASE:
            {
                MouseButtonReleasedEvent event(button);
                data.eventCallback(event);
                break;
            }
        } });

    glfwSetScrollCallback(m_MainWindow, [](GLFWwindow *window, double xOffset, double yOffset)
                          {
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

        MouseScrolledEvent event((float)xOffset, (float)yOffset);
        data.eventCallback(event); });

    glfwSetCursorPosCallback(m_MainWindow, [](GLFWwindow *window, double xPos, double yPos)
                             {
        WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

        MouseMovedEvent event((float)xPos, (float)yPos);
        data.eventCallback(event); });

    return 0;
}

GLFWwindow *Sald::Window::GetWindow()
{
    return m_MainWindow;
}
int Sald::Window::GetWidth() const { return static_cast<int>(m_Data.Width); }
int Sald::Window::GetHeight() const { return static_cast<int>(m_Data.Height); }
GLfloat Sald::Window::GetBufferWidth() { return (GLfloat)m_Data.BufferWidth; }
GLfloat Sald::Window::GetBufferHeight() { return (GLfloat)m_Data.BufferHeight; }
bool Sald::Window::GetShouldClose() { return glfwWindowShouldClose(m_MainWindow); }

void Sald::Window::SetTitle(const std::string &title)
{
    m_Data.Title = title;
    UpdateTitle();
}

void Sald::Window::SetShowFPS(bool show)
{
    m_ShowFPS = show;
    UpdateTitle();
}

void Sald::Window::UpdateFPS()
{
    // Counted even while hidden, so the value is right as soon as it is shown
    double fps = TimeManager::Instance().CalculateFrameRate(false);
    // The value only changes about once per second; retitling the window is a
    // comparatively expensive OS call, so skip it on the frames in between
    if (fps == m_FPS)
        return;
    m_FPS = fps;
    if (m_ShowFPS)
        UpdateTitle();
}

void Sald::Window::UpdateTitle()
{
    std::string title = m_Data.Title;
    if (m_ShowFPS)
        title += " - " + std::to_string(m_FPS) + " FPS";
    glfwSetWindowTitle(m_MainWindow, title.c_str());
}
void Sald::Window::SetVSync(bool vSync)
{
    if (vSync)
        glfwSwapInterval(1);
    else
        glfwSwapInterval(0);

    m_Data.VSync = vSync;
}

bool Sald::Window::GetVSync()
{
    return m_Data.VSync;
}

void Sald::Window::SetCursorEnabled(bool enabled)
{
    if (enabled)
    {
        glfwSetInputMode(m_MainWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
    else
    {
        glfwSetInputMode(m_MainWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }
}

void Sald::Window::SetSize(int width, int height)
{
    glfwSetWindowSize(m_MainWindow, width, height);
    // The callbacks may only run at the next poll; the frame drawn before then
    // must already use the new framebuffer size
    glfwGetFramebufferSize(m_MainWindow, &m_Data.BufferWidth, &m_Data.BufferHeight);
}

void Sald::Window::SetEventCallback(const EventCallbackFn &callback)
{
    m_Data.eventCallback = callback;
}

void Sald::Window::OnUpdate()
{
    glfwPollEvents();
    m_Context->SwapBuffers();
    UpdateFPS();
}
