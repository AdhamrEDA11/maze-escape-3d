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

- Visual Studio 2022 or 2019 with the **Desktop development with C++** workload
- FreeGLUT for Windows, the MSVC package
- `stb_image.h` is already in the project, nothing to download

## Build in Visual Studio (Windows)

### Install FreeGLUT once

1. Open https://www.transmissionzero.co.uk/software/freeglut-devel/ in a browser.
2. Under "Pre-compiled Windows binaries", download the MSVC package (`freeglut-MSVC-....zip`).
3. Unzip it. You get a folder named `freeglut` that contains `bin`, `include` and `lib`.
4. Move that folder to `C:\freeglut`.
5. Check that `C:\freeglut\include\GL\freeglut.h` exists. That is the header the project includes.
6. Check that `C:\freeglut\lib\x64\freeglut.lib` exists. Use the `x86` folder instead if you build a 32-bit project.
7. Copy `C:\freeglut\bin\x64\freeglut.dll` into the project folder, the one that holds `main.cpp`.

### Create the project

8. Open Visual Studio, choose **Create a new project**, pick **Empty Project** (C++), name it `MazeEscape3D`.
9. In Solution Explorer, right-click **Source Files** → **Add** → **Existing Item**, and select all nine `.cpp` files: `main.cpp`, `Game.cpp`, `Maze.cpp`, `Player.cpp`, `Camera.cpp`, `Collision.cpp`, `Animation.cpp`, `Texture.cpp`, `Lighting.cpp`.
10. Right-click **Header Files** → **Add** → **Existing Item**, and select every `.h` file plus `stb_image.h`.
11. Copy the `assets` folder into the project folder, next to the `.vcxproj` file. The program loads the textures from `assets\` with a relative path.

### Project properties

12. Right-click the project name in Solution Explorer → **Properties**.
13. At the top, set **Configuration** to **All Configurations** and **Platform** to **x64**.
14. Go to **C/C++** → **General** → **Additional Include Directories** → **<Edit...>** → add `C:\freeglut\include` → OK.
15. Go to **Linker** → **General** → **Additional Library Directories** → **<Edit...>** → add `C:\freeglut\lib\x64` → OK.
16. Go to **Linker** → **Input** → **Additional Dependencies** → **<Edit...>** → add these three on separate lines: `freeglut.lib`, `opengl32.lib`, `glu32.lib` → OK.
17. Click **Apply**, then **OK**.

### Build and run

18. **Build** → **Build Solution** (Ctrl+Shift+B). The Output window should end with "Build succeeded".
19. **Debug** → **Start Without Debugging** (Ctrl+F5). The 1280 × 720 window opens in the start cell.

### If something goes wrong

- "freeglut.dll was not found" when the program starts: step 7 was skipped. Copy the dll into the folder that holds the `.exe` (usually `x64\Debug`).
- "Cannot open include file: GL/glut.h": step 14 was skipped, or the FreeGLUT folder is not at `C:\freeglut`.
- The maze comes out white with no textures: the program was started from another folder. Keep `assets` next to the `.exe`, or set **Debugging** → **Working Directory** to `$(ProjectDir)`.
- A long list of "unresolved external symbol": step 16 was skipped, or the library folder in step 15 does not match the platform chosen in step 13.

## Build on Linux (optional)

```
g++ *.cpp -o maze -lGL -lGLU -lglut -lm
```

## Run

Start the program from the project folder, or from the folder that holds `assets/`. The
textures are loaded with a relative path, so any other working directory leaves the maze
white and prints one message per missing image.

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
