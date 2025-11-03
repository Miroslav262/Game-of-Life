#pragma once
#include <GLFW/glfw3.h>
#include <vector>
#include "DEFINES.h"
#define _USE_MATH_DEFINES
#include <math.h>

#include "InterfaceElement.h"
#include "Rectange.h"
#include "Label.h"
#include "Line.h"
#include "Table.h"
#include "Button.h"
#include "Actions.h"
#include "TableCell.h"

class Interface 
{
private:
    std::vector<InterfaceElement*> elements;
    Table* table;
public:
    Interface(GLuint VAO, GLuint VBO)
    {
        table = new Table(VAO, VBO, glm::vec3(985.0f, 25.0f, 0.2f), glm::vec2(1550.0f, 1550.0f));

        elements = {
                new Rectangle(VAO, VBO, shaderByColor(112, 168,134), 2560.0f, 1600.0f, glm::vec3(0.0f, 0.0f, 0.0f)),
                new Rectangle(VAO, VBO, shaderByColor(255, 255, 255), 1550.0f, 1550.0f, glm::vec3(985.0f, 25.0f , 0.1f)),
                new Label(FONTPATH, "Hello, world!", 400, 1300, 1.0f,glm::vec3(25, 45, 155)),
               // new Button(glm::vec3(200, 400, 0.5f), glm::vec2(300,150), glm::vec3(25, 250, 89), FONTPATH, "Hello1", 2.5f, glm::vec3(180, 240, 78), action1),
                new Button(glm::vec3(100, 200, 0.5f), glm::vec2(300,150), glm::vec3(25, 250, 89), FONTPATH, "Hello2", 2.5f, glm::vec3(180, 240, 78), [this]() { table->randTable(); })
                    };
        for (InterfaceElement* el: elements)
            if (Button* derivedPtr = dynamic_cast<Button*>(el))
            {
                buttons.push_back(derivedPtr);
            }

    }

    ~Interface()
    {
        delete table;
        for (InterfaceElement* el : elements) {
            delete el;
        }
    }

    void drawInterface()
    {
        for (InterfaceElement* el : elements)
        {
            el->drawElement();
        }
        table->drawElement();
    }

    std::vector<InterfaceElement*> getInterfaceElement() { this->elements; }
    Table* getTable() { return this->table; }
};