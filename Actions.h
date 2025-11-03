#pragma once
#include <iostream>
#include <vector>
#include "Button.h"

std::vector<Button*> buttons;

std::function<void()>exitProgram() 
{
	glfwTerminate();
	return 0;
}

