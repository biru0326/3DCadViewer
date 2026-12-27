
cmake_minimum_required(VERSION 3.25)

project(CadViewer
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)


add_executable(CadViewer
    src/main.cpp
    src/Application.cpp
    src/Window.cpp
    src/Renderer.cpp
    src/testfile.cpp
    src/ModelLoader.cpp
)

target_include_directories(CadViewer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_definitions(CadViewer PRIVATE
    CADVIEWER_SHADER_DIR="${CMAKE_CURRENT_SOURCE_DIR}/shaders"
)


target_link_libraries(CadViewer PRIVATE
    glfw
    glad::glad
    glm::glm
    OpenGL::GL
    comdlg32
)

if(MSVC)
    target_compile_options(CadViewer PRIVATE /W4 /permissive-)
endif()
