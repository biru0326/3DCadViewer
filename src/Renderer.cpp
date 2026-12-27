#include "CadViewer/Renderer.h"

#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <stdexcept>

namespace CadViewer
{
    static GLuint Compile(GLenum type, const char* source)
    {
        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);
        GLint ok = GL_FALSE;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
        if (!ok) { glDeleteShader(shader); throw std::runtime_error("Shader compilation failed"); }
        return shader;
    }

    void Renderer::Initialize()
    {
        if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
            throw std::runtime_error("Failed to initialize GLAD");

        const char* vs = R"(#version 330 core
            layout(location=0) in vec3 aPosition;
            uniform mat4 uMvp;
            void main(){ gl_Position = uMvp * vec4(aPosition,1.0); }
        )";
        const char* fs = R"(#version 330 core
            out vec4 fragColor;
            uniform vec3 uColor;
            void main(){ fragColor = vec4(uColor,1.0); }
        )";
        GLuint v = Compile(GL_VERTEX_SHADER, vs), f = Compile(GL_FRAGMENT_SHADER, fs);
        m_program = glCreateProgram(); glAttachShader(m_program, v); glAttachShader(m_program, f);
        glLinkProgram(m_program); glDeleteShader(v); glDeleteShader(f);
        GLint ok = GL_FALSE; glGetProgramiv(m_program, GL_LINK_STATUS, &ok);
        if (!ok) throw std::runtime_error("Shader link failed");
        m_mvpLocation = glGetUniformLocation(m_program, "uMvp");
        m_colorLocation = glGetUniformLocation(m_program, "uColor");

        // Unit cube, triangles; scene elements are positioned with model matrices.
        const float vertices[] = {
            -.5f,-.5f,-.5f, .5f,-.5f,-.5f, .5f,.5f,-.5f, -.5f,-.5f,-.5f, .5f,.5f,-.5f, -.5f,.5f,-.5f,
            -.5f,-.5f,.5f, .5f,.5f,.5f, .5f,-.5f,.5f, -.5f,-.5f,.5f, -.5f,.5f,.5f, .5f,.5f,.5f,
            -.5f,-.5f,-.5f, -.5f,.5f,-.5f, -.5f,.5f,.5f, -.5f,-.5f,-.5f, -.5f,.5f,.5f, -.5f,-.5f,.5f,
            .5f,-.5f,-.5f, .5f,-.5f,.5f, .5f,.5f,.5f, .5f,-.5f,-.5f, .5f,.5f,.5f, .5f,.5f,-.5f,
            -.5f,-.5f,-.5f, -.5f,-.5f,.5f, .5f,-.5f,.5f, -.5f,-.5f,-.5f, .5f,-.5f,.5f, .5f,-.5f,-.5f,
            -.5f,.5f,-.5f, .5f,.5f,.5f, -.5f,.5f,.5f, -.5f,.5f,-.5f, .5f,.5f,-.5f, .5f,.5f,.5f
        };
        glGenVertexArrays(1, &m_vao); glGenBuffers(1, &m_vbo);
        glBindVertexArray(m_vao); glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
        glEnableVertexAttribArray(0); glBindVertexArray(0);
        glEnable(GL_DEPTH_TEST);
    }

    Renderer::~Renderer()
    {
        if (m_vbo) glDeleteBuffers(1, &m_vbo);
        if (m_vao) glDeleteVertexArrays(1, &m_vao);
        if (m_program) glDeleteProgram(m_program);
    }

    void Renderer::DrawBox(const glm::mat4& vp, const glm::vec3& pos, const glm::vec3& size, const glm::vec3& color)
    {
        glm::mat4 model = glm::translate(glm::mat4(1.0f), pos);
        model = glm::scale(model, size);
        glm::mat4 mvp = vp * model;
        glUniformMatrix4fv(m_mvpLocation, 1, GL_FALSE, &mvp[0][0]);
        glUniform3fv(m_colorLocation, 1, &color[0]);
        glDrawArrays(GL_TRIANGLES, 0, 36);
    }

    void Renderer::Render(float time, bool playing, bool reverse, float speed,
                          float yaw, float pitch, float distance, const glm::vec3& target, bool wireframe)
    {
        GLFWwindow* window = glfwGetCurrentContext(); int width=0, height=0;
        glfwGetFramebufferSize(window, &width, &height); if (height < 1) return;
        glViewport(0,0,width,height); glClearColor(0.055f,0.075f,0.105f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glm::mat4 projection = glm::perspective(glm::radians(42.0f), float(width)/float(height), .1f, 150.0f);
        glm::vec3 camera = target + distance * glm::vec3(std::cos(pitch)*std::sin(yaw), std::sin(pitch), std::cos(pitch)*std::cos(yaw));
        glm::mat4 view = glm::lookAt(camera, target, std::abs(std::cos(pitch)) < .08f ? glm::vec3(0,0,1) : glm::vec3(0,1,0));
        glm::mat4 vp = projection * view;
        glPolygonMode(GL_FRONT_AND_BACK, wireframe ? GL_LINE : GL_FILL);
        glUseProgram(m_program); glBindVertexArray(m_vao);
        // World grid and RGB world axes.
        for (int i=-10; i<=10; ++i) {
            DrawBox(vp,{float(i),-.46f,0},{.012f,.012f,20.0f},{.18f,.23f,.29f});
            DrawBox(vp,{0,-.46f,float(i)},{20.0f,.012f,.012f},{.18f,.23f,.29f});
        }
        DrawBox(vp,{2.5f,-.42f,0},{5.0f,.035f,.035f},{.90f,.20f,.20f});
        DrawBox(vp,{0,2.0f,0},{.035f,4.0f,.035f},{.20f,.85f,.35f});
        DrawBox(vp,{0,-.42f,2.5f},{.035f,.035f,5.0f},{.20f,.48f,.95f});
        // Work table and a simple gantry workcell.
        DrawBox(vp,{0,-.25f,0},{8,.35f,5},{.20f,.26f,.32f});
        DrawBox(vp,{0,1.85f,-1.8f},{7,.25f,.28f},{.27f,.34f,.40f});
        DrawBox(vp,{-3.25f,.8f,-1.8f},{.25f,2.2f,.28f},{.27f,.34f,.40f});
        DrawBox(vp,{3.25f,.8f,-1.8f},{.25f,2.2f,.28f},{.27f,.34f,.40f});
        // Moving carriage/tool and independently moving sheet.
        float phase = time * 1.35f;
        float toolX = 2.45f * std::sin(phase);
        float partX = 1.35f * std::sin(phase * .62f - .7f);
        DrawBox(vp,{toolX,1.45f,-1.2f},{.9f,.34f,.5f},{.10f,.68f,.90f});
        DrawBox(vp,{toolX,.38f,-1.2f},{.18f,1.35f,.18f},{.24f,.82f,.96f});
        DrawBox(vp,{partX,.08f,-1.2f},{2.2f,.14f,1.25f},{.90f,.55f,.20f});
        // Live position marker.
        DrawBox(vp,{toolX,.015f,-1.2f},{.10f,.05f,.10f},{.20f,.88f,.62f});
        glBindVertexArray(0); glUseProgram(0);
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
        (void)playing; (void)reverse; (void)speed;
    }
}
