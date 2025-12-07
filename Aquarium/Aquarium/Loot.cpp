#include "Loot.h"
#include <GL/glew.h>
#include <iostream>

unsigned int Loot::lootVAO = 0;
unsigned int Loot::lootVBO = 0;
unsigned int Loot::lootEBO = 0;

void Loot::InitGL()
{
    float vertices[] = {
        -0.5f, -0.5f,  0.0f, 0.0f,
         0.5f, -0.5f,  1.0f, 0.0f,
         0.5f,  0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.0f, 1.0f
    };

    unsigned int indices[] = { 0, 1, 2, 2, 3, 0 };

    glGenVertexArrays(1, &lootVAO);
    glGenBuffers(1, &lootVBO);
    glGenBuffers(1, &lootEBO);

    glBindVertexArray(lootVAO);

    glBindBuffer(GL_ARRAY_BUFFER, lootVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, lootEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void Loot::draw(unsigned int shader) const
{
    glUseProgram(shader);

    GLint locX = glGetUniformLocation(shader, "uX");
    GLint locY = glGetUniformLocation(shader, "uY");
    GLint locS = glGetUniformLocation(shader, "uS");
    GLint locTilt = glGetUniformLocation(shader, "uTilt");

    glUniform1f(locX, xPos);
    glUniform1f(locY, yPos);
    glUniform2f(locS, getSize(), getSize());
    glUniform1f(locTilt, tilt);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture); 
    glUniform1i(glGetUniformLocation(shader, "uTexture"), 0);

    glBindVertexArray(lootVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}
