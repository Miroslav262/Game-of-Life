#pragma once
#include <iostream>
#include <vector>
#include "Button.h"
#include "Clickable.h"


std::vector<Clickable*> buttons;

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mode)
{
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GL_TRUE);
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);

        int width, height;
        glfwGetWindowSize(window, &width, &height);
        ypos = height - ypos;

        for (Clickable* btn : buttons) {

            if (btn->isInside((float)xpos, (float)ypos)) {
                btn->onClick();
            }
        }
    }
}


std::function<void()>exitProgram() 
{
	glfwTerminate();
	exit(0);
}

