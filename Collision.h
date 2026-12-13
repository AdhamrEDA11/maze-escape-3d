#pragma once

#include "Constants.h"

// ---------------- walls ----------------
bool checkWallCollision(float x, float z);

// ---------------- coins ----------------
extern const float COIN_RADIUS;

void initCoins();
int checkCoinCollision(float x, float z);
bool isCoinCollected(int index);
int getCollectedCoinCount();
void resetCoins();

// ---------------- exit door ----------------
bool isAtExit(float x, float z);
bool isDoorOpen();
bool checkExitCollision(float x, float z);
