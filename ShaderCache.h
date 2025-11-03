#pragma once
#include "Shader.h"
#include <vector>
class ShaderCache
{
private:
	std::vector<GLuint> shaders;
public:
	ShaderCache(std::initializer_list<GLuint> il)
	{
		shaders = il;
	}
	~ShaderCache() 
	{
		for(GLuint el : shaders)
		glDeleteProgram(el);
	}

	std::vector<GLuint> getShaders() { return this->shaders; }
};
