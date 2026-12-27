
#pragma once

#include "CadViewer/Window.h"
#include "CadViewer/Renderer.h"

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
    };
}
