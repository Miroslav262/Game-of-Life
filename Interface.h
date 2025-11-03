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
        float xPos = 200, yPos = 325, xSize = 700, ySize = 150, dY = 50, fontSize = 1.5f;
        elements = {
                new Rectangle(VAO, VBO, shaderByColor(112, 168,134), 2560.0f, 1600.0f, glm::vec3(0.0f, 0.0f, 0.0f)),
                new Rectangle(VAO, VBO, shaderByColor(255, 255, 255), 1550.0f, 1550.0f, glm::vec3(985.0f, 25.0f , 0.1f)),
                new Button(glm::vec3(xPos, yPos,              0.5f), glm::vec2(xSize, ySize), GREEN, FONTPATH, "Exit", fontSize, exitProgram),
                new Button(glm::vec3(xPos, yPos + (dY + ySize) * 1, 0.5f), glm::vec2(xSize, ySize), GREEN, FONTPATH, "Set random position", fontSize, [this]() { table->randTable(); }),
                new Button(glm::vec3(xPos, yPos + (dY + ySize) * 2, 0.5f), glm::vec2(xSize, ySize), GREEN, FONTPATH, "Restart", fontSize, [this]() { table->clearTable(); }),
                new Button(glm::vec3(xPos, yPos + (dY + ySize) * 3, 0.5f), glm::vec2(xSize, ySize), GREEN, FONTPATH, "Stop", fontSize, [this]() { table->setPause(); }),
                new Button(glm::vec3(xPos, yPos + (dY + ySize) * 4, 0.5f), glm::vec2(xSize, ySize), GREEN, FONTPATH, "Start", fontSize, [this]() { table->startEpoch(); })
                    };

        for (InterfaceElement* el: elements)
            if (Clickable* derivedPtr = dynamic_cast<Clickable*>(el))
            {
                buttons.push_back(derivedPtr);
            }
        for (int i = 0; i<SIZE; i++) 
        {
            for (int j = 0; j<SIZE; j++) 
            {
                buttons.push_back((Clickable*)table->getTableCell(i,j));
            }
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