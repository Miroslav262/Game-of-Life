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

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <ft2build.h>
#include FT_FREETYPE_H

class Table : public InterfaceElement
{
private:
		float **nodes;
		bool **color;
		Line** lines;

public:
	Table(int sep_x, int sep_y,) 
	{
		
	}
};
