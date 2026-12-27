
#pragma once

// GLAD owns OpenGL declarations; prevent GLFW from including legacy gl.h.
#ifndef GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_NONE
#endif
#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#include <windows.h>
#include <string>

namespace CadViewer
{
    class Window
    {
    public:
        enum MenuAction { NoAction=0, Iso=1, Front=2, Top=3, Right=4, Bottom=5, Left=6, Shaded=7, Wireframe=8, ResetView=9, ClearSelection=10, OpenFile=11, ZoomIn=12, ZoomOut=13 };
        Window(int width, int height, const char* title);
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        bool ShouldClose() const;
        void PollEvents();
        void SwapBuffers();

        GLFWwindow* GetHandle() const;
        float ConsumeScroll();
        int ConsumeMenuAction();
        std::string ConsumeDroppedPath();

    private:
        GLFWwindow* m_handle = nullptr;
        float m_scroll = 0.0f;
        int m_menuAction = 0;
        std::string m_droppedPath;
        WNDPROC m_previousWndProc = nullptr;
        static void ScrollCallback(GLFWwindow* handle, double x, double y);
        static void MouseButtonCallback(GLFWwindow* handle, int button, int action, int mods);
        static void DropCallback(GLFWwindow* handle, int count, const char** paths);
        void ShowContextMenu();
        static LRESULT CALLBACK NativeWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam);
    };
}
