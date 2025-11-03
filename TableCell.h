#pragma once
#include "DEFINES.h"
#include "Clickable.h"
#include "Rectange.h"

class TableCell : public Clickable
{
private:
	bool color;
	Rectangle* rect;
public:
	TableCell(GLuint VAO, GLuint VBO, float size, glm::vec3 positionPx)
	{
		this->rect = new Rectangle(VAO, VBO, WHITE, size, size, positionPx);
		color = false;
	}

	~TableCell() 
	{
		delete this->rect;
	}

	void drawElement() override
	{
		rect->drawElement();
	}

	void onClick() override
	{
		color = !color;
		rect->setColor((color)?BLACK:WHITE);
	}

	void clear() 
	{
		this->color = false;
		this->rect->setColor(WHITE);
	}

	bool getColor() { return this->color; }
	void setColor(bool color) 
	{
		this->color = color;
		rect->setColor((color) ? BLACK : WHITE);
	}
};
