#pragma once
//#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <vector>
#include "Vec3.h"
#include "InterfaceElement.h"

class Rectangle :public InterfaceElement {
private:
    GLuint VAO;
    GLuint VBO;
    GLuint shaderProgram;
    float a;
    float b;
    vec3 position;

public:
    Rectangle(GLuint VAO, GLuint VBO, GLuint shaderProgram, float a, float b, vec3 position) {
        this->VAO = VAO;
        this->VBO = VBO;
        this->shaderProgram = shaderProgram;
        this->a = a;
        this->b = b;
        this->position = position;
        position.y;
    }
    void drawElement()
    {
        GLfloat vertices[] = {
            position.x,     position.y * NORM,     position.z, // нижний левый
            position.x + a, position.y * NORM,     position.z, // нижний правый
            position.x + a, (position.y + b) * NORM, position.z, // верхний правый
            position.x,     (position.y + b) * NORM, position.z  // верхний левый
        };

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (void*)0);
        glEnableVertexAttribArray(0);
        glBindVertexArray(0);

        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, 4); // 4 вершины
        glBindVertexArray(0);
    }
    
    
};


