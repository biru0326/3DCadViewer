
#pragma once

#include <GLFW/glfw3.h>

namespace CadViewer
{
    class Window
    {
    public:
        Window(int width, int height, const char* title);
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        bool ShouldClose() const;
        void PollEvents();
        void SwapBuffers();

        GLFWwindow* GetHandle() const;

    private:
        GLFWwindow* m_handle = nullptr;
    };
}
