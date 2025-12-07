#pragma once
#include <GL/glew.h>

class Loot {
protected:
    float xPos, yPos;
    float size, tilt;
    unsigned int texture;

    static unsigned int lootVAO;
    static unsigned int lootVBO;
    static unsigned int lootEBO;

public:
    Loot() : xPos(0), yPos(0), size(0.05f), tilt(0), texture(0) {}
    Loot(float x, float y, float s, float t, unsigned int tex = 0)
        : xPos(x), yPos(y), size(s), tilt(t), texture(tex) {
    }

    virtual ~Loot() = default;

    void setTexture(unsigned int tex) { texture = tex; }
    unsigned int getTexture() const { return texture; }

    float getX() const { return xPos; }
    float getY() const { return yPos; }
    float getSize() const { return size; }
    float getTilt() const { return tilt; }
    void setX(float x) { xPos = x; }
    void setY(float y) { yPos = y; }
    void setSize(float s) { size = s; }
    void setTilt(float t) { tilt = t; }

    virtual void update(float dt) {}
    virtual void draw(unsigned int shader) const;

    static void InitGL(); 
};
