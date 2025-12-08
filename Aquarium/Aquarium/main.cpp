#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <filesystem>

#include <iostream>
#include "Util.h"
#include <random>
#include "Food.h"
#include <vector>
#include "Direction.h"
#include "fish.h"
#include "bubble.h"
#include "Chest.h"
#include "seaweed.h"
#include "Quad.h"
unsigned int borderVAO = 0, borderVBO = 0,borderEBO = 0;
float vertsSand[] = {
    -1.0f, -1.0f, 0.0f, 0.0f,
     1.0f, -1.0f, 1.0f, 0.0f,
     1.0f, -0.2f, 1.0f, 1.0f,
    -1.0f, -0.2f, 0.0f, 1.0f
};
float vertsBackground[] = {
    -1.0f, -0.6f, 0.0f, 0.0f,
     1.0f, -0.6f, 1.0f, 0.0f,
     1.0f, 1.0f, 1.0f, 1.0f,
    -1.0f, 1.0f, 0.0f, 1.0f
};
float vertsName[] = {
    0.6f, 0.80f, 0.0f, 0.0f,
    0.9f, 0.80f, 1.0f, 0.0f,
    0.9f, 0.95f, 1.0f, 1.0f,
    0.6f, 0.95f, 0.0f, 1.0f
};


const double targetFPS = 75.0;
const double targetFrameTime = 1.0 / targetFPS;
int indices[] = { 0,1,2, 2,3,0 };
const char* pathSand = "res/sand.png";
const char* pathBackground = "res/background.jpg";
const char* pathName = "res/ime.png";
unsigned int quadVAO = 0, quadVBO = 0, quadEBO = 0, quadTexture = 0, quadShader = 0;
unsigned int algeTexture = 0, algeShader = 0;
unsigned int clownfishVAO = 0, clownfishVBO = 0, clownfishShader = 0, clownfishEBO = 0;
unsigned int goldfishVAO = 0, goldfishVBO = 0, goldfishShader = 0, goldfishEBO = 0;
unsigned int bubbleTexture;
unsigned int bubbleShader;
unsigned int sandShader;
std::vector<Bubble> bubbles;
unsigned int nameShader;
Fish clownfish;
Fish goldfish;
float borderLeft, borderRight, borderTop, borderBottom;
float clownX = -0.5f, clownY = 0.0f, clownS = 0.0f;
float goldX = 0.5f, goldY = 0.0f, goldS = 0.0f;
std::vector<Food> foods;

std::vector<Seaweed> seaweeds;

Chest chest;
unsigned int chestClosedTex = 0;
unsigned int chestOpenedTex = 0;
unsigned int chestShader = 0;
bool chestOpen = false;

unsigned int coinTex = 0;
unsigned int gemTex = 0;
unsigned int lootShader = 0;

float getRandomValue(float min, float max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(min, max);
    return dist(gen);
}

float getRandomValueSeaweed(float min, float max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    while (true) {
        std::uniform_real_distribution<float> dist(min, max);
        if ((dist(gen) >= -0.2 && dist(gen) <= -0.2) || (dist(gen)<=-0.9 || dist(gen)>=0.9)) continue;
        return dist(gen);
    }
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}


void move_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    float speed = 0.01f;

    if (key == GLFW_KEY_A) goldfish.moveLeft(speed);
    if (key == GLFW_KEY_D) goldfish.moveRight(speed);
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) goldfish.moveUp(speed);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) goldfish.moveDown(speed);

    if (key == GLFW_KEY_LEFT) clownfish.moveLeft(speed);
    if (key == GLFW_KEY_RIGHT) clownfish.moveRight(speed);
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) clownfish.moveUp(speed);
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) clownfish.moveDown(speed);

    if (key == GLFW_KEY_ESCAPE)glfwSetWindowShouldClose(window, true);

    if (key == GLFW_KEY_Z) {
        int fw, fh;
        glfwGetFramebufferSize(window, &fw, &fh);
        clownfish.blowBubble(0.01f, fw, fh);
    }
    if (key == GLFW_KEY_K) {
        int fw, fh;
        glfwGetFramebufferSize(window, &fw, &fh);
        goldfish.blowBubble(0.01f, fw, fh);
    }

    if (key == GLFW_KEY_C && action == GLFW_PRESS) {
        chestOpen = !chestOpen;
        chest.setTexture(chestOpen ? chestOpenedTex : chestClosedTex);
    }


    if (key == GLFW_KEY_ENTER && (action == GLFW_PRESS || action == GLFW_REPEAT)) {
        float random = getRandomValue(borderLeft, borderRight);
        float y = 1.0f;
        float speed = 0.002f;
        Food f(random, y, speed);
        foods.push_back(f);
    }

    float buffer = 0.05f;

    clownX = std::max(borderLeft + clownS + buffer/2, std::min(borderRight - clownS - buffer/2, clownX));
    clownY = std::max(borderBottom + clownS + buffer, std::min(borderTop - clownS - buffer, clownY));

    goldX = std::max(borderLeft + goldS + buffer/2, std::min(borderRight - goldS - buffer/2, goldX));
    goldY = std::max(borderBottom + goldS + buffer, std::min(borderTop - goldS - buffer, goldY));

    clownfish.setX(std::max(borderLeft + clownS + buffer / 2, std::min(borderRight - clownS - buffer / 2,clownfish.getX())));
    clownfish.setY(std::max(borderBottom + clownS + buffer,std::min(borderTop - clownS - buffer,clownfish.getY())));

    goldfish.setX(std::max(borderLeft + goldS + buffer / 2,std::min(borderRight - goldS - buffer / 2,goldfish.getX())));
    goldfish.setY(std::max(borderBottom + goldS + buffer,std::min(borderTop - goldS - buffer,goldfish.getY())));
}

void drawBorder(unsigned int shader,
    float x1, float y1,
    float x2, float y2)
{
    float verts[] = {
        x1, y1,
        x2, y1,
        x2, y2,
        x1, y2
    };

    glBindBuffer(GL_ARRAY_BUFFER, borderVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(verts), verts);

    glUseProgram(shader);
    glUniform4f(glGetUniformLocation(shader, "uColor"), 0, 0, 0, 1);

    glBindVertexArray(borderVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}


void initBorderQuad() {
    float verts[] = { 0,0, 1,0, 1,1, 0,1 };
    unsigned int idx[] = { 0,1,2, 2,3,0 };

    glGenVertexArrays(1, &borderVAO);
    glBindVertexArray(borderVAO);

    glGenBuffers(1, &borderVBO);
    glBindBuffer(GL_ARRAY_BUFFER, borderVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_DYNAMIC_DRAW);

    glGenBuffers(1, &borderEBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, borderEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(idx), idx, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), 0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
}

void initQuad() {
    float vertices[] = {
        -1.0f, -1.0f,
         1.0f, -1.0f,
         1.0f,  1.0f,
        -1.0f,  1.0f
    };

    unsigned int indices[] = {
        0,1,2,
        2,3,0
    };

    glGenVertexArrays(1, &quadVAO);
    glBindVertexArray(quadVAO);

    glGenBuffers(1, &quadVBO);
    glBindBuffer(GL_ARRAY_BUFFER, quadVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);

    glGenBuffers(1, &quadEBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, quadEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
}


void drawQuad(unsigned int shader, float r, float g, float b, float a) {
    if (shader == 0) return;
    glUseProgram(shader);
    GLint loc = glGetUniformLocation(shader, "uColor");
    if (loc >= 0) glUniform4f(loc, r, g, b, a);

    glBindVertexArray(quadVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

int main() {
    if (!glfwInit()) {
        return -1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    int screenWidth = mode->width;
    int screenHeight = mode->height;

    int windowWidth = int(screenWidth * 1.0f);
    int windowHeight = int(screenHeight * 0.5f);

    GLFWwindow* window = glfwCreateWindow(windowWidth, windowHeight, "Aquarium", NULL, NULL);

    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    glfwSetWindowPos(window, screenWidth - windowWidth, screenHeight - windowHeight - 40);
    glfwSetWindowSizeLimits(window, windowWidth, windowHeight, GLFW_DONT_CARE, GLFW_DONT_CARE);

    GLFWcursor* cursor = loadImageToCursor("res/anchor 32x32.png");
    if (cursor)
        glfwSetCursor(window, cursor);


    glfwMakeContextCurrent(window);
    glfwSetKeyCallback(window, move_callback);

    GLenum glewStatus = glewInit();
    if (glewStatus != GLEW_OK) {
        return -1;
    }

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    unsigned int shader = createShader("color.vert", "color.frag");
    if (shader == 0) {
        return -1;
    }
    sandShader = createShader("quad.vert", "quad.frag");
    nameShader = createShader("quad.vert", "quad.frag");
    algeShader = createShader("alge.vert", "alge.frag");
    clownfishShader = createShader("fish.vert", "fish.frag");
    goldfishShader = createShader("fish.vert", "fish.frag");
    unsigned int backgroundShader = createShader("quad.vert", "quad.frag");
    Quad background = Quad(backgroundShader);
    Quad sand = Quad(sandShader);
    Quad name = Quad(nameShader);
    background.initQuad(vertsBackground, 16, indices, 6, pathBackground);
    sand.initQuad(vertsSand, 16, indices, 6, pathSand);
    name.initQuad(vertsName, 16, indices, 6, pathName);
    initQuad();
    initBorderQuad();
    Seaweed::InitGL();
    Food::InitGL();
    unsigned int goldfishTexture = loadImageToTexture("res/goldfish.png");
    unsigned int  clownfishTexture = loadImageToTexture("res/clownfish.png");
    bubbleTexture = loadImageToTexture("res/bubble.png");
    bubbleShader = createShader("bubble.vert", "bubble.frag");

    chestClosedTex = loadImageToTexture("res/chest_closed.png");
    chestOpenedTex = loadImageToTexture("res/chest_open.png");
    chestShader = createShader("chest.vert", "chest.frag");
    chest = Chest(0.0f, -0.5f, 150.0f, chestClosedTex, chestShader);

    coinTex = loadImageToTexture("res/coin.png");
    gemTex = loadImageToTexture("res/gem.png");
    lootShader = createShader("loot.vert", "loot.frag");
    Loot::InitGL();
    algeTexture = loadImageToTexture("res/seaweed.png");

    Seaweed::SetTexture(loadImageToTexture("res/seaweed.png"));
    Seaweed::InitGL();
    int w = windowWidth;
    int h = windowHeight;
    float borderThicknessX = 10.0f / float(w) * 2.0f;
    float borderThicknessY = 10.0f / float(h) * 2.0f;
    borderLeft = -1.0f + borderThicknessX;
    borderRight = 1.0f - borderThicknessX;
    borderBottom = -1.0f + borderThicknessY;
    borderTop = 1.0f;

    const float sandTopY = -1.0f + 0.8f;
    const float sandBottomY = -1.0f;

    seaweeds.push_back(Seaweed(getRandomValueSeaweed(borderLeft, borderRight),getRandomValue(sandBottomY + 0.05f, sandTopY - 0.5f),0.3f));
    seaweeds.push_back(Seaweed(getRandomValueSeaweed(borderLeft, borderRight),getRandomValue(sandBottomY + 0.05f, sandTopY - 0.5f),0.5f));
    Bubble::InitGL(bubbleTexture, bubbleShader);

    glfwGetFramebufferSize(window, &w, &h);
    chest.fillChest(coinTex, gemTex);

    clownfish = Fish(0.5f, 0.0f, clownfishTexture, clownfishShader);
    goldfish = Fish(-0.5f, 0.0f, goldfishTexture, goldfishShader);

    while (!glfwWindowShouldClose(window)) {
        double frameStart = glfwGetTime();
        glClear(GL_COLOR_BUFFER_BIT);

        sand.draw();
        background.draw();
        name.draw();
        for (auto& s : seaweeds) {
            s.draw(algeShader);
        }
        chest.draw(w, h);
        
        if (chestOpen) {
            for (auto& c : chest.getCoins()) {
                c.draw(lootShader);
            }
            chest.getGem().draw(lootShader);
        }

        drawQuad(shader, 1.0f, 1.0f, 1.0f, 0.2f);

        clownfish.draw(w, h);
        goldfish.draw(w, h);
        clownfish.blowBubbles(w,h);
        goldfish.blowBubbles(w,h);
        for (auto it = foods.begin(); it != foods.end(); ) {
            it->setY(it->getY() - it->getSpeed());
            float halfSize = 0.05f;
            float bottom = it->getY() - halfSize;

            if (bottom <= it->getMinY()) {
                it->setY(it->getMinY() + halfSize);
                it->draw(clownfishShader);
                
                clownfish.CheckMouthCollision(*it, w, h);
                goldfish.CheckMouthCollision(*it, w, h);


                if (it->getEaten()) {
                    it = foods.erase(it);
                    continue;
                }
                ++it;
                continue;
            }

            else if (it->getEaten()) {
                it = foods.erase(it);
            }
            else {
                it->draw(clownfishShader);
                clownfish.CheckMouthCollision(*it, w, h);
                goldfish.CheckMouthCollision(*it, w, h);
                ++it;
            }
        }


        float borderThicknessX = 10.0f / float(w) * 2.0f;
        float borderThicknessY = 10.0f / float(h) * 2.0f;
        borderLeft = -1.0f + borderThicknessX;
        borderRight = 1.0f - borderThicknessX;
        borderBottom = -1.0f + borderThicknessY;
        borderTop = 1.0f;

        drawBorder(shader, -1.0f, -1.0f, borderLeft, 1.0f);
        drawBorder(shader, borderRight, -1.0f, 1.0f, 1.0f);
        drawBorder(shader, -1.0f, -1.0f, 1.0f, borderBottom);

        glfwSwapBuffers(window);
        glfwPollEvents();
        double frameEnd = glfwGetTime();
        double frameDuration = frameEnd - frameStart;

        if (frameDuration < targetFrameTime) {
            glfwWaitEventsTimeout(targetFrameTime - frameDuration);
        }
    }

    glDeleteProgram(shader);
    glDeleteBuffers(1, &quadVBO);
    glDeleteBuffers(1, &quadEBO);
    glDeleteVertexArrays(1, &quadVAO);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
