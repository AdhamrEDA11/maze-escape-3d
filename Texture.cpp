#include "Texture.h"

#include <cstdio>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

static GLuint textures[TEXTURE_COUNT];

static const char* textureFiles[TEXTURE_COUNT] = {
    "assets/wall.jpg",
    "assets/floor.jpg",
    "assets/door.jpg",
    "assets/coin.png"
};

// one white pixel, used when an image cannot be found
static void fallbackTexture(GLuint id) {
    unsigned char white[4] = { 255, 255, 255, 255 };

    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, white);
}

void loadTextures() {
    glGenTextures(TEXTURE_COUNT, textures);

    for (int i = 0; i < TEXTURE_COUNT; i++) {
        int width = 0, height = 0, channels = 0;
        unsigned char* data = stbi_load(textureFiles[i], &width, &height, &channels, 0);

        if (data == nullptr) {
            printf("Could not load %s, using a white texture\n", textureFiles[i]);
            fallbackTexture(textures[i]);
            continue;
        }

        GLenum format = (channels == 4) ? GL_RGBA : GL_RGB;

        glBindTexture(GL_TEXTURE_2D, textures[i]);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);

        stbi_image_free(data);
    }
}

void applyTexture(TextureId id) {
    if (id < 0 || id >= TEXTURE_COUNT)
        return;

    glBindTexture(GL_TEXTURE_2D, textures[id]);
}
