#include "Food.h"
#include <GL/glew.h>
#include <random>

unsigned int Food::foodVAO = 0;
unsigned int Food::foodVBO = 0;
unsigned int Food::foodEBO = 0;
unsigned int Food::foodTexture = 0;

Food::Food() : x(0.5f), y(1.0f), speed(0.002f), eaten(false), minY(-0.95f) {}
Food::Food(float x, float y, float speed) : x(x), y(y), speed(speed), eaten(false) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(-0.95f, -0.8f);
    minY =dist(gen);
}

float Food::getX() const { return x; }
float Food::getY() const { return y; }
float Food::getSpeed() const { return speed; }
bool Food::getEaten() const { return eaten; }

void Food::setX(float xSet) { x = xSet; }
void Food::setY(float ySet) { y = ySet; }
void Food::setSpeed(float speedSet) { speed = speedSet; }
void Food::setEaten(bool eatenSet) { eaten = eatenSet; }
float Food::getMinY() const {return minY;}

void Food::setMinY(float yMinSet) {minY = yMinSet;}

void Food::InitGL() {
    unsigned char foodPixel[] = {
        174,87,0,255,
        174,87,0,255,
        174,87,0,255,
        200,120,30,255
    };
    glGenTextures(1, &foodTexture);
    glBindTexture(GL_TEXTURE_2D, foodTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 2, 2, 0, GL_RGBA, GL_UNSIGNED_BYTE, foodPixel);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    float size = 0.08f;
    float verts[] = {
        -size, -size,  0.0f, 0.0f,
         size, -size,  1.0f, 0.0f,
         size,  size,  1.0f, 1.0f,
        -size,  size,  0.0f, 1.0f
    };
    unsigned int inds[] = { 0,1,2, 2,3,0 };

    glGenVertexArrays(1, &foodVAO);
    glGenBuffers(1, &foodVBO);
    glGenBuffers(1, &foodEBO);

    glBindVertexArray(foodVAO);
    glBindBuffer(GL_ARRAY_BUFFER, foodVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, foodEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(inds), inds, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);
}

void Food::draw(unsigned int shader) const {
    glUseProgram(shader);

    GLint locX = glGetUniformLocation(shader, "uX");
    GLint locY = glGetUniformLocation(shader, "uY");
    GLint locS = glGetUniformLocation(shader, "uS");

    if (locX >= 0) glUniform1f(locX, x);
    if (locY >= 0) glUniform1f(locY, y);
    if (locS >= 0) glUniform2f(locS, 0.05f, 0.05f);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, foodTexture);
    glUniform1i(glGetUniformLocation(shader, "uTexture"), 0);

    glBindVertexArray(foodVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}
