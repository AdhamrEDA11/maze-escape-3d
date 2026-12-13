#include "Animation.h"
#include "Collision.h"

// ---------------- settings ----------------
const float COIN_ROTATION_SPEED = 90.0f;
const float DOOR_OPEN_SPEED = 90.0f;
const float DOOR_OPEN_ANGLE = 90.0f;

// ---------------- animation state ----------------
static float coinAngle = 0.0f;
static float doorAngle = 0.0f;

// ---------------- coins ----------------
void updateCoinAnimation(float deltaTime) {
    coinAngle += COIN_ROTATION_SPEED * deltaTime;

    if (coinAngle >= 360.0f)
        coinAngle -= 360.0f;
}

float getCoinAngle() {
    return coinAngle;
}

// ---------------- exit door ----------------
void updateDoorAnimation(float deltaTime) {
    if (!isDoorOpen())
        return;

    doorAngle += DOOR_OPEN_SPEED * deltaTime;

    if (doorAngle > DOOR_OPEN_ANGLE)
        doorAngle = DOOR_OPEN_ANGLE;
}

float getDoorAngle() {
    return doorAngle;
}

bool isDoorAnimationFinished() {
    return doorAngle >= DOOR_OPEN_ANGLE;
}

// ---------------- reset ----------------
void resetAnimation() {
    coinAngle = 0.0f;
    doorAngle = 0.0f;
}
