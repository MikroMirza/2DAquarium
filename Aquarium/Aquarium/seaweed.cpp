#include "seaweed.h"
#include <GL/glew.h>

unsigned int Seaweed::seaweedVAO = 0;
unsigned int Seaweed::seaweedVBO = 0;
unsigned int Seaweed::seaweedEBO = 0;
unsigned int Seaweed::seaweedTexture = 0;

Seaweed::Seaweed() : x(0.0f), y(0.0f), size(0.0f) {}
Seaweed::Seaweed(float setX, float setY, float setSize) : x(setX), y(setY), size(setSize){}

void Seaweed::InitGL() {
    float verts[] = {
        -0.5f, 0.0f, 0.0f, 0.0f,
         0.5f, 0.0f, 1.0f, 0.0f,
         0.5f, 1.0f, 1.0f, 1.0f,
        -0.5f, 1.0f, 0.0f, 1.0f
    };

    glBindBuffer(GL_ARRAY_BUFFER, seaweedVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(verts), verts);
    unsigned int inds[] = { 0,1,2, 2,3,0 };

    glGenVertexArrays(1, &seaweedVAO);
    glGenBuffers(1, &seaweedVBO);
    glGenBuffers(1, &seaweedEBO);

    glBindVertexArray(seaweedVAO);
    glBindBuffer(GL_ARRAY_BUFFER, seaweedVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, seaweedEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(inds), inds, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void Seaweed::draw(unsigned int shader) const {
    glUseProgram(shader);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, seaweedTexture);
    GLint loc = glGetUniformLocation(shader, "uTexture");
    glUniform1i(loc, 0);

    GLint locPos = glGetUniformLocation(shader, "uOffset");
    GLint locScale = glGetUniformLocation(shader, "uScale");
    if (locPos >= 0) glUniform2f(locPos, x, y);
    if (locScale >= 0) glUniform2f(locScale, 0.1f, size);

    glBindVertexArray(seaweedVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}
