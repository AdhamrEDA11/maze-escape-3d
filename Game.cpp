#include "Game.h"
#include "Maze.h"
#include "Player.h"
#include "Camera.h"
#include "Collision.h"
#include "Animation.h"
#include "Texture.h"
#include "Lighting.h"

#include <GL/glut.h>
#include <cstdio>

GameState gameState = GameState::PLAYING;

// one line of text, starting at (x, y)
static void drawText(void* font, float x, float y, const char* text) {
    glRasterPos2f(x, y);

    for (const char* c = text; *c != '\0'; c++)
        glutBitmapCharacter(font, *c);
}

// one line of text, centred on the window
static void drawTextCentered(void* font, float y, const char* text) {
    int width = glutBitmapLength(font, (const unsigned char*)text);

    drawText(font, WINDOW_WIDTH / 2.0f - width / 2.0f, y, text);
}

void initializeGame() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_2D);
    glShadeModel(GL_SMOOTH);
    glClearColor(0.04f, 0.04f, 0.06f, 1.0f);

    loadTextures();
    setupLighting();

    initCoins();
    resetAnimation();
    initPlayer();
    initCamera();

    gameState = GameState::PLAYING;
}

bool checkWinCondition() {
    return checkExitCollision(playerX, playerZ);
}

void updateGame(float deltaTime) {
    if (gameState == GameState::WON)
        return;

    updatePlayer(deltaTime);
    updateCoinAnimation(deltaTime);
    updateDoorAnimation(deltaTime);

    checkCoinCollision(playerX, playerZ);

    if (checkWinCondition()) {
        gameState = GameState::WON;
        printf("You win: all %d coins collected and the exit reached\n", COIN_COUNT);
    }
}

void renderGame() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    applyCamera();

    drawLights();
    drawMaze();

    drawGameUI();

    glutSwapBuffers();
}

void displayWinScreen() {
    const char* title = "YOU WIN";
    const char* line = "All 5 coins collected. The exit is open.";

    glColor3f(1.0f, 0.85f, 0.3f);
    drawTextCentered(GLUT_BITMAP_TIMES_ROMAN_24, WINDOW_HEIGHT / 2.0f + 20.0f, title);

    glColor3f(1.0f, 1.0f, 1.0f);
    drawTextCentered(GLUT_BITMAP_HELVETICA_18, WINDOW_HEIGHT / 2.0f - 20.0f, line);
}

void drawGameUI() {
    char counter[64];

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0, WINDOW_WIDTH, 0.0, WINDOW_HEIGHT);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    sprintf(counter, "COINS: %d / %d", getCollectedCoinCount(), COIN_COUNT);
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(GLUT_BITMAP_HELVETICA_18, 24.0f, WINDOW_HEIGHT - 40.0f, counter);

    if (gameState == GameState::WON)
        displayWinScreen();

    glEnable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
    glEnable(GL_DEPTH_TEST);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}
