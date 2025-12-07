#include "Bubble.h"
#include <GL/glew.h>
#include "util.h"
unsigned int Bubble::BubbleVAO = 0;
unsigned int Bubble::BubbleVBO = 0;
unsigned int Bubble::BubbleEBO = 0;
unsigned int Bubble::BubbleTexture = 0;
unsigned int Bubble::BubbleShader = 0;

Bubble::Bubble() : x(0.5f), y(1.0f), speed(0.002f), size(16.0f), popped(true) {}
Bubble::Bubble(float x, float y, float speed) : x(x), y(y), speed(speed), size(16.0f), popped(true){}

float Bubble::getX() const { return x; }
float Bubble::getY() const { return y; }
float Bubble::getSpeed() const { return speed; }
bool Bubble::getPopped() const { return popped; }

void Bubble::setX(float xSet) { x = xSet; }
void Bubble::setY(float ySet) { y = ySet; }
void Bubble::setSpeed(float speedSet) { speed = speedSet; }
void Bubble::setPopped(bool poppedSet) { popped = poppedSet;  }

void Bubble::setShader(unsigned int shader)
{
    BubbleShader = shader;
}

void Bubble::InitGL(unsigned int bubbleTexture, unsigned int bubbleShader) {
    BubbleTexture = bubbleTexture;
    BubbleShader = bubbleShader;

    float quadHalfNDC = 0.08f;
    float verts[] = {
        -0.5f, -0.5f,  0.0f, 0.0f,
         0.5f, -0.5f,  1.0f, 0.0f,
         0.5f,  0.5f,  1.0f, 1.0f,
        -0.5f,  0.5f,  0.0f, 1.0f
    };

    unsigned int inds[] = { 0,1,2, 2,3,0 };

    glGenVertexArrays(1, &BubbleVAO);
    glGenBuffers(1, &BubbleVBO);
    glGenBuffers(1, &BubbleEBO);

    glBindVertexArray(BubbleVAO);
    glBindBuffer(GL_ARRAY_BUFFER, BubbleVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, BubbleEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(inds), inds, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void Bubble::draw(int windowW, int windowH) const {
    glUseProgram(BubbleShader);

    GLint locPos = glGetUniformLocation(BubbleShader, "uPos");
    if (locPos >= 0) glUniform2f(locPos, x, y);

    GLint locS = glGetUniformLocation(BubbleShader, "uS");
    if (locS >= 0) {
        float scaleX = (size / float(windowW)) * 2.0f;
        float scaleY = (size / float(windowH)) * 2.0f;
        glUniform2f(locS, scaleX, scaleY);
    }

    GLint locTex = glGetUniformLocation(BubbleShader, "uTexture");
    if (locTex >= 0) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, BubbleTexture);
        glUniform1i(locTex, 0);
    }

    glBindVertexArray(BubbleVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Bubble::grow()
{
    if (size < 25.0f) {
        size *= 1.1f;
    }
    else {
        size *= 1.01f;
    }

}

void Bubble::pop() {
    setPopped(true);
}
void Bubble::unpop() {
    setPopped(false);
}
