
#include "CadViewer/Application.h"

namespace CadViewer
{
    Application::Application()
        : m_window(1280, 800, "CadViewer")
    {
        // Window creates and activates the OpenGL context first.
        m_renderer.Initialize();
    }

    Application::~Application() = default;

    void Application::Run()
    {
        while (!m_window.ShouldClose())
        {
            m_renderer.Render();

            m_window.SwapBuffers();

            m_window.PollEvents();
        }
    }
}
