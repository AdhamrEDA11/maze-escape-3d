# Maze Escape 3D

A first-person 3D maze game in C++ with OpenGL (fixed-function pipeline) and FreeGLUT.
You start inside an 11 × 11 maze, collect five coins, and the exit door opens when the
last coin is picked up. One level, no lose state.

![Start of the maze](screenshots/01-start.png)

## Controls

| Key | Action |
| --- | --- |
| W | forward |
| S | back |
| A | left |
| D | right |
| Mouse | look around |
| ESC | quit |

## Requirements

- A C++ compiler (tested with g++ 11, C++17)
- OpenGL and GLU
- FreeGLUT
- `stb_image.h` is already in the project, nothing to download

## Build

Windows, MSYS2 / MinGW (the setup used for the course):

```
g++ *.cpp -o MazeEscape3D.exe -lfreeglut -lopengl32 -lglu32
```

Linux:

```
g++ *.cpp -o maze -lGL -lGLU -lglut -lm
```

Visual Studio Code: the same command works as a build task, or point `launch.json` at the
produced `.exe`. There is no CMake file, the project is a plain list of source files.

## Run

Run the executable from the project folder. The textures are loaded from `assets/` with a
relative path, so starting the program from somewhere else leaves the maze white and prints
a message for each missing image.

## Files

| File | What it does |
| --- | --- |
| `main.cpp` | window, callbacks, the frame timer |
| `Game.h` / `Game.cpp` | game state, update and render order, HUD, win screen |
| `Maze.h` / `Maze.cpp` | the map, `isWall`, floor, ceiling, walls, coins, exit door |
| `Player.h` / `Player.cpp` | player position, WASD movement, collision-aware stepping |
| `Camera.h` / `Camera.cpp` | first-person camera, mouse look, `gluLookAt` |
| `Collision.h` / `Collision.cpp` | wall collision, coin pickup, exit and win test |
| `Animation.h` / `Animation.cpp` | coin spin, door opening |
| `Texture.h` / `Texture.cpp` | loading the four images with stb_image |
| `Lighting.h` / `Lighting.cpp` | global light and the wall torches |
| `Constants.h` | the shared constants every part uses |
| `assets/` | wall, floor, door and coin images |
| `docs/` | one document per part of the project |
| `screenshots/` | renders of the finished game |

## How a frame works

1. The keyboard sets which movement keys are held, the mouse sets the view angles.
2. `updateGame` moves the player (one axis at a time, each axis checked against the walls),
   spins the coins, opens the door, collects coins the player is standing on, and checks the
   win condition.
3. `renderGame` places the camera at the player's eyes, draws the torches, the maze, then the
   HUD on top in an orthographic pass.

The frame step is capped at 0.1 s so a long pause cannot move the player through a wall in a
single frame.

## Constants

| Constant | Value | Meaning |
| --- | --- | --- |
| `GRID_SIZE` | 11 | cells per side |
| `CELL_SIZE` | 4 | width of one cell |
| `WALL_HEIGHT` | 3 | wall height, floor at Y = 0 |
| `WALL_THICKNESS` | 0.3 | thickness of the door leaf |
| `PLAYER_HEIGHT` | 1.6 | camera height |
| `PLAYER_RADIUS` | 0.45 | radius used in collision |
| `PLAYER_SPEED` | 5 | units per second |
| `COIN_COUNT` | 5 | coins to collect |

The map's walls fill whole cells, so `WALL_THICKNESS` is used where a thin panel really exists:
the exit door.

## Documentation

The submission includes one short document per part, written for the course:

- the map, the coordinates and drawing the maze
- movement and the first-person camera
- textures and lights
- collision, coins, door and animation
- window, game loop and how the files fit together

They are Arabic and stay with the submission copy of the project.
