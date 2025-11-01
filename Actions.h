#pragma once
#include <iostream>
#include <vector>
#include "Button.h"
void action1() { std::cout << "Button 1" << std::endl; }
void action2() { std::cout << "Button 2" << std::endl; }

std::vector<Button*> buttons;