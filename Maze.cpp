#include "Maze.h"
#include "Collision.h"
#include "Animation.h"
#include "Texture.h"

#include <GL/glut.h>
#include <math.h>

const char mazeMap[GRID_SIZE][GRID_SIZE + 1] = {
    "###########",
    "#S..#....C#",
    "###.#.###.#",
    "#...#...#.#",
    "#.#####.#.#",
    "#C....#...#",
    "#.##C...#.#",
    "#..#...#..#",
    "##......C.#",
    "#C......E.#",
    "###########"
};

// the coin floats at this height
static const float COIN_HEIGHT = 1.0f;

// half of the coin thickness
static const float COIN_THICKNESS = 0.04f;

bool isWall(int row, int col) {
    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE)
        return true;

    return mazeMap[row][col] == '#';
}

// one side of a wall box, from (x0, z0) to (x1, z1)
static void wallSide(float x0, float z0, float x1, float z1, float nx, float nz) {
    glNormal3f(nx, 0.0f, nz);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x0, 0.0f, z0);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x1, 0.0f, z1);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x1, WALL_HEIGHT, z1);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x0, WALL_HEIGHT, z0);
}

// a whole wall cell: CELL_SIZE wide, WALL_HEIGHT high
static void drawWallCell(int row, int col) {
    float x = gridToWorldX(col);
    float z = gridToWorldZ(row);
    float h = CELL_SIZE / 2.0f;

    glBegin(GL_QUADS);

    // north and south
    wallSide(x - h, z - h, x + h, z - h, 0.0f, -1.0f);
    wallSide(x + h, z + h, x - h, z + h, 0.0f, 1.0f);
    // west and east
    wallSide(x - h, z + h, x - h, z - h, -1.0f, 0.0f);
    wallSide(x + h, z - h, x + h, z + h, 1.0f, 0.0f);

    // top
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(x - h, WALL_HEIGHT, z - h);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(x + h, WALL_HEIGHT, z - h);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(x + h, WALL_HEIGHT, z + h);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(x - h, WALL_HEIGHT, z + h);

    glEnd();
}

void drawFloor() {
    float half = GRID_SIZE * CELL_SIZE / 2.0f;

    applyTexture(TEXTURE_FLOOR);
    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-half, 0.0f, -half);
    glTexCoord2f(GRID_SIZE, 0.0f); glVertex3f(half, 0.0f, -half);
    glTexCoord2f(GRID_SIZE, GRID_SIZE); glVertex3f(half, 0.0f, half);
    glTexCoord2f(0.0f, GRID_SIZE); glVertex3f(-half, 0.0f, half);
    glEnd();
}

void drawCeiling() {
    float half = GRID_SIZE * CELL_SIZE / 2.0f;

    // darker than the floor, so it reads as a roof and not as the sky
    applyTexture(TEXTURE_FLOOR);
    glColor3f(0.34f, 0.34f, 0.38f);

    glBegin(GL_QUADS);
    glNormal3f(0.0f, -1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-half, WALL_HEIGHT, half);
    glTexCoord2f(GRID_SIZE, 0.0f); glVertex3f(half, WALL_HEIGHT, half);
    glTexCoord2f(GRID_SIZE, GRID_SIZE); glVertex3f(half, WALL_HEIGHT, -half);
    glTexCoord2f(0.0f, GRID_SIZE); glVertex3f(-half, WALL_HEIGHT, -half);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
}

void drawWalls() {
    applyTexture(TEXTURE_WALL);
    glColor3f(1.0f, 1.0f, 1.0f);

    for (int row = 0; row < GRID_SIZE; row++)
        for (int col = 0; col < GRID_SIZE; col++)
            if (mazeMap[row][col] == '#')
                drawWallCell(row, col);
}

void drawCoins() {
    applyTexture(TEXTURE_COIN);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    for (int i = 0; i < COIN_COUNT; i++) {
        if (isCoinCollected(i))
            continue;

        float x = gridToWorldX(COIN_POSITIONS[i].col);
        float z = gridToWorldZ(COIN_POSITIONS[i].row);

        glPushMatrix();
        glTranslatef(x, COIN_HEIGHT, z);
        glRotatef(getCoinAngle(), 0.0f, 1.0f, 0.0f);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

        // the two faces of the coin
        for (int side = 0; side < 2; side++) {
            float dir = (side == 0) ? 1.0f : -1.0f;

            glBegin(GL_TRIANGLE_FAN);
            glNormal3f(0.0f, 0.0f, dir);
            glTexCoord2f(0.5f, 0.5f);
            glVertex3f(0.0f, 0.0f, COIN_THICKNESS * dir);

            for (int k = 0; k <= 24; k++) {
                float a = 2.0f * 3.14159265f * k / 24.0f;
                glTexCoord2f(0.5f + 0.5f * cosf(a), 0.5f + 0.5f * sinf(a));
                glVertex3f(cosf(a) * COIN_RADIUS, sinf(a) * COIN_RADIUS, COIN_THICKNESS * dir);
            }
            glEnd();
        }

        // the rim, so the coin is visible from every side
        glDisable(GL_TEXTURE_2D);
        glColor3f(0.80f, 0.60f, 0.18f);

        glBegin(GL_QUAD_STRIP);
        for (int k = 0; k <= 24; k++) {
            float a = 2.0f * 3.14159265f * k / 24.0f;
            float x = cosf(a) * COIN_RADIUS;
            float y = sinf(a) * COIN_RADIUS;

            glNormal3f(cosf(a), sinf(a), 0.0f);
            glVertex3f(x, y, COIN_THICKNESS);
            glVertex3f(x, y, -COIN_THICKNESS);
        }
        glEnd();

        glEnable(GL_TEXTURE_2D);
        glColor3f(1.0f, 1.0f, 1.0f);

        glPopMatrix();
    }

    glDisable(GL_BLEND);
}

void drawExitDoor() {
    float x = gridToWorldX(EXIT_POSITION.col);
    float z = gridToWorldZ(EXIT_POSITION.row);
    float hingeZ = z - CELL_SIZE / 2.0f;
    float t = WALL_THICKNESS / 2.0f;

    applyTexture(TEXTURE_DOOR);
    glColor3f(1.0f, 1.0f, 1.0f);

    glPushMatrix();
    glTranslatef(x, 0.0f, hingeZ);
    glRotatef(-getDoorAngle(), 0.0f, 1.0f, 0.0f);

    glBegin(GL_QUADS);

    // the two big faces
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-t, 0.0f, CELL_SIZE);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(t, 0.0f, CELL_SIZE);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(t, WALL_HEIGHT, CELL_SIZE);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-t, WALL_HEIGHT, CELL_SIZE);

    glNormal3f(0.0f, 0.0f, -1.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(t, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-t, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-t, WALL_HEIGHT, 0.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(t, WALL_HEIGHT, 0.0f);

    // edges
    glNormal3f(1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(t, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(t, 0.0f, CELL_SIZE);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(t, WALL_HEIGHT, CELL_SIZE);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(t, WALL_HEIGHT, 0.0f);

    glNormal3f(-1.0f, 0.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-t, 0.0f, CELL_SIZE);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(-t, 0.0f, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(-t, WALL_HEIGHT, 0.0f);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-t, WALL_HEIGHT, CELL_SIZE);

    // top
    glNormal3f(0.0f, 1.0f, 0.0f);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(-t, WALL_HEIGHT, 0.0f);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(t, WALL_HEIGHT, 0.0f);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(t, WALL_HEIGHT, CELL_SIZE);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(-t, WALL_HEIGHT, CELL_SIZE);

    glEnd();
    glPopMatrix();
}

void drawMaze() {
    drawFloor();
    drawCeiling();
    drawWalls();
    drawCoins();
    drawExitDoor();
}
