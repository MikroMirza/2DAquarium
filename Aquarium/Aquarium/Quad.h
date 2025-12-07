#pragma once
#include <GL/glew.h>
#include <string>

class Quad {
private:
    unsigned int texture;

    unsigned int quadVAO;
    unsigned int quadVBO;
    unsigned int quadEBO;
    unsigned int shader;

public:
    Quad(unsigned int shader);
    void initQuad(float verts[], int vertCount, int indices[], int indexCount, const char* path);
    void draw();
};