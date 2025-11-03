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

	bool isInside(float x, float y) override
	{
		float left = rect->getPosition().x;
		float right = left + rect->getSize().x;
		float top = rect->getPosition().y;
		float floor = top + rect->getSize().y;

		return (x >= left && x <= right &&
			y >= top && y <= floor);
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
