#include "Fish.h"
#include "Util.h"
#include <GL/glew.h>
#include "Food.h"
#include <cstdlib>

Fish::Fish() : x(0), y(0), size(0.2f), facing(RIGHT), VAO(0), VBO(0), EBO(0), texture(0), shader(0) {}

Fish::Fish(float startX, float startY, unsigned int tex, unsigned int shdr)
    : x(startX), y(startY), size(64.0f), facing(RIGHT), texture(tex), shader(shdr)
{
    for (int i = 0; i < 3; ++i) {
        bubbles.push_back(Bubble());
    }

    float fishVerts[] = {
        -0.5f, -0.5f, 0.0f, 0.0f,
         0.5f, -0.5f, 1.0f, 0.0f,
         0.5f,  0.5f, 1.0f, 1.0f,
        -0.5f,  0.5f, 0.0f, 1.0f
    };

    unsigned int fishIndices[] = { 0,1,2, 2,3,0 };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(fishVerts), fishVerts, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(fishIndices), fishIndices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}


void Fish::move(float dx, float dy) {
    x += dx;
    y += dy;
}
void Fish::moveLeft(float speed) { x -= speed; if(facing != LEFT) facing = LEFT; }
void Fish::moveRight(float speed) { x += speed; if(facing != RIGHT) facing=RIGHT; }
void Fish::moveUp(float speed) { y += speed; }
void Fish::moveDown(float speed) { y -= speed; }

void Fish::draw(int windowW, int windowH) {
    glUseProgram(shader);

    float scaleX = (size / windowW) * 2.0f;
    float scaleY = (size / windowH) * 2.0f;

    if (facing == RIGHT) scaleX = -scaleX;

    GLint locX = glGetUniformLocation(shader, "uX");
    GLint locY = glGetUniformLocation(shader, "uY");
    GLint locS = glGetUniformLocation(shader, "uS");

    if (locX >= 0) glUniform1f(locX, x);
    if (locY >= 0) glUniform1f(locY, y);
    if (locS >= 0) glUniform2f(locS, scaleX, scaleY);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);
    glUniform1i(glGetUniformLocation(shader, "uTexture"), 0);

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

void Fish::CheckMouthCollision(Food& food, int WindowW, int WindowH) {
    float width = size;
    float height = size;
    float mouthSize = 20.0f;

    float FoodX = (food.getX() + 1.0f) * WindowW / 2.0f;
    float FoodY = (food.getY() + 1.0f) * WindowH / 2.0f;

    float FishX = (x + 1.0f) * WindowW / 2.0f;
    float FishY = (y + 1.0f) * WindowH / 2.0f;

    float fishLeft = FishX - width * 0.5f;
    float fishRight = FishX + width * 0.5f;
    float fishTop = FishY + height * 0.5f;
    float fishBottom = FishY - height * 0.5f;

    float mouthLeft, mouthRight;

    if (facing == RIGHT) {
        mouthLeft = fishRight;
        mouthRight = fishRight + mouthSize;
    }
    else {
        mouthRight = fishLeft;
        mouthLeft = fishLeft - mouthSize;
    }

    if (FoodX >= mouthLeft && FoodX <= mouthRight &&
        FoodY >= fishBottom && FoodY <= fishTop)
    {
        grow();
        food.setEaten(true);
    }
}


void Fish::grow() {
    for (auto& bubble : bubbles) {
        bubble.grow();
    }
    size *= 1.01f;
    /*if (size < 100.0f) {
        size *= 1.01f;
    }
    else {
        size *= 1.01f;
    }*/    
}

void Fish::blowBubble(float speed, int windowW, int windowH) {
    float halfWidthNDC = (size / float(windowW)) * 2.0f * 0.5f;
    float halfHeightNDC = (size / float(windowH)) * 2.0f * 0.5f;

    float mouthOffsetX = halfWidthNDC * 0.9f;
    float mouthOffsetY = halfHeightNDC * 0.3f;

    float mouthX = x + (facing == RIGHT ? mouthOffsetX : -mouthOffsetX);
    float mouthY = y + mouthOffsetY;

    for (auto& bubble : bubbles) {
        if (!bubble.getPopped()) break;
        bubble.setX(mouthX + ((rand() % 100) / 5000.0f - 0.01f));
        bubble.setY(mouthY);
        bubble.setSpeed(speed * (0.8f + (rand() % 40) / 100.0f));
        bubble.unpop();
    }
}



void Fish::blowBubbles(int windowW, int windowH) {
    for (auto& bubble : bubbles) {
        if (!bubble.getPopped()) {
            bubble.setY(bubble.getY() + bubble.getSpeed());
            bubble.draw(windowW, windowH);

            if (bubble.getY() > 1.0f) { 
                bubble.pop();
            }
        }
    }
}
