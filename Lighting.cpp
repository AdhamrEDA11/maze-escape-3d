#include "Lighting.h"
#include "Constants.h"

#include <GL/glut.h>

// every torch hangs on the wall of its cell, so it needs an offset as well
static const int TORCH_COUNT = 3;
static const GridPosition TORCH_CELLS[TORCH_COUNT] = {
    {1, 7},
    {5, 8},
    {8, 2}
};

// -Z is the wall above the cell, +Z the wall below it, -X the wall on its left
static const float TORCH_OFFSET_X[TORCH_COUNT] = { 0.0f, 0.0f, -(CELL_SIZE / 2.0f - 0.12f) };
static const float TORCH_OFFSET_Z[TORCH_COUNT] = { -(CELL_SIZE / 2.0f - 0.12f), CELL_SIZE / 2.0f - 0.12f, 0.0f };

static const float TORCH_HEIGHT = 2.2f;

static void torchPosition(int i, float* x, float* z) {
    *x = gridToWorldX(TORCH_CELLS[i].col) + TORCH_OFFSET_X[i];
    *z = gridToWorldZ(TORCH_CELLS[i].row) + TORCH_OFFSET_Z[i];
}

void setupLighting() {
    GLfloat globalAmbient[] = { 0.26f, 0.26f, 0.30f, 1.0f };
    GLfloat lightAmbient[] = { 0.18f, 0.18f, 0.20f, 1.0f };
    GLfloat lightDiffuse[] = { 0.62f, 0.62f, 0.66f, 1.0f };
    GLfloat lightPosition[] = { 0.0f, 12.0f, 0.0f, 1.0f };

    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, 1);

    // the light that fills the whole maze
    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);

    // the torches
    for (int i = 0; i < TORCH_COUNT; i++) {
        GLenum id = GL_LIGHT1 + i;
        GLfloat torchDiffuse[] = { 1.0f, 0.72f, 0.35f, 1.0f };
        GLfloat torchSpot[] = { 0.0f, 0.0f, 0.0f, 1.0f };

        torchPosition(i, &torchSpot[0], &torchSpot[2]);
        torchSpot[1] = TORCH_HEIGHT;

        glLightfv(id, GL_DIFFUSE, torchDiffuse);
        glLightfv(id, GL_SPECULAR, torchDiffuse);
        glLightfv(id, GL_POSITION, torchSpot);
        glLightf(id, GL_CONSTANT_ATTENUATION, 0.6f);
        glLightf(id, GL_LINEAR_ATTENUATION, 0.12f);
        glLightf(id, GL_QUADRATIC_ATTENUATION, 0.01f);
        glEnable(id);
    }

    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
}

void drawLights() {
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);

    for (int i = 0; i < TORCH_COUNT; i++) {
        float x = 0.0f, z = 0.0f;
        torchPosition(i, &x, &z);

        glPushMatrix();
        glTranslatef(x, TORCH_HEIGHT, z);
        glColor3f(1.0f, 0.78f, 0.32f);
        glutSolidSphere(0.16, 12, 12);
        glPopMatrix();
    }

    glEnable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
}
