#pragma once
#include "InterfaceElement.h"
class Clickable : public InterfaceElement
{
public:
	virtual void drawElement() = 0;
	virtual void onClick() = 0;
	virtual bool isInside(float x, float y) = 0;
};
