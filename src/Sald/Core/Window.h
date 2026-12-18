#pragma once
#include "Sald/Core/Core.h"

#include "Sald/Renderer/Renderer.h"
#include "Sald/Events/Event.h"

#include "Sald/Renderer/GraphicsContext.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <string>

namespace Sald
{
    struct WindowConfig
    {
        std::string Title = "SALD - Main window";
        int Width = 1280, Height = 720;
        // Appends the frame rate to the title
        bool ShowFPS = false;
    };

    class Window
    {
    public:
        SALD_API explicit Window(const WindowConfig &config = {});
        SALD_API virtual ~Window();

        SALD_API int Init();
        SALD_API GLFWwindow *GetWindow();
        // Window size in screen coordinates; the framebuffer (in pixels) can be
        // larger on HiDPI displays
        SALD_API int GetWidth() const;
        SALD_API int GetHeight() const;
        SALD_API GLfloat GetBufferWidth();
        SALD_API GLfloat GetBufferHeight();
        SALD_API bool GetShouldClose();

        SALD_API void SetTitle(const std::string &title);
        // Appends the frame rate to the title, updated once per second
        SALD_API void SetShowFPS(bool show);
        SALD_API void SetVSync(bool vSync);
        SALD_API bool GetVSync();
        SALD_API void SetCursorEnabled(bool enabled);
        // Resizes the window (screen coordinates); the size callbacks run as
        // for a user resize, and the framebuffer size is read back at once
        SALD_API void SetSize(int width, int height);

        using EventCallbackFn = std::function<void(Event &)>;
        SALD_API void SetEventCallback(const EventCallbackFn &callback);
        SALD_API virtual void OnUpdate();

    private:
        GLFWwindow *m_MainWindow = nullptr;
        std::unique_ptr<GraphicsContext> m_Context;

        bool m_ShowFPS = false;
        double m_FPS = 0.0;

        void UpdateFPS();
        void UpdateTitle();

        struct WindowData
        {
            std::string Title;
            unsigned int Width = 0, Height = 0;
            // Framebuffer size in pixels; differs from Width/Height on HiDPI displays
            int BufferWidth = 0, BufferHeight = 0;
            bool VSync = false;

            EventCallbackFn eventCallback;
        };

        WindowData m_Data;
    };
}
