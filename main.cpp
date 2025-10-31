
#include <glad/glad.h>


#include <GLFW/glfw3.h>

#include <iostream>
#include <string>
#include <map>
#include <ctime>
#include <chrono>
#include <thread>

//#include <windows.h>

#include "Circle.h"
#include "Funcs.h"
#include "Interface.h"
#include "shader.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <ft2build.h>
#include FT_FREETYPE_H


double xpos, ypos;

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mode);
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);

int main()
{
    srand((unsigned int)time(NULL));
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);

    const GLuint width_scr = mode->width, height_scr = mode->height;
    const float norm = (const float)(width_scr / height_scr);

    GLFWwindow* window = glfwCreateWindow(mode->width, mode->height, "Полноэкранное окно", monitor, nullptr);

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glfwSetKeyCallback(window, key_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);

    int width, height;
    glfwGetFramebufferSize(window, &width, &height);
    glViewport(0, 0, width, height);

    GLuint VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    shader = new Shader(VERTEX_SHADER, FRAGMENT_SHADER);
   // Shade::shader("text.vs", "text.fs");

    Table* table = new Table(VAO, VBO, SIZE, glm::vec3(985.0f, 25.0f, 0.2f), glm::vec2(1550.0f, 1550.0f));
    table->randTable();

    auto start = std::chrono::steady_clock::now();

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);


        drawDefaultInterface(VAO, VBO, "a_AlternaSw.TTF", table);

        if (std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start) > std::chrono::milliseconds(DELAY))
        {
            start = std::chrono::steady_clock::now();
            table->newEpoch();

        }
       glfwSwapBuffers(window);
       
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);

    glfwTerminate();
    return 0;
}


void key_callback(GLFWwindow* window, int key, int scancode, int action, int mode)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GL_TRUE);
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {

        glfwGetCursorPos(window, &xpos, &ypos);
        std::cout << "ЛКМ нажата в: x = " << xpos << ", y = " << ypos << std::endl;
    }
}
