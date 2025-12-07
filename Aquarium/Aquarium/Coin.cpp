#include "Coin.h"
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cmath>

Coin::Coin(float x, float y, unsigned int tex) : Loot(x, y, 0.05f, 0.0f, tex) {}


void Coin::draw(unsigned int shader) const {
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
