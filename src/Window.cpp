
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
        glfwSetWindowUserPointer(m_handle, this);
        glfwSetScrollCallback(m_handle, ScrollCallback);
        glfwSetMouseButtonCallback(m_handle, MouseButtonCallback);
        glfwSetDropCallback(m_handle, DropCallback);
        HWND native = glfwGetWin32Window(m_handle);
        HMENU bar = CreateMenu();
        HMENU file = CreatePopupMenu();
        AppendMenuW(file, MF_STRING, OpenFile, L"Open model...\tCtrl+O");
        AppendMenuW(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(file), L"File");
        HMENU view = CreatePopupMenu();
        AppendMenuW(view, MF_STRING, Iso, L"Isometric\t1");
        AppendMenuW(view, MF_STRING, Front, L"Front\t2");
        AppendMenuW(view, MF_STRING, Top, L"Top\t3");
        AppendMenuW(view, MF_STRING, Right, L"Right\t4");
        AppendMenuW(view, MF_STRING, Bottom, L"Bottom\t5");
        AppendMenuW(view, MF_STRING, Left, L"Left\t6");
        AppendMenuW(view, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(view, MF_STRING, Shaded, L"Shaded view");
        AppendMenuW(view, MF_STRING, Wireframe, L"Wireframe view\tW");
        AppendMenuW(view, MF_STRING, ResetView, L"Reset view / fit");
        AppendMenuW(view, MF_STRING, ZoomIn, L"Zoom in\t+");
        AppendMenuW(view, MF_STRING, ZoomOut, L"Zoom out\t-");
        AppendMenuW(view, MF_STRING, ClearSelection, L"Clear face selection\tEsc");
        AppendMenuW(bar, MF_POPUP, reinterpret_cast<UINT_PTR>(view), L"View");
        SetMenu(native, bar); DrawMenuBar(native);
        SetWindowLongPtrW(native, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
        m_previousWndProc = reinterpret_cast<WNDPROC>(SetWindowLongPtrW(native, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(NativeWindowProc)));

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

    void Window::ScrollCallback(GLFWwindow* handle, double, double y)
    {
        auto* self = static_cast<Window*>(glfwGetWindowUserPointer(handle));
        if (self) self->m_scroll += static_cast<float>(y);
    }

    void Window::MouseButtonCallback(GLFWwindow* handle, int button, int action, int)
    {
        auto* self=static_cast<Window*>(glfwGetWindowUserPointer(handle));
        if (self && button==GLFW_MOUSE_BUTTON_RIGHT && action==GLFW_PRESS) self->ShowContextMenu();
    }

    void Window::DropCallback(GLFWwindow* handle, int count, const char** paths)
    {
        auto* self=static_cast<Window*>(glfwGetWindowUserPointer(handle));
        if(self && count>0 && paths && paths[0]) self->m_droppedPath=paths[0];
    }

    void Window::ShowContextMenu()
    {
        HWND hwnd=glfwGetWin32Window(m_handle);
        HMENU popup=CreatePopupMenu();
        AppendMenuW(popup, MF_STRING, Iso, L"Isometric");
        AppendMenuW(popup, MF_STRING, Front, L"Front");
        AppendMenuW(popup, MF_STRING, Top, L"Top");
        AppendMenuW(popup, MF_STRING, Right, L"Right");
        AppendMenuW(popup, MF_STRING, Bottom, L"Bottom");
        AppendMenuW(popup, MF_STRING, Left, L"Left");
        AppendMenuW(popup, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(popup, MF_STRING, Shaded, L"Shaded view");
        AppendMenuW(popup, MF_STRING, Wireframe, L"Wireframe view");
        AppendMenuW(popup, MF_STRING, ResetView, L"Reset view / fit");
        AppendMenuW(popup, MF_STRING, ZoomIn, L"Zoom in");
        AppendMenuW(popup, MF_STRING, ZoomOut, L"Zoom out");
        AppendMenuW(popup, MF_STRING, ClearSelection, L"Clear face selection");
        AppendMenuW(popup, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(popup, MF_STRING, OpenFile, L"Open model...");
        POINT point{};
        GetCursorPos(&point);
        UINT selected=TrackPopupMenu(popup, TPM_RIGHTBUTTON|TPM_RETURNCMD, point.x, point.y, 0, hwnd, nullptr);
        if ((selected>=Iso && selected<=ResetView) || selected==ClearSelection || selected==OpenFile || selected==ZoomIn || selected==ZoomOut) m_menuAction=static_cast<int>(selected);
        DestroyMenu(popup);
    }

    float Window::ConsumeScroll()
    {
        float value = m_scroll;
        m_scroll = 0.0f;
        return value;
    }

    int Window::ConsumeMenuAction()
    {
        int action=m_menuAction; m_menuAction=NoAction; return action;
    }

    std::string Window::ConsumeDroppedPath()
    {
        std::string path=std::move(m_droppedPath); m_droppedPath.clear(); return path;
    }

    LRESULT CALLBACK Window::NativeWindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
    {
        auto* self=reinterpret_cast<Window*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
        if (self && message==WM_COMMAND) {
            int command=LOWORD(wParam);
            if (command>=Iso && command<=ZoomOut) { self->m_menuAction=command; return 0; }
        }
        if (self && message==WM_CONTEXTMENU) {
            self->ShowContextMenu();
            return 0;
        }
        return self && self->m_previousWndProc ? CallWindowProcW(self->m_previousWndProc,hwnd,message,wParam,lParam) : DefWindowProcW(hwnd,message,wParam,lParam);
    }
}
