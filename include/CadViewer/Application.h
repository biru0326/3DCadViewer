
#pragma once

#include "CadViewer/Window.h"
#include "CadViewer/Renderer.h"
#include <chrono>
#include <filesystem>
#include <string>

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
        float m_yaw = 0.78f;
        float m_pitch = 0.52f;
        float m_distance = 13.0f;
        glm::vec3 m_target{0.0f, 0.5f, 0.0f};
        bool m_wireframe = false;
        int m_selection = 0;
        bool m_showTestScene = true;
        MeshData m_importedMesh;
        std::string m_modelLabel;
        std::string m_statusMessage;
        void LoadModel(const std::filesystem::path& path);
        void BrowseForModel();
        float FitDistance() const;
    };
}
