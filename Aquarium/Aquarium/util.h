#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "Direction.h"
unsigned int createShader(const char* vsSource, const char* fsSource);
unsigned loadImageToTexture(const char* filePath);
GLFWcursor* loadImageToCursor(const char* filePath);
void drawFish(unsigned int shader, unsigned int vao, unsigned int texture, float x, float y, float widthPx, float heightPx, int windowW, int windowH, Direction facing);
