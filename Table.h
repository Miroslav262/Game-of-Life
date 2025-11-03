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
#include "TableCell.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <ft2build.h>
#include FT_FREETYPE_H
#include "DEFINES.h"

class Table : public InterfaceElement
{
private:
		GLuint VAO, VBO;
		glm::vec2 **nodes;
		bool **color;
		Line** linesX;// горизонтальные
		Line** linesY;//вертикальные
		int sep;
		GLuint white = shaderByColor(255, 255, 255),
			gray = shaderByColor(100, 100, 100),
			black = shaderByColor(0, 0, 0);
		glm::vec2 size;
		float sizeS;
		glm::vec3 position;
public:
	Table(GLuint VAO, GLuint VBO, int sep, glm::vec3 position, glm::vec2 size)
	{
		this->position = position;
		this->size = size;
		this->sep = sep;
		this->sizeS = (float)(size.x / sep);
		this->VAO = VAO;
		this->VBO = VBO;
		nodes = new  glm::vec2*[sep];
		color = new bool* [sep];
		for (int i = 0; i<sep; i++) 
		{
			nodes[i] = new glm::vec2[sep];
			color[i] = new bool[sep];
		}
		for (int i = 0; i<sep; i++) 
		{
			for (int j = 0; j<sep; j++) 
			{
				nodes[i][j] = glm::vec2(position.x+sizeS*i, position.y + sizeS *j);
				color[i][j] = false;
			}
		}

		linesX = new Line*[sep + 1];
		linesY = new Line*[sep + 1];


		for (int i = 0; i < sep; i++) {
			linesX[i] = new Line(VAO, VBO, gray, glm::vec3(nodes[i][0].x, nodes[i][0].y, position.z+ADD));
		}
		linesX[sep] = new Line(VAO, VBO, gray, glm::vec3(position.x+size.x, position.y, position.z + ADD));
		
		for (int i = 0; i < sep; i++) {
			linesY[i] = new Line(VAO, VBO, gray, glm::vec3(nodes[0][i].x, nodes[0][i].y, position.z + ADD), false);
		}
		linesY[sep] = new Line(VAO, VBO, gray, glm::vec3(position.x, position.y + size.y, position.z + ADD), false);

	}
	~Table() 
	{
		for (int i = 0; i < sep; i++)
		{
			delete[] nodes[i];
			delete[] color[i];
		}
		for (int i = 0; i <= sep; i++)
		{
			delete[] linesX[i];
			delete[] linesY[i];
		}
		delete[] nodes;
		delete[] color;
		delete[] linesX;
		delete[] linesY;
	}
	void drawElement() override 
	{
		for (int i = 0; i <= sep; i++) {
			
			linesX[i]->drawElement();
			linesY[i]->drawElement();
		}
		for (int i = 0; i<sep; i++) 
		{
			for (int j = 0; j <sep; j++) 
			{
				InterfaceElement* el = new Rectangle(VAO, VBO, (color[i][j])?black:white, sizeS-LINE_WIDTH, sizeS - LINE_WIDTH,
											glm::vec3(nodes[i][j].x + LINE_WIDTH, nodes[i][j].y+LINE_WIDTH, position.z));
				el->drawElement();
				delete el;
			}
		}
		
	}
	void setColor(int i, int j, bool color = true) 
	{
		this->color[i][j] = color;
	}
	void randTable()
	{

		for (int i = 0; i < sep; i++)
		{
			for (int j = 0; j < sep; j++)
			{
				if ((float)(rand() % 100) / 100.0f < CRITCAL)
				{
					this->setColor(i, j);
				}
			}
		}
	}
	void newEpoch()
	{
		bool** new_state = new bool* [SIZE];
		for (int i = 0; i < SIZE; i++)
			new_state[i] = new bool[SIZE];

		for (int i = 0; i < SIZE; i++)
		{
			for (int j = 0; j < SIZE; j++)
			{
				int neighbours =
					(int)color[(i - 1 + SIZE) % SIZE][j] +
					(int)color[(i - 1 + SIZE) % SIZE][(j - 1 + SIZE) % SIZE] +
					(int)color[(i - 1 + SIZE) % SIZE][(j + 1) % SIZE] +
					(int)color[(i + 1) % SIZE][j] +
					(int)color[(i + 1) % SIZE][(j - 1 + SIZE) % SIZE] +
					(int)color[(i + 1) % SIZE][(j + 1) % SIZE] +
					(int)color[i][(j - 1 + SIZE) % SIZE] +
					(int)color[i][(j + 1) % SIZE];

				new_state[i][j] = (color[i][j] && (neighbours == 2 || neighbours == 3)) ||
					(!color[i][j] && neighbours == 3);
			}
		}

		for (int i = 0; i < SIZE; i++)
			for (int j = 0; j < SIZE; j++)
				color[i][j] = new_state[i][j];

		for (int i = 0; i < SIZE; i++)
			delete[] new_state[i];
		delete[] new_state;
	}
};
