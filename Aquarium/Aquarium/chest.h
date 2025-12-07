#pragma once
#include <vector>
#include "Gem.h"
#include "Coin.h"

class Chest {
private:
	float xPos, yPos, size;
	float holeX, holeY, holeWidth, holeHeight;
	int numberOfCoins;
	unsigned int VAO, VBO, EBO;
	unsigned int texture;
	unsigned int shader;
	std::vector<Coin> coins;
	Gem gem;
	void calculateHoleRegion();

public:
	Chest();
	Chest(float x, float y, float size, unsigned int tex, unsigned int shdr);

	float getX() { return xPos; }
	float getY() { return yPos; }
	float getSize() { return size; }
	float getHoleX() { return holeX; }
	float getHoleY() { return holeY; }
	float getHoleWidth() { return holeWidth; }
	float getHoleHeight() { return holeHeight; }
	int getNumberCoins() { return numberOfCoins; }
	std::vector<Coin> getCoins() { return coins; }
	Gem getGem() { return gem; }

	void setX(float x) { xPos = x; }
	void setY(float y) { yPos = y; }
	void setSize(float setSize) { size = setSize; }
	void setHoleX(float setHoleX) { holeX = setHoleX; }
	void setHoleY(float setHoleY) { holeY = setHoleY; }
	void setHoleWidth(float setHoleWidth) { holeWidth = setHoleWidth; }
	void setHoleHeight(float setHoleHeight) { holeHeight = setHoleHeight; }
	void setNumberCoins(int setNumberOfCoins) { numberOfCoins = setNumberOfCoins; }
	void setCoins(std::vector<Coin> setCoins) { coins = setCoins; }
	void setGem(Gem setGem) { gem = setGem; }
	void setTexture(unsigned int setTexture) { texture = setTexture; }

	void draw(int winW, int winH);
	void fillChest(unsigned int coinTex, unsigned int gemTex);
};