#pragma once

#include <GL/glut.h>

enum TextureId {
    TEXTURE_WALL,
    TEXTURE_FLOOR,
    TEXTURE_DOOR,
    TEXTURE_COIN,
    TEXTURE_COUNT
};

// loads the four images from the assets folder
void loadTextures();

// binds one texture for the next drawing
void applyTexture(TextureId id);
