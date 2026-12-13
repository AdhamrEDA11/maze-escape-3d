#include "Player.h"
#include "Collision.h"
#include "Camera.h"

#include <GL/glut.h>
#include <math.h>
#include <cstdlib>

float playerX = 0.0f;
float playerZ = 0.0f;

static bool keyW = false;
static bool keyS = false;
static bool keyA = false;
static bool keyD = false;

void initPlayer() {
    playerX = gridToWorldX(PLAYER_START.col);
    playerZ = gridToWorldZ(PLAYER_START.row);

    keyW = false;
    keyS = false;
    keyA = false;
    keyD = false;
}

void handleKeyboard(unsigned char key, int x, int y) {
    (void)x;
    (void)y;

    if (key == 27)          // ESC
        exit(0);

    if (key == 'w' || key == 'W') keyW = true;
    if (key == 's' || key == 'S') keyS = true;
    if (key == 'a' || key == 'A') keyA = true;
    if (key == 'd' || key == 'D') keyD = true;
}

void handleKeyUp(unsigned char key, int x, int y) {
    (void)x;
    (void)y;

    if (key == 'w' || key == 'W') keyW = false;
    if (key == 's' || key == 'S') keyS = false;
    if (key == 'a' || key == 'A') keyA = false;
    if (key == 'd' || key == 'D') keyD = false;
}

void updatePlayer(float deltaTime) {
    float forward = 0.0f;
    float strafe = 0.0f;

    if (keyW) forward += 1.0f;
    if (keyS) forward -= 1.0f;
    if (keyD) strafe += 1.0f;
    if (keyA) strafe -= 1.0f;

    if (forward == 0.0f && strafe == 0.0f)
        return;

    // diagonal movement must not be faster than straight movement
    float length = sqrtf(forward * forward + strafe * strafe);
    forward /= length;
    strafe /= length;

    float yaw = getYaw() * 3.14159265f / 180.0f;
    float forwardX = sinf(yaw);
    float forwardZ = -cosf(yaw);
    float rightX = cosf(yaw);
    float rightZ = sinf(yaw);

    float stepX = (forwardX * forward + rightX * strafe) * PLAYER_SPEED * deltaTime;
    float stepZ = (forwardZ * forward + rightZ * strafe) * PLAYER_SPEED * deltaTime;

    // one axis at a time, so the player slides along a wall instead of sticking
    if (!checkWallCollision(playerX + stepX, playerZ))
        playerX += stepX;

    if (!checkWallCollision(playerX, playerZ + stepZ))
        playerZ += stepZ;
}
