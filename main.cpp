#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <string>
#include <map>
#include <ctime>
#include <chrono>
#include <thread>

#include "Circle.h"
#include "Funcs.h"
#include "Interface.h"
#include "shader.h"
#include "ShaderCache.h"
#include "Clickable.h"
#include "Actions.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <ft2build.h>
#include FT_FREETYPE_H

ShaderCache* shaderCache = nullptr;

int main()
{
    srand((unsigned int)time(NULL));

    // ================= GLFW INIT =================
    if (!glfwInit()) {
        std::cerr << "GLFW init failed\n";
        return -1;
    }
    /*
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
    */

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    if (!monitor) {
        std::cerr << "No primary monitor found\n";
        return -1;
    }

    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    if (!mode) {
        std::cerr << "Failed to get video mode\n";
        return -1;
    }

    const GLuint width_scr = mode->width;
    const GLuint height_scr = mode->height;
    const float norm = (float)width_scr / (float)height_scr;

    GLFWwindow* window = glfwCreateWindow(
        mode->width,
        mode->height,
        "Life",
        monitor,
        nullptr
    );

    if (!window) {
        std::cerr << "Window creation failed\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // ================= GLAD =================
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Ошибка инициализации GLAD\n";
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    std::cout << "OpenGL Version: "
        << glGetString(GL_VERSION) << std::endl;

    // ================= CALLBACKS =================
    glfwSetKeyCallback(window, key_callback);

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    // ================= BUFFERS =================
    GLuint VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    shader = new Shader(VERTEX_SHADER, FRAGMENT_SHADER);

    shaderCache = new ShaderCache{
        shaderByColor(255,255,255),
        shaderByColor(0,0,0),
        shaderByColor(150,150,150),
        shaderByColor(165,235,86)
    };

    Interface* inter = new Interface(VAO, VBO);

    glfwSetMouseButtonCallback(window, mouse_button_callback);

    auto start = std::chrono::steady_clock::now();

    // ================= MAIN LOOP =================
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        if (inter)
            inter->drawInterface();

        if (std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - start)
            > std::chrono::milliseconds(DELAY))
        {
            start = std::chrono::steady_clock::now();

            if (inter && inter->getTable())
                inter->getTable()->newEpoch();
        }

        glfwSwapBuffers(window);
    }

    // ================= CLEANUP =================
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);

    delete inter;
    delete shader;

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}