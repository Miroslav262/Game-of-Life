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
		Line** linesX;// горизонтальные
		Line** linesY;//вертикальные
		glm::vec2 size;
		float sizeS;
		glm::vec3 position;
		TableCell*** squares;
		bool isStopted;
public:
	Table(GLuint VAO, GLuint VBO, glm::vec3 position, glm::vec2 size)
	{
		this->isStopted = true;
		this->position = position;
		this->size = size;
		this->sizeS = (float)(size.x / SIZE);
		this->VAO = VAO;
		this->VBO = VBO;
		nodes = new  glm::vec2*[SIZE];
		this->squares = new TableCell **[SIZE];
		for (int i = 0; i< SIZE; i++)
		{
			nodes[i] = new glm::vec2[SIZE];
			this->squares[i] = new TableCell * [SIZE];
		}
		for (int i = 0; i< SIZE; i++)
		{
			for (int j = 0; j< SIZE; j++)
			{
				nodes[i][j] = glm::vec2(position.x+sizeS*i, position.y + sizeS *j);
				this->squares[i][j] = new TableCell(VAO, VBO, this->sizeS - LINE_WIDTH, glm::vec3(nodes[i][j].x + LINE_WIDTH, nodes[i][j].y + LINE_WIDTH, position.z));
			}
		}

		linesX = new Line*[SIZE + 1];
		linesY = new Line*[SIZE + 1];


		for (int i = 0; i < SIZE; i++) {
			linesX[i] = new Line(VAO, VBO, GREY, glm::vec3(nodes[i][0].x, nodes[i][0].y, position.z+ADD));
		}
		linesX[SIZE] = new Line(VAO, VBO, GREY, glm::vec3(position.x+size.x, position.y, position.z + ADD));
		
		for (int i = 0; i < SIZE; i++) {
			linesY[i] = new Line(VAO, VBO, GREY, glm::vec3(nodes[0][i].x, nodes[0][i].y, position.z + ADD), false);
		}
		linesY[SIZE] = new Line(VAO, VBO, GREY, glm::vec3(position.x, position.y + size.y, position.z + ADD), false);

	}
	~Table() 
	{
		for(int i = 0; i<SIZE; i++)
			for (int j = 0; j<SIZE;j++) 
			{
				delete squares[i][j];
				squares[i][j] = nullptr;
			}
		for (int i = 0; i < SIZE; i++)
		{
			delete[] this->nodes[i];
			delete[] this->squares[i];
		}
		for (int i = 0; i <= SIZE; i++)
		{
			delete[] linesX[i];
			delete[] linesY[i];
		}
		delete[] this->nodes;
		delete[] this->squares;
		delete[] this->linesX;
		delete[] this->linesY;
	}

	TableCell* getTableCell(int i, int j) { return this->squares[i][j]; }

	void drawElement() override 
	{
		for (int i = 0; i <= SIZE; i++) {
			
			linesX[i]->drawElement();
			linesY[i]->drawElement();
		}
		for (int i = 0; i< SIZE; i++)
		{
			for (int j = 0; j <SIZE; j++) 
			{
				this->squares[i][j]->drawElement();
			}
		}
		
	}
	void randTable()
	{
		this->clearTable();

		for (int i = 0; i < SIZE; i++)
		{
			for (int j = 0; j < SIZE; j++)
			{
				if ((float)(rand() % 100) / 100.0f < CRITCAL)
				{
					this->squares[i][j]->onClick();
				}
			}
		}
	}
	void newEpoch()
	{
		if (!isStopted)
		{
			bool** new_state = new bool* [SIZE];
			for (int i = 0; i < SIZE; i++)
				new_state[i] = new bool[SIZE];

			for (int i = 0; i < SIZE; i++)
			{
				for (int j = 0; j < SIZE; j++)
				{
					int neighbours =
						(int)squares[(i - 1 + SIZE) % SIZE][j]->getColor() +
						(int)squares[(i - 1 + SIZE) % SIZE][(j - 1 + SIZE) % SIZE]->getColor() +
						(int)squares[(i - 1 + SIZE) % SIZE][(j + 1) % SIZE]->getColor() +
						(int)squares[(i + 1) % SIZE][j]->getColor() +
						(int)squares[(i + 1) % SIZE][(j - 1 + SIZE) % SIZE]->getColor() +
						(int)squares[(i + 1) % SIZE][(j + 1) % SIZE]->getColor() +
						(int)squares[i][(j - 1 + SIZE) % SIZE]->getColor() +
						(int)squares[i][(j + 1) % SIZE]->getColor();

					new_state[i][j] = (squares[i][j]->getColor() && (neighbours == 2 || neighbours == 3)) ||
						(!squares[i][j]->getColor() && neighbours == 3);
				}
			}
			for (int i = 0; i < SIZE; i++)
				for (int j = 0; j < SIZE; j++)
					squares[i][j]->setColor(new_state[i][j]);

			for (int i = 0; i < SIZE; i++)
				delete[] new_state[i];
			delete[] new_state;
		}
	}

	void startEpoch() 
	{
		this->isStopted = false;
	}

	void clearTable() 
	{
		this->isStopted = true;
		for (int i = 0; i < SIZE; i++)
		{
			for (int j = 0; j < SIZE; j++)
			{
				squares[i][j]->clear();
			}
		}
	}

	void setPause() { this->isStopted = true; }
};
