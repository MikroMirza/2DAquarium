#pragma once
#include <GL/glew.h>
#include "Direction.h"
#include "Food.h"
#include <vector>
#include "bubble.h"
class Fish {
private:
    float x, y;
    float size;
    Direction facing;
    unsigned int VAO, VBO, EBO;
    unsigned int texture;
    unsigned int shader;
    std::vector<Bubble> bubbles;
public:
    Fish();
    Fish(float startX, float startY, unsigned int texture, unsigned int shader);

    void move(float dx, float dy);
    void moveLeft(float speed);
    void moveRight(float speed);
    void moveUp(float speed);
    void moveDown(float speed);

    void CheckMouthCollision(Food& food, int WindowW, int WindowH);
    void grow();
    void blowBubble(float speed, int windowW, int windowH);
    void blowBubbles(int width, int height);

    void draw(int windowW, int windowH);

    Direction getFacing() const { return facing; }
    float getX() const { return x; }
    float getY() const { return y; }
    float getSize() const { return size; }
    std::vector<Bubble> getBubbles() const { return bubbles; }

    void setBubbles(std::vector<Bubble> newBubbles) { bubbles = newBubbles; }
    void setX(float newX) { x = newX; }
    void setY(float newY) { y = newY; }
    void setFacing(Direction dir) { facing = dir; }

};
