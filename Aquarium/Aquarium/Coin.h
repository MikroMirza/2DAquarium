#pragma once
#include "Loot.h"

class Coin : public Loot {
private:
    float transparency;
public:
    Coin(float x, float y, unsigned int tex);

    void draw(unsigned int shader) const override;
};
