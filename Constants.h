
#pragma once

// Maze dimensions
constexpr int GRID_SIZE = 11;
constexpr float CELL_SIZE = 4.0f;

// Wall dimensions
constexpr float WALL_HEIGHT = 3.0f;
constexpr float WALL_THICKNESS = 0.3f;

// Player settings
constexpr float PLAYER_HEIGHT = 1.6f;
constexpr float PLAYER_RADIUS = 0.45f;
constexpr float PLAYER_SPEED = 5.0f;

// Game settings
constexpr int COIN_COUNT = 5;

// Grid position
struct GridPosition {
    int row;
    int col;
};

// Player starting position
static const GridPosition PLAYER_START = {1, 1};

// Coins positions
static const GridPosition COIN_POSITIONS[COIN_COUNT] = {
    {1, 9},
    {5, 1},
    {6, 4},
    {8, 8},
    {9, 1}
};

// Exit position
static const GridPosition EXIT_POSITION = {9, 8};

// Convert grid position to world coordinates
inline float gridToWorldX(int col) {
    return (col - GRID_SIZE / 2) * CELL_SIZE;
}

inline float gridToWorldZ(int row) {
    return (row - GRID_SIZE / 2) * CELL_SIZE;
}

// Game states
enum class GameState {
    PLAYING,
    WON
};
