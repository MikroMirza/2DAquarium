#include "Chest.h"
#include <algorithm>
#include <random>
#include <GL/glew.h>


static float frand(float a, float b) {
	return a + static_cast<float>(rand()) / RAND_MAX * (b - a);
}

Chest::Chest()
	: xPos(0.0f), yPos(0.0f), size(0.3f),
	holeX(0.0f), holeY(0.0f), holeWidth(0.0f), holeHeight(0.0f),
	numberOfCoins(0), VAO(0), VBO(0), EBO(0),
	texture(0), shader(0),
	gem()
{
	coins.clear();
	calculateHoleRegion();
}

Chest::Chest(float x, float y, float size, unsigned int tex, unsigned int shdr)
	:xPos(x), yPos(y), size(size), texture(tex), shader(shdr)
{
	calculateHoleRegion();

	float vertices[] = {
		-0.5f, -0.5f, 0.0f,0.0f,
		0.5f, -0.5f, 1.0f, 0.0f,
		0.5f,0.5f, 1.0f, 1.0f,
		-0.5f, 0.5f, 0.0f, 1.0f
	};

	unsigned int indices[] = { 0,1,2,2,3,0 };
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
	
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
	glEnableVertexAttribArray(1);

	glBindVertexArray(0);
}

void Chest::fillChest(unsigned int coinTex, unsigned int gemTex) {
	coins.clear();
	for (int i = 0; i < 20; i++) {
		float rX = frand(-0.03f, 0.03f) + xPos;
		float rY = frand(-0.01f, 0.01f) + yPos;
		Coin c(rX, rY, coinTex);
		c.setSize(c.getSize() * frand(0.6f, 1.0f));
		coins.push_back(c);
	}
	gem = Gem(xPos, yPos + 0.015f, gemTex, 0.05f);
}

void Chest::draw(int winW, int winH)
{
	glUseProgram(shader);

	float scaleX = (size / winW) * 2.0f;
	float scaleY = (size / winH) * 2.0f;


	GLint locX = glGetUniformLocation(shader, "uX");
	GLint locY = glGetUniformLocation(shader, "uY");
	GLint locS = glGetUniformLocation(shader, "uS");

	glUniform1f(locX, xPos);
	glUniform1f(locY, yPos);
	glUniform2f(locS, scaleX, scaleY);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texture);
	glUniform1i(glGetUniformLocation(shader, "uTexture"), 0);

	glBindVertexArray(VAO);
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

}


void Chest::calculateHoleRegion()
{
	holeX = xPos;
	holeY = yPos - size * 0.15f;

	holeWidth = size * 0.8f;
	holeHeight = size * 0.35f;
}