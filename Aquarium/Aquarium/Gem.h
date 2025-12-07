#pragma once
#include "Loot.h"

class Gem : public Loot {
public:
    Gem();
    Gem(float x, float y, unsigned int tex, float s = 0.05f);

    void draw(unsigned int shader) const override;
};
