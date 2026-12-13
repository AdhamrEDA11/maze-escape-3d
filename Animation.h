#pragma once

// deltaTime is the time since the last frame in seconds, for example 1.0f / 60.0f

// ---------------- coins ----------------
void updateCoinAnimation(float deltaTime);
float getCoinAngle();

// ---------------- exit door ----------------
void updateDoorAnimation(float deltaTime);
float getDoorAngle();
bool isDoorAnimationFinished();

// ---------------- reset ----------------
void resetAnimation();
