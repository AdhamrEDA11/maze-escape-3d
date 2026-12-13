#pragma once

void initCamera();

// mouse movement turns the view
void handleMouse(int x, int y);

// places the camera at the player's eyes
void applyCamera();

float getYaw();
float getPitch();
