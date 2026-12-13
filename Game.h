#pragma once

#include "Constants.h"

// the window decided in the project document
const int WINDOW_WIDTH = 1280;
const int WINDOW_HEIGHT = 720;

extern GameState gameState;

void initializeGame();
void updateGame(float deltaTime);
void renderGame();
void drawGameUI();
bool checkWinCondition();
void displayWinScreen();
