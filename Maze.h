#pragma once

#include "Constants.h"

// the maze, one row per line: '#' wall, '.' floor, 'S' start, 'C' coin, 'E' exit
extern const char mazeMap[GRID_SIZE][GRID_SIZE + 1];

// true when the cell is a wall (outside the maze counts as a wall)
bool isWall(int row, int col);

// drawing
void drawMaze();
void drawWalls();
void drawFloor();
void drawCeiling();
void drawCoins();
void drawExitDoor();
