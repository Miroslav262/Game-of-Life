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
#include "Line.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <ft2build.h>
#include FT_FREETYPE_H

class Table : public InterfaceElement
{
private:
		GLuint VAO, VBO;
		glm::vec2 **nodes;
		bool **color;
		Line** linesX;// горизонтальные
		Line** linesY;//вертикальные
		int sep;

public:
	Table(GLuint VAO, GLuint VBO, int sep, glm::vec3 position, glm::vec2 size)
	{
		this->sep = sep;
		this->VAO = VAO;
		this->VBO = VBO;
		nodes = new  glm::vec2*[sep];
		for (int i = 0; i<sep; i++) 
		{
			nodes[i] = new glm::vec2[sep];
		}
		for (int i = 0; i<sep; i++) 
		{
			for (int j = 0; j<sep; j++) 
			{
				nodes[i][j] = glm::vec2(position.x+size.x/sep*i, position.y + size.y/sep*j);
			}
		}

		linesX = new Line*[sep + 1];
		linesY = new Line*[sep + 1];


		for (int i = 0; i < sep; i++) {
			linesX[i] = new Line(VAO, VBO, shaderByColor(0, 0, 0), glm::vec3(nodes[i][0].x, nodes[i][0].y, 0.5f));
		}
		linesX[sep] = new Line(VAO, VBO, shaderByColor(0, 0, 0), glm::vec3(position.x+size.x, position.y, 0.5f));
		
		for (int i = 0; i < sep; i++) {
			linesY[i] = new Line(VAO, VBO, shaderByColor(0, 0, 0), glm::vec3(nodes[0][i].x, nodes[0][i].y, 0.5f), false);
		}
		linesY[sep] = new Line(VAO, VBO, shaderByColor(0, 0, 0), glm::vec3(position.x, position.y + size.y, 0.5f), false);

	}
	void drawElement() override 
	{
		for (int i = 0; i <= sep; i++) {
			
			linesX[i]->drawElement();
			linesY[i]->drawElement();
		}

	}
};
