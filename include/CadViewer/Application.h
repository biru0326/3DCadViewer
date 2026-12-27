
#pragma once

#include "CadViewer/Window.h"
#include "CadViewer/Renderer.h"
#include <chrono>

namespace CadViewer
{
    class Application
    {
    public:
        Application();
        ~Application();

        void Run();

    private:
        Window m_window;
        Renderer m_renderer;
        float m_time = 0.0f;
        float m_speed = 0.25f;
        bool m_playing = true;
        bool m_reverse = false;
    };
}
