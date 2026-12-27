
#include "CadViewer/Renderer.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <stdexcept>

namespace CadViewer
{
    void Renderer::Initialize()
    {
        // Load OpenGL function pointers
        if (!gladLoadGLLoader(
            reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
        {
            throw std::runtime_error("Failed to initialize GLAD");
        }
    }

    void Renderer::Render()
    {
        GLFWwindow* window = glfwGetCurrentContext();

        int width = 0;
        int height = 0;

        glfwGetFramebufferSize(window, &width, &height);

        glViewport(0, 0, width, height);

        glClearColor(0.12f, 0.14f, 0.18f, 1.0f);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }
}
