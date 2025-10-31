#pragma once
#include "InterfaceElement.h"
#include "Rectange.h"
#include "Label.h"
class Button : public InterfaceElement 
{
private:
	Rectangle *rect;
	Label * label;

public:
	Button(GLuint VAO, GLuint VBO, glm::vec3 position, glm::vec2 rect_size, glm::vec3 rect_color,std::string fontpath ,std::string text, float scale, glm::vec3 label_color) 
	{
		rect = new Rectangle(VAO, VBO, shaderByColor(rect_color.x, rect_color.y, rect_color.z), rect_size.x, rect_size.y, position);
		

		Label* tempLabel = new Label(fontpath, text, 0.0f, 0.0f, scale, label_color);
		glm::vec2 label_size = tempLabel->getSize();
		glm::vec2 label_position = glm::vec2(position.x + rect_size.x/2 - label_size.x/2, position.y + rect_size.y/2 - label_size.y/2);
		tempLabel->setPosition(glm::vec3(label_position.x, label_position.y, position.z+ADD));

		label = new Label(*tempLabel);
		delete tempLabel;
	}
	void drawElement() override
	{
		rect->drawElement();
		label->drawElement();
	}
};