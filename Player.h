#pragma once

// the player walks on the floor, so only X and Z are needed
extern float playerX;
extern float playerZ;

void initPlayer();

// moves the player from the keys that are held down
void updatePlayer(float deltaTime);

void handleKeyboard(unsigned char key, int x, int y);
void handleKeyUp(unsigned char key, int x, int y);
