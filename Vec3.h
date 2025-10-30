#pragma once
#define NORM (2560.0f/1600.0f)
#define INORM (1600.0f/2560.0f)
struct vec3 {
	float x, y, z;
	vec3(float x, float y, float z) 
	{
		this->x = x;
		this->y = y;
		this->z = z;
	}
	vec3() {

		this->x = NULL;
		this->y = NULL;
		this->z = NULL;
	}
};