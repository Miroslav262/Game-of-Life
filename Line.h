#pragma once

#include <glad/glad.h>


#include <GLFW/glfw3.h>

#include <iostream>
#include <string>
#include <map>
#include <ctime>

#include "Circle.h"
#include "Funcs.h"
#include "Interface.h"
#include "shader.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <ft2build.h>
#include FT_FREETYPE_H
#include "Rectange.h"
#include "DEFINES.h"
class Line : public Rectangle
{

public:
	Line(GLuint VAO, GLuint VBO, GLuint shaderProgram,  glm::vec3 positionPx, bool isHorisontal = true ):Rectangle(VAO, VBO, shaderProgram,LINE_WIDTH, LINE_HEIGHT, positionPx) {
        this->VAO = VAO;
        this->VBO = VBO;
        this->shaderProgram = shaderProgram;
        if (isHorisontal)
        {
            this->widthNDC= LINE_WIDTH / WIDTH * 2.0f;
            this->heightNDC = LINE_HEIGHT / HEIGHT * 2.0f;
        }
        else 
        {
            this->widthNDC = LINE_HEIGHT / WIDTH * 2.0f;
            this->heightNDC = LINE_WIDTH / HEIGHT * 2.0f;
        }

        float normX = positionPx.x / WIDTH * 2.0f - 1.0f;
        float normY = positionPx.y / HEIGHT* 2.0f - 1.0f;
        this->positionNDC = glm::vec3(normX, normY, positionPx.z);
        std::cout << this->widthNDC << " " << this->heightNDC << " " << std::endl;
    }
    void drawElement() override 
    {
        this->Rectangle::drawElement();
    }
    

};
