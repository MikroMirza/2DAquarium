#pragma once

class Seaweed {
private:
	float x, y, size;
    static unsigned int seaweedTexture;

    static unsigned int seaweedVAO;
    static unsigned int seaweedVBO;
    static unsigned int seaweedEBO;
public:
    Seaweed();
    Seaweed(float setX, float setY, float size);

    float getX() { return x; }
    float getY() { return y; }
    float getSize() { return size; }

    void setX(float setX) { x = setX; }
    void setY(float setY) { y = setY; }
    void setSize(float setSize) { size = setSize; }
    static void SetTexture(unsigned int tex) { seaweedTexture = tex; }

    void draw(unsigned int shader) const;
    static void InitGL();
};