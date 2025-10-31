#pragma once
#include <GLFW/glfw3.h>
#include <vector>
#include "DEFINES.h"
#define _USE_MATH_DEFINES
#include <math.h>

#include "InterfaceElement.h"
#include "Rectange.h"
#include "Label.h"
#include "Line.h"
#include "Table.h"
#include "Button.h"

//int width = 2560, height = 1600;

void drawDefaultInterface(GLuint VAO, GLuint VBO, const std::string& fontPath, Table* table)
{
    InterfaceElement* interface[] = {
        new Rectangle(VAO, VBO, shaderByColor(112, 168,134), 2560.0f, 1600.0f, glm::vec3(0.0f, 0.0f, 0.0f)),
        new Rectangle(VAO, VBO, shaderByColor(255, 255, 255), 1550.0f, 1550.0f, glm::vec3(985.0f, 25.0f , 0.1f)),
        new Label(fontPath, "Hello, world!", 400, 1300, 1.0f,glm::vec3(25, 45, 155)),
        new Button(VAO, VBO, glm::vec3(200, 400, 0.5f), glm::vec2(300,150), glm::vec3(25, 250, 89), FONTPATH, "Hello", 2.5f, glm::vec3(180, 240, 78))

    };

    int length = 4;
    for (int i = 0; i < length; i++)
    {
        interface[i]->drawElement();
    }
    table->drawElement();

    
}