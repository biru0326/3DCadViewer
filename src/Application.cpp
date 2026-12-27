
#include "CadViewer/Application.h"
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cmath>
#include <string>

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
        double previous = glfwGetTime();
        GLFWwindow* handle = m_window.GetHandle();
        int oldSpace=0, oldLeft=0, oldRight=0, oldReverse=0;
        while (!m_window.ShouldClose())
        {
            double now = glfwGetTime();
            float dt = static_cast<float>(std::min(now - previous, 0.05));
            previous = now;
            auto pressed = [handle](int key) { return glfwGetKey(handle, key) == GLFW_PRESS; };
            int space=pressed(GLFW_KEY_SPACE), left=pressed(GLFW_KEY_LEFT), right=pressed(GLFW_KEY_RIGHT), rev=pressed(GLFW_KEY_R);
            if (space && !oldSpace) m_playing = !m_playing;
            if (left && !oldLeft) m_time = std::max(0.0f, m_time - 1.0f);
            if (right && !oldRight) m_time = std::min(20.0f, m_time + 1.0f);
            if (rev && !oldReverse) m_reverse = !m_reverse;
            oldSpace=space; oldLeft=left; oldRight=right; oldReverse=rev;
            if (pressed(GLFW_KEY_UP)) m_speed = std::min(2.0f, m_speed + dt);
            if (pressed(GLFW_KEY_DOWN)) m_speed = std::max(0.1f, m_speed - dt);
            if (m_playing) {
                m_time += (m_reverse ? -1.0f : 1.0f) * dt * m_speed;
                if (m_time >= 20.0f) { m_time = 20.0f; m_playing = false; }
                if (m_time <= 0.0f) { m_time = 0.0f; m_playing = false; }
            }
            float toolX = 2.45f * std::sin(m_time * 1.35f);
            float partX = 1.35f * std::sin(m_time * 1.35f * .62f - .7f);
            bool collision = std::abs(toolX - partX) < 0.62f && m_time > 2.0f;
            std::string title = "CadViewer | " + std::string(m_playing ? (m_reverse ? "Reverse" : "Playing") : "Paused") +
                " | " + (collision ? "COLLISION" : "Clear") + " | T " + std::to_string(toolX).substr(0,5) +
                "  Part " + std::to_string(partX).substr(0,5) + " | " + std::to_string(int(m_time*5)) + "%";
            glfwSetWindowTitle(handle, title.c_str());
            m_renderer.Render(m_time, m_playing, m_reverse, m_speed);

            m_window.SwapBuffers();

            m_window.PollEvents();
        }
    }
}
