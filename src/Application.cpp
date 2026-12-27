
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
        int oldSpace=0, oldLeft=0, oldRight=0, oldReverse=0, oldWire=0;
        int oldViews[6]{};
        int oldMouseLeft=0, oldEscape=0;
        double oldX=0.0, oldY=0.0;
        double mouseStartX=0.0, mouseStartY=0.0;
        glfwGetCursorPos(handle, &oldX, &oldY);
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
            int menuAction=m_window.ConsumeMenuAction();
            int wire=pressed(GLFW_KEY_W);
            if (wire && !oldWire) m_wireframe = !m_wireframe;
            oldWire=wire;
            const float pi = 3.14159265f;
            const float viewYaw[6] = { .785f, 0.0f, 0.0f, pi*.5f, 0.0f, -pi*.5f };
            const float viewPitch[6] = { .615f, 0.0f, pi*.5f-.015f, 0.0f, -pi*.5f+.015f, 0.0f };
            for (int i=0; i<6; ++i) {
                int key = GLFW_KEY_1 + i, down=pressed(key);
                if (down && !oldViews[i]) { m_yaw=viewYaw[i]; m_pitch=viewPitch[i]; m_target={0.0f,0.0f,0.0f}; m_distance=13.0f; }
                oldViews[i]=down;
            }
            if (menuAction>=Window::Iso && menuAction<=Window::Left) {
                int i=menuAction-Window::Iso;
                m_yaw=viewYaw[i]; m_pitch=viewPitch[i]; m_target={0.0f,0.0f,0.0f}; m_distance=13.0f;
            } else if (menuAction==Window::Wireframe) m_wireframe=true;
            else if (menuAction==Window::Shaded) m_wireframe=false;
            else if (menuAction==Window::ResetView) { m_yaw=.78f; m_pitch=.52f; m_distance=13.0f; m_target={0.0f,0.0f,0.0f}; m_wireframe=false; m_selection=0; m_renderer.SetSelection(0); }
            else if (menuAction==Window::ClearSelection) { m_selection=0; m_renderer.SetSelection(0); }
            int escape=pressed(GLFW_KEY_ESCAPE);
            if (escape && !oldEscape) { m_selection=0; m_renderer.SetSelection(0); }
            oldEscape=escape;
            double cursorX=0.0, cursorY=0.0; glfwGetCursorPos(handle, &cursorX, &cursorY);
            double dx=cursorX-oldX, dy=cursorY-oldY; oldX=cursorX; oldY=cursorY;
            int mouseLeft=glfwGetMouseButton(handle, GLFW_MOUSE_BUTTON_LEFT)==GLFW_PRESS;
            if (mouseLeft && !oldMouseLeft) { mouseStartX=cursorX; mouseStartY=cursorY; }
            if (!mouseLeft && oldMouseLeft && std::hypot(cursorX-mouseStartX,cursorY-mouseStartY)<5.0) {
                int windowW=0,windowH=0,frameW=0,frameH=0;
                glfwGetWindowSize(handle,&windowW,&windowH); glfwGetFramebufferSize(handle,&frameW,&frameH);
                double px=windowW>0?cursorX*frameW/windowW:cursorX;
                double py=windowH>0?cursorY*frameH/windowH:cursorY;
                int picked=m_renderer.PickFace(px,py,frameW,frameH,m_time,m_yaw,m_pitch,m_distance,m_target);
                bool toggle=pressed(GLFW_KEY_LEFT_CONTROL)||pressed(GLFW_KEY_RIGHT_CONTROL);
                if (picked==0) { if(toggle) m_selection=0; }
                else if (toggle && picked==m_selection) m_selection=0;
                else m_selection=picked;
                m_renderer.SetSelection(m_selection);
            }
            oldMouseLeft=mouseLeft;
            if (mouseLeft && std::hypot(cursorX-mouseStartX,cursorY-mouseStartY)>=5.0) {
                m_yaw -= static_cast<float>(dx)*.008f;
                m_pitch = std::clamp(m_pitch + static_cast<float>(dy)*.008f, -1.52f, 1.52f);
            }
            if (glfwGetMouseButton(handle, GLFW_MOUSE_BUTTON_MIDDLE)==GLFW_PRESS) {
                float panScale=m_distance*.0018f;
                m_target += glm::vec3(-std::cos(m_yaw)*static_cast<float>(dx)+std::sin(m_yaw)*static_cast<float>(dy), -static_cast<float>(dy), std::sin(m_yaw)*static_cast<float>(dx)+std::cos(m_yaw)*static_cast<float>(dy))*panScale;
            }
            m_distance = std::clamp(m_distance * std::exp(-m_window.ConsumeScroll()*.12f), 2.5f, 50.0f);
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
                "  Part " + std::to_string(partX).substr(0,5) + " | " + std::to_string(int(m_time*5)) + "%" +
                " | Click face select, Ctrl+click toggle, Esc clear | L-drag orbit M-drag pan wheel zoom";
            glfwSetWindowTitle(handle, title.c_str());
            m_renderer.Render(m_time, m_playing, m_reverse, m_speed, m_yaw, m_pitch, m_distance, m_target, m_wireframe);

            m_window.SwapBuffers();

            m_window.PollEvents();
        }
    }
}
