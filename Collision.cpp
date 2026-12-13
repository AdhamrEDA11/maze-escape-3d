#include "Collision.h"
#include "Maze.h"

#include <math.h>

// ---------------- settings ----------------
const float COIN_RADIUS = 0.5f;
const float COIN_PICKUP_RANGE = PLAYER_RADIUS + COIN_RADIUS;

// ---------------- coin state ----------------
static bool coinCollected[COIN_COUNT];
static int collectedCoins = 0;

// ---------------- grid helpers ----------------
static float halfMaze() {
    return GRID_SIZE * CELL_SIZE / 2.0f;
}

static int worldToCol(float x) {
    return (int)floor((x + halfMaze()) / CELL_SIZE);
}

static int worldToRow(float z) {
    return (int)floor((z + halfMaze()) / CELL_SIZE);
}

// the only place that reads the maze, Maze.h gives us isWall(row, col)
static bool isWallCell(int row, int col) {
    if (row < 0 || row >= GRID_SIZE || col < 0 || col >= GRID_SIZE)
        return true;
    return isWall(row, col);
}

// ---------------- player and walls ----------------
bool checkWallCollision(float x, float z) {
    int row = worldToRow(z);
    int col = worldToCol(x);

    for (int r = row - 1; r <= row + 1; r++) {
        for (int c = col - 1; c <= col + 1; c++) {
            if (!isWallCell(r, c))
                continue;

            float wallX = gridToWorldX(c);
            float wallZ = gridToWorldZ(r);

            float dx = fabs(x - wallX) - CELL_SIZE / 2.0f;
            float dz = fabs(z - wallZ) - CELL_SIZE / 2.0f;
            if (dx < 0) dx = 0;
            if (dz < 0) dz = 0;

            if (dx * dx + dz * dz < PLAYER_RADIUS * PLAYER_RADIUS)
                return true;
        }
    }

    return false;
}

// ---------------- player and coins ----------------
void initCoins() {
    resetCoins();
}

void resetCoins() {
    for (int i = 0; i < COIN_COUNT; i++)
        coinCollected[i] = false;

    collectedCoins = 0;
}

int checkCoinCollision(float x, float z) {
    for (int i = 0; i < COIN_COUNT; i++) {
        if (coinCollected[i])
            continue;

        float coinX = gridToWorldX(COIN_POSITIONS[i].col);
        float coinZ = gridToWorldZ(COIN_POSITIONS[i].row);

        float dx = x - coinX;
        float dz = z - coinZ;
        float distance = sqrtf(dx * dx + dz * dz);

        if (distance < COIN_PICKUP_RANGE) {
            coinCollected[i] = true;
            collectedCoins++;
            return i;
        }
    }

    return -1;
}

bool isCoinCollected(int index) {
    if (index < 0 || index >= COIN_COUNT)
        return false;

    return coinCollected[index];
}

int getCollectedCoinCount() {
    return collectedCoins;
}

// ---------------- exit door ----------------
bool isAtExit(float x, float z) {
    return worldToRow(z) == EXIT_POSITION.row && worldToCol(x) == EXIT_POSITION.col;
}

bool isDoorOpen() {
    return collectedCoins >= COIN_COUNT;
}

bool checkExitCollision(float x, float z) {
    return isAtExit(x, z) && isDoorOpen();
}
