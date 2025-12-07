#pragma once

class Bubble {
public:
    static unsigned int BubbleVAO;
    static unsigned int BubbleVBO;
    static unsigned int BubbleEBO;
    static unsigned int BubbleTexture;
    static unsigned int BubbleShader;

    Bubble();
    Bubble(float x, float y, float speed);

    float getX() const;
    float getY() const;
    float getSpeed() const;
    bool getPopped() const;

    void setX(float xSet);
    void setY(float ySet);
    void setSpeed(float speedSet);
    void setPopped(bool poppedSet);

    void setShader(unsigned int shader);
    static void InitGL(unsigned int bubbleTexture, unsigned int bubbleShader);
    void draw(int windowW, int windowH) const;

    void grow();
    void pop();
    void unpop();

private:
    float x, y, speed;
    float size;
    bool popped;
};
