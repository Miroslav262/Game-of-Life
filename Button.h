#pragma once
#include "InterfaceElement.h"
#include "Rectange.h"
#include "Label.h"
#include "Clickable.h"
class Button : public Clickable
{
private:
	Rectangle *rect;
	Label * label;
	std::function<void()> action;
public:
	Button(glm::vec3 position, glm::vec2 rect_size, glm::vec3 rect_color,std::string fontpath ,std::string text, float scale, glm::vec3 label_color, std::function<void()> action)
	{
		this->action = action;
		GLuint VBO, VAO;
		glGenVertexArrays(1, &VAO);
		glGenBuffers(1, &VBO);

		rect = new Rectangle(VAO, VBO, shaderByColor((int)(rect_color.x), (int)(rect_color.y), (int)(rect_color.z)), rect_size.x, rect_size.y, position);
		

		Label* tempLabel = new Label(fontpath, text, 0.0f, 0.0f, scale, label_color);
		glm::vec2 label_size = tempLabel->getSize();
		glm::vec2 label_position = glm::vec2(position.x + rect_size.x/2 - label_size.x/2, position.y + rect_size.y/2 - label_size.y/2);
		tempLabel->setPosition(glm::vec3(label_position.x, label_position.y, position.z+ADD));

		label = new Label(*tempLabel);
		delete tempLabel;
	}
	~Button() 
	{
		delete this->rect;
		delete this->label;
	}
	bool isInside(float x, float y)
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
		label->drawElement();
	}
	void onClick() override
	{
		this->action();
	}
};