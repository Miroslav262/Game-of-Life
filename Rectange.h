#pragma once
#include <GLFW/glfw3.h>
#include <vector>
#include "Vec3.h"
#include "InterfaceElement.h"
#include "DEFINES.h"
#pragma once

class Rectangle : public InterfaceElement {
protected:
    GLuint VAO;
    GLuint VBO;
    GLuint shaderProgram;
    float widthNDC;
    float heightNDC;
    vec3 positionNDC;

public:
    Rectangle(GLuint VAO, GLuint VBO, GLuint shaderProgram, float widthPx, float heightPx, vec3 positionPx) {
        this->VAO = VAO;
        this->VBO = VBO;
        this->shaderProgram = shaderProgram;

        widthNDC = widthPx / WIDTH * 2.0f;
        heightNDC = heightPx / HEIGHT* 2.0f;

        float normX = positionPx.x / WIDTH * 2.0f - 1.0f;
        float normY = positionPx.y / HEIGHT* 2.0f - 1.0f;
        positionNDC = vec3(normX, normY, positionPx.z);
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
};
