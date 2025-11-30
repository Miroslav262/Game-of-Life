
#pragma once
#define LINE_WIDTH (3.0f)
#define LINE_HEIGHT (1550.0f)
#define WIDTH (2560.0f)
#define HEIGHT (1600.0f)
#define NORM (2560.0f/1600.0f)
#define INORM (1600.0f/2560.0f)
#define SIZE 45
#define ADD 0.01f
#define CRITCAL (0.5f)
#define DELAY 250
#define VERTEX_SHADER "text.vs"
#define FRAGMENT_SHADER "text.fs"
//#define FONTPATH "a_AlternaSw.TTF"
#define FONTPATH "Comic Sans MS.ttf"
#define FONTSIZE 48
#include "ShaderCache.h"
extern ShaderCache* shaderCache;

#define WHITE shaderCache->getShaders()[0]
#define BLACK shaderCache->getShaders()[1]
#define GREY shaderCache->getShaders()[2]
#define GREEN shaderCache->getShaders()[3]

