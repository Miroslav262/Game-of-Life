#pragma once
#include <GLFW/glfw3.h>
#include <vector>
#include "DEFINES.h"
#define _USE_MATH_DEFINES
#include <math.h>
#include "Vec3.h"
#include "InterfaceElement.h"
#include "Rectange.h"
#include "Label.h"
#include "Line.h"
#include "Table.h"

//int width = 2560, height = 1600;

void drawDefaultIntrface(GLuint VAO, GLuint VBO, const std::string& fontPath, Shader& shader)
{
    InterfaceElement* interface[] = {
        new Rectangle(VAO, VBO, shaderByColor(112, 168,134), 2560.0f, 1600.0f, glm::vec3(0.0f, 0.0f, 0.0f)),
        new Rectangle(VAO, VBO, shaderByColor(255, 255, 255), 1550.0f, 1550.0f, glm::vec3(985.0f, 25.0f , 0.1f)),
        new Label(fontPath, shader, "Hello, world!", 800, 1300, 1.0f,glm::vec3(0.1f, 0.7, 0.9f)),
       /*
        new Line(VAO, VBO, shaderByColor(0,0,0),vec3(985.0f, 25.0f, 1.0f)),
        new Line(VAO, VBO, shaderByColor(0,0,0),vec3(985.0f, 25.0f, 1.0f), false)
        */

    };

    int length = 3;
    for (int i = 0; i < length; i++)
    {
        interface[i]->drawElement();
    }
    InterfaceElement* a = new Table(VAO, VBO, 10, glm::vec3(985.0f, 25.0f, 0.1f), glm::vec2(1550.0f, 1550.0f));
    a->drawElement();
    /*
    for (float i = 0.0f; i < 500.0f; i+=50.0f ) {
        InterfaceElement* a = new Line(VAO, VBO, shaderByColor(0, 0, 0), vec3(985.0f+i, 25.0f, 2.0f), WIDTH, HEIGHT);
        a = new Rectangle(VAO, VBO, shaderByColor(43, 65, 10), LINE_WIDTH, LINE_HEIGHT, vec3(985.0f, 25.0f, 2.0f), width, height);
        a->drawElement();
    }
    */

}