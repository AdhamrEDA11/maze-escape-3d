#include "Camera.h"
#include "Player.h"
#include "Constants.h"

#include <GL/glut.h>
#include <math.h>

static const float MOUSE_SPEED = 0.12f;
static const float MAX_PITCH = 80.0f;

static float yaw = 90.0f;      // 90 degrees looks along +X, the way out of the start cell
static float pitch = 0.0f;
static int centerX = 0;
static int centerY = 0;

void initCamera() {
    yaw = 90.0f;
    pitch = 0.0f;

    centerX = glutGet(GLUT_WINDOW_WIDTH) / 2;
    centerY = glutGet(GLUT_WINDOW_HEIGHT) / 2;

    glutWarpPointer(centerX, centerY);
}

void handleMouse(int x, int y) {
    int dx = x - centerX;
    int dy = y - centerY;

    if (dx == 0 && dy == 0)
        return;

    yaw += dx * MOUSE_SPEED;
    pitch -= dy * MOUSE_SPEED;

    if (pitch > MAX_PITCH) pitch = MAX_PITCH;
    if (pitch < -MAX_PITCH) pitch = -MAX_PITCH;
    if (yaw >= 360.0f) yaw -= 360.0f;
    if (yaw < 0.0f) yaw += 360.0f;

    // keep the mouse in the middle so it never reaches the window edge
    glutWarpPointer(centerX, centerY);
}

void applyCamera() {
    float yawRad = yaw * 3.14159265f / 180.0f;
    float pitchRad = pitch * 3.14159265f / 180.0f;

    float dirX = sinf(yawRad) * cosf(pitchRad);
    float dirY = sinf(pitchRad);
    float dirZ = -cosf(yawRad) * cosf(pitchRad);

    glLoadIdentity();
    gluLookAt(playerX, PLAYER_HEIGHT, playerZ,
              playerX + dirX, PLAYER_HEIGHT + dirY, playerZ + dirZ,
              0.0f, 1.0f, 0.0f);
}

float getYaw() {
    return yaw;
}

float getPitch() {
    return pitch;
}
