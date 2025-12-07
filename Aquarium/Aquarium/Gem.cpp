#include "Gem.h"
#include <GL/glew.h>

Gem::Gem() : Loot(0.0f, 0.0f, 0.12f, 0.0f) {}
Gem::Gem(float x, float y, unsigned int tex, float s) : Loot(x, y, s, 0.0f, tex) {}

void Gem::draw(unsigned int shader) const {
    glUseProgram(shader);

    GLint locX = glGetUniformLocation(shader, "uX");
    GLint locY = glGetUniformLocation(shader, "uY");
    GLint locS = glGetUniformLocation(shader, "uS");
    GLint locTilt = glGetUniformLocation(shader, "uTilt");

    glUniform1f(locX, getX());
    glUniform1f(locY, getY());
    glUniform2f(locS, getSize(), getSize());
    glUniform1f(locTilt, getTilt());

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, getTexture());
    glUniform1i(glGetUniformLocation(shader, "uTexture"), 0);

    glBindVertexArray(lootVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

