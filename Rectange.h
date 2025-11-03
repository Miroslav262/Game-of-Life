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

#include "DEFINES.h"
#pragma once

class Rectangle : public InterfaceElement {
protected:
    GLuint VAO;
    GLuint VBO;
    GLuint shaderProgram;
    float widthNDC;
    float heightNDC;
    glm::vec3 positionNDC;
    glm::vec3 positionPx;
    glm::vec2 size;

public:
    Rectangle(GLuint VAO, GLuint VBO, GLuint shaderProgram, float widthPx, float heightPx, glm::vec3 positionPx) {
        this->size = glm::vec2(widthPx, heightPx);
        this->positionPx = positionPx;
        this->VAO = VAO;
        this->VBO = VBO;
        this->shaderProgram = shaderProgram;

        widthNDC = widthPx / WIDTH * 2.0f;
        heightNDC = heightPx / HEIGHT* 2.0f;

        float normX = positionPx.x / WIDTH * 2.0f - 1.0f;
        float normY = positionPx.y / HEIGHT* 2.0f - 1.0f;
        positionNDC = glm::vec3(normX, normY, positionPx.z);
    }

    void drawElement() override {
        GLfloat vertices[] = {
            positionNDC.x,                positionNDC.y,                 positionNDC.z, 
            positionNDC.x + widthNDC,     positionNDC.y,                 positionNDC.z, 
            positionNDC.x + widthNDC,     positionNDC.y + heightNDC,     positionNDC.z, 
            positionNDC.x,                positionNDC.y + heightNDC,     positionNDC.z  
        };

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (void*)0);
        glEnableVertexAttribArray(0);
        glBindVertexArray(0);

        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
        glBindVertexArray(0);
    }
    glm::vec3 getPosition() { return this->positionPx; }
    glm::vec2 getSize() { return this->size; }
    void setColor(GLuint shaderProgram) { this->shaderProgram = shaderProgram; }
};
