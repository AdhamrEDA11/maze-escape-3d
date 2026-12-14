# Maze Escape 3D

A first-person maze game in C++ with OpenGL and FreeGLUT. You walk an 11 × 11 maze, collect
five coins, and the exit door swings open so you can finish the level.

![A coin waiting in the corridor](screenshots/01-coin-in-corridor.png)

One minute of the game running: [maze-escape-3d-gameplay.mp4](maze-escape-3d-gameplay.mp4).

## Prerequisites

| What | Version | Notes |
| --- | --- | --- |
| Visual Studio | 2022 or 2019 | needs the **Desktop development with C++** workload |
| or: Visual Studio Code + MSYS2 | any recent | the setup used for the course, see Option B |
| FreeGLUT | 3.0 | one download, both options need it |
| C++ standard | C++14 or newer | the project uses `constexpr` and `enum class` |
| `stb_image.h` | included | already in the project, do not download it |
| Windows | 10 or 11 | Linux works too, see the last section |

OpenGL and GLU ship with the compiler, nothing else to install.

## Build

Pick one option. **Option A** is Visual Studio, **Option B** is Visual Studio Code with MSYS2.
Do not mix them.

### Option A — Visual Studio

Each numbered step is one action. Do them in order.

**A1. Put the project on your computer**

1. Download the project folder (or clone the repository) and unzip it somewhere simple, for example `D:\Projects\MazeEscape3D`.
2. Open that folder in File Explorer and check you can see `main.cpp` and the `assets` folder side by side.

**A2. Install FreeGLUT, once per computer**

3. Open https://www.transmissionzero.co.uk/software/freeglut-devel/ in a browser.
4. Find **Pre-compiled Windows binaries** and download the **MSVC** package (`freeglut-MSVC-....zip`).
5. Unzip it. Inside there is a folder named `freeglut` containing `bin`, `include` and `lib`.
6. Move that folder so the path is exactly `C:\freeglut`.
7. Open `C:\freeglut\include\GL` and confirm that `freeglut.h` and `glut.h` are inside it.
8. Open `C:\freeglut\lib\x64` and confirm that `freeglut.lib` is inside it. If your copy has the library straight in `lib`, create the `x64` folder and put it there.
9. Copy `C:\freeglut\bin\x64\freeglut.dll` into the project folder from step 1, the one that holds `main.cpp`.

**A3. Create the project**

10. Open Visual Studio and choose **Create a new project**.
11. Pick **Empty Project** with the C++ tag, click **Next**, name it `MazeEscape3D`, click **Create**.
12. In **Solution Explorer**, right-click **Source Files** → **Add** → **Existing Item**.
13. Select these nine files and click **Add**: `main.cpp`, `Game.cpp`, `Maze.cpp`, `Player.cpp`, `Camera.cpp`, `Collision.cpp`, `Animation.cpp`, `Texture.cpp`, `Lighting.cpp`.
14. Right-click **Header Files** → **Add** → **Existing Item**.
15. Select every `.h` file, `stb_image.h` included, and click **Add**.

**A4. Project properties**

16. Right-click the project name in **Solution Explorer** and choose **Properties**.
17. At the top set **Configuration** to **All Configurations** and **Platform** to **x64**.
18. Go to **C/C++** → **General** → **Additional Include Directories**, click the arrow, choose **<Edit...>**.
19. Type `C:\freeglut\include` on its own line and click **OK**.
20. Go to **Linker** → **General** → **Additional Library Directories**, click the arrow, choose **<Edit...>**.
21. Type `C:\freeglut\lib\x64` on its own line and click **OK**.
22. Go to **Linker** → **Input** → **Additional Dependencies**, click the arrow, choose **<Edit...>**.
23. Add three names on three separate lines: `freeglut.lib`, `opengl32.lib`, `glu32.lib`. Click **OK**.
24. Go to **Debugging** → **Working Directory** and type `$(ProjectDir)`. This is what lets the program find the `assets` folder when it runs from Visual Studio.
25. Click **Apply**, then **OK**.

**A5. Build and run**

26. Press **Ctrl+Shift+B**. The Output window must end with **Build succeeded**.
27. Press **Ctrl+F5**. A 1280 × 720 window opens on a stone corridor with `COINS: 0 / 5` in the top-left corner.

### Option B — Visual Studio Code with MSYS2

1. Install MSYS2 from https://www.msys2.org and keep the default path `C:\msys64`.
2. Open **MSYS2 UCRT64** from the Start menu.
3. Paste this line and press Enter, then wait for it to finish: `pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-freeglut`
4. Add `C:\msys64\ucrt64\bin` to the Windows **Path**: press Start, type `environment`, open **Edit the system environment variables**, click **Environment Variables**, select **Path** in the top list, click **Edit** → **New**, paste `C:\msys64\ucrt64\bin`, then click **OK** on all three windows.
5. Open the project folder in Visual Studio Code (**File** → **Open Folder**).
6. Install the **C/C++** extension from the Extensions panel if it is not installed.
7. Press **Ctrl+`** to open the terminal inside Visual Studio Code.
8. Run: `g++ *.cpp -o MazeEscape3D.exe -lfreeglut -lopengl32 -lglu32`
9. Run the game: `.\MazeEscape3D.exe`

`freeglut.dll` from `C:\msys64\ucrt64\bin` is already on the Path after step 4, so it is found
without copying anything. If you prefer the F5 button, reuse the `.vscode` configuration from
the earlier assignment and point `launch.json` at `MazeEscape3D.exe`.

### Linux

```
g++ *.cpp -o maze -lGL -lGLU -lglut -lm
```

Run it from the project folder so `assets/` is found.

## Run it again later

Visual Studio: open the solution and press **Ctrl+F5**. Visual Studio Code: open the folder and
run `.\MazeEscape3D.exe` in the terminal. If you move the `.exe` somewhere else, keep `assets`
and `freeglut.dll` beside it.

## Controls

| Key | Action |
| --- | --- |
| W | walk forward |
| S | walk back |
| A | step left |
| D | step right |
| Mouse | look around |
| ESC | quit |

## Files

| File | What it does |
| --- | --- |
| `main.cpp` | creates the window, registers the callbacks, runs the frame timer |
| `Game.h` / `Game.cpp` | game state, the update and render order, the HUD, the win screen |
| `Maze.h` / `Maze.cpp` | the map text, `isWall`, floor, ceiling, walls, coins, exit door |
| `Player.h` / `Player.cpp` | player position, WASD movement, collision-aware stepping |
| `Camera.h` / `Camera.cpp` | first-person camera, mouse look, `gluLookAt` |
| `Collision.h` / `Collision.cpp` | wall collision, coin pickup, exit test, win test |
| `Animation.h` / `Animation.cpp` | coin spin and door opening |
| `Texture.h` / `Texture.cpp` | loads the four images with stb_image |
| `Lighting.h` / `Lighting.cpp` | the global light and the wall torches |
| `Constants.h` | the shared constants every part uses |
| `assets/` | wall, floor, door and coin images |
| `screenshots/` | four screenshots of the running game |
| `maze-escape-3d-gameplay.mp4` | one minute of gameplay, recorded from this build |

## Constants

All of them live in `Constants.h`, so every part uses the same numbers.

| Constant | Value | Meaning |
| --- | --- | --- |
| `GRID_SIZE` | 11 | cells per side |
| `CELL_SIZE` | 4 | width of one cell, so the maze is 44 × 44 units |
| `WALL_HEIGHT` | 3 | wall height, the floor is at Y = 0 |
| `WALL_THICKNESS` | 0.3 | thickness of the exit door leaf |
| `PLAYER_HEIGHT` | 1.6 | camera height above the floor |
| `PLAYER_RADIUS` | 0.45 | radius used in collision |
| `PLAYER_SPEED` | 5 | units per second |
| `COIN_COUNT` | 5 | coins to collect before the door opens |

The map's walls fill whole cells, so `WALL_THICKNESS` is used where a thin panel really exists:
the door.

## How a frame works

1. The keyboard sets which movement keys are held, the mouse sets the view angles.
2. `updateGame` moves the player one axis at a time (each axis checked against the walls), spins
   the coins, opens the door, collects a coin the player is standing on, and checks the win.
3. `renderGame` puts the camera at the player's eyes, draws the torches and the maze, then draws
   the HUD on top in a flat orthographic pass.

The frame step is capped at 0.1 s, so a stall cannot push the player through a wall in one frame.

## Troubleshooting

| Message or symptom | Cause | Fix |
| --- | --- | --- |
| `freeglut.dll was not found` when the program starts | the dll is not beside the `.exe` | copy `C:\freeglut\bin\x64\freeglut.dll` into `x64\Debug` (Option A), or check the Path (Option B) |
| `Cannot open include file: GL/glut.h` | the include path is missing | redo A18 and A19, or check that MSYS2 installed freeglut |
| `LNK2019 unresolved external symbol __imp__glutInit...` | the library is not linked | redo A22 and A23 |
| `LNK1104 cannot open file 'freeglut.lib'` | wrong library folder, or the platform is x86 | redo A17 and A20, and match x64 with `lib\x64` |
| `LNK1112 machine type conflicts` | a 32-bit library in a 64-bit build | set **Platform** to x64 (A17) and use `lib\x64` |
| the maze is white, no textures | the program started from another folder | do step A24, or keep `assets` beside the `.exe` |
| the window opens and closes at once | a texture failed to load | read the Output window; `assets` is in the wrong place |
| the mouse does not turn the view | the window does not have focus | click once inside the window |
| `g++` is not recognised (Option B) | `C:\msys64\ucrt64\bin` is not on the Path | redo B4, then close and reopen Visual Studio Code |

## Documentation

Each part has a short document describing how it was built:

- [01-Maze.pdf](docs/01-Maze.pdf) — the maze map, dimensions, and world coordinates.
- [02-Player-Camera.pdf](docs/02-Player-Camera.pdf) — player movement and first-person camera controls.
- [03-Lighting-Texture.pdf](docs/03-Lighting-Texture.pdf) — texture loading and the maze lighting setup.
- [04-Collision-Animation.pdf](docs/04-Collision-Animation.pdf) — wall collision, coin pickup, and door animation.
- [05-Game-Integration.pdf](docs/05-Game-Integration.pdf) — window setup, game loop, and how the parts work together.
