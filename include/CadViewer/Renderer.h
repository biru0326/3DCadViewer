
#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>

namespace CadViewer
{
    class Renderer
    {
    public:
        ~Renderer();
        void Initialize();
        void Render(float time, bool playing, bool reverse, float speed,
                    float yaw, float pitch, float distance, const glm::vec3& target, bool wireframe);
        int PickFace(double x, double y, int width, int height, float time,
                     float yaw, float pitch, float distance, const glm::vec3& target) const;
        void SetSelection(int selection) { m_selection = selection; }
    private:
        GLuint m_program = 0;
        GLuint m_vao = 0;
        GLuint m_vbo = 0;
        GLint m_mvpLocation = -1;
        GLint m_colorLocation = -1;
        int m_selection = 0;
        void DrawBox(const glm::mat4& viewProjection, const glm::vec3& position,
                     const glm::vec3& size, const glm::vec3& color);
    };
}
