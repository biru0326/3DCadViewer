#pragma once

#include <glm/glm.hpp>
#include <filesystem>
#include <vector>

namespace CadViewer
{
    struct BoxPrimitive { glm::vec3 position; glm::vec3 size; glm::vec3 color; };
    struct MeshData {
        std::vector<glm::vec3> triangles;
        glm::vec3 minimum{0.0f};
        glm::vec3 maximum{0.0f};
        bool empty() const { return triangles.empty(); }
    };
    class TestScene
    {
    public:
        static std::vector<BoxPrimitive> Build(float time);
    };
    class ModelLoader
    {
    public:
        static MeshData Load(const std::filesystem::path& path);
    };
}
