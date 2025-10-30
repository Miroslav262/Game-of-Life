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

class Circle : public InterfaceElement {
private:
    GLuint VAO;
    GLuint VBO;
    GLuint shaderProgram;
    float radius;
    int numSegments;
    glm::vec3 position;

public:
    Circle(GLuint VAO, GLuint VBO, GLuint shaderProgram, float radius, int numSegments, glm::vec3 position) {
        this->VAO = VAO;
        this->VBO = VBO;
        this->shaderProgram = shaderProgram;
        this->radius = radius;
        this->numSegments = numSegments;
        this->position = position;
    }

    void drawElement() {
        std::vector<GLfloat> vertices;

        vertices.push_back(position.x);
        vertices.push_back(position.y*NORM);
        vertices.push_back(position.z);

        for (int i = 0; i <= numSegments; ++i) {
            float angle = (float)(2.0f * M_PI * i / numSegments);
            float x = position.x + radius * cos(angle);
            float y = (position.y + radius * sin(angle))*NORM;
            vertices.push_back(x);
            vertices.push_back(y);
            vertices.push_back(position.z);
        }

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(GLfloat), vertices.data(), GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(GLfloat), (void*)0);
        glEnableVertexAttribArray(0);
        glBindVertexArray(0);

        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, numSegments + 2);
        glBindVertexArray(0);
    }
};

