
#include "CadViewer/Window.h"

#include <stdexcept>

namespace CadViewer
{
    Window::Window(int width, int height, const char* title)
    {
        // Initialize GLFW library
        if (!glfwInit())
        {
            throw std::runtime_error("Failed to initialize GLFW");
        }

        // Request OpenGL 3.3 Core Profile
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        // Create the native window
        m_handle = glfwCreateWindow(
            width,
            height,
            title,
            nullptr,
            nullptr
        );

        if (!m_handle)
        {
            glfwTerminate();
            throw std::runtime_error("Failed to create GLFW window");
        }

        // Make OpenGL context current on this thread
        glfwMakeContextCurrent(m_handle);

        // Enable vertical synchronization
        glfwSwapInterval(1);
    }

    Window::~Window()
    {
        if (m_handle)
        {
            glfwDestroyWindow(m_handle);
        }

        glfwTerminate();
    }

    bool Window::ShouldClose() const
    {
        return glfwWindowShouldClose(m_handle);
    }

    void Window::PollEvents()
    {
        glfwPollEvents();
    }

    void Window::SwapBuffers()
    {
        glfwSwapBuffers(m_handle);
    }

    GLFWwindow* Window::GetHandle() const
    {
        return m_handle;
    }
}
