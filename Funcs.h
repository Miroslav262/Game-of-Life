#pragma once
//#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <string>
#include "Vec3.h"

void toNDC(GLFWwindow* window, GLuint &x, GLuint&y) {
	int width, height;
	glfwGetWindowSize(window, &width, &height);

	x = (GLuint)((x / width) * 2.0f - 1.0f);
	y = (GLuint)(1.0f - (y / height) * 2.0f);
}
void fromNDC(GLFWwindow* window, GLuint& x, GLuint& y)
{
	int width, height;
	glfwGetWindowSize(window, &width, &height);

	x = (GLuint)((x + 1.0f) / 2.0f * width);
	y = (GLuint)((y - 1.0f) / -2.0f *height);
}
//создание шейдера из цветовых компонент
static GLuint shaderByColor(int r, int g, int b)
{
    const char* vertexShaderSource = "#version 330 core\n"
        "layout (location = 0) in vec3 position;\n"
        "void main()\n"
        "{\n"
        "    gl_Position = vec4(position.x, position.y, position.z, 1.0);\n"
        "}\n";

    std::string rStr = std::to_string(r) + ".0 / 255.0";
    std::string gStr = std::to_string(g) + ".0 / 255.0";
    std::string bStr = std::to_string(b) + ".0 / 255.0";

    std::string fragmentShaderCode = "#version 330 core\n"
        "out vec4 color;\n"
        "void main()\n"
        "{\n"
        "    color = vec4(" + rStr + ", " + gStr + ", " + bStr + ", 1.0);\n"
        "}\n";

    const char* fragmentShaderSource = fragmentShaderCode.c_str();

    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    GLint success;
    GLchar infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return shaderProgram;
}
