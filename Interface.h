#pragma once
//#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <vector>
#define _USE_MATH_DEFINES
#include <math.h>
#include "Vec3.h"
#include "InterfaceElement.h"
#include "Rectange.h"
#include "Label.h"



void drawDefaultIntrface(GLuint VAO, GLuint VBO, const std::string& fontPath, Shader& shader, unsigned int width, unsigned int height)
{
    InterfaceElement* el = new Rectangle(VAO, VBO, shaderByColor(112, 168,134), 2, 1.2f, vec3(-1.0f, -0.6f, -1.0f));
    el->drawElement();

    InterfaceElement** buttons= new InterfaceElement* [5];
    for (int i = 0; i < 5; i++)
    {
        buttons[i] = new Rectangle(VAO, VBO, shaderByColor(67, 138, 96), 0.2, 0.07f, vec3(-0.95f + i * (0.2f + 0.05), -0.575f, -1.0f));
        buttons[i]->drawElement();
    }
    el = new Label(fontPath, shader, width,height, "Hello, world!", 71, 90, 1.0f,glm::vec3(0.1f, 0.7, 0.9f));
    el->drawElement();
}