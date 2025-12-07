#pragma once

class Food {
private:
    float x, y, speed;
    bool eaten;
    float minY;

    static unsigned int foodVAO;
    static unsigned int foodVBO;
    static unsigned int foodEBO;
    static unsigned int foodTexture;
public:
    Food();
    Food(float x, float y, float speed);

    float getX() const;
    float getY() const;
    float getMinY() const;
    float getSpeed() const;
    bool getEaten() const;

    void setX(float xSet);
    void setY(float ySet);
    void setMinY(float yMinSet);
    void setSpeed(float speedSet);
    void setEaten(bool eatenSet);

    void draw(unsigned int shader) const;
    static void InitGL();
    
};
