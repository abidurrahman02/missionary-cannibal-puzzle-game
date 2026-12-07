# Missionaries and Cannibals – River Crossing Game

A 2D animated version of the classic AI puzzle, written in **C++ with `graphics.h`**
(WinBGIm) for the CSE-412 Computer Graphics Lab at Daffodil International University.

Three missionaries and three cannibals must cross a river in a boat that holds at most two
people. If cannibals ever outnumber missionaries on either bank, the game is lost.

## Features

- **Play it yourself:** click people to board the boat, then press Space to sail.
- **Auto-solve:** press `S` to watch a breadth-first search (BFS) solve the puzzle in the
  minimum 11 crossings.
- **Rule checking:** every crossing is validated, with game-over and success messages.
- **Day and night themes:** press `N`.
- **Graphics algorithms implemented from scratch** (`src/raster.cpp`):
  - *Midpoint Circle Algorithm* – the sun and moon, filled ring by ring
  - *Bresenham's Line Algorithm* – the boat outline and the people's bodies
  - *DDA (Digital Differential Analyzer)* – the waves, and smooth boat movement
- **2D transformations:** translation (moving the boat) and scaling around a pivot (the hull).
- **Double buffering** with `setactivepage` / `setvisualpage`, so the animation doesn't flicker.

## Controls

| Key / action | What it does |
|---|---|
| Click a person | Board the boat or step off it |
| `Space` | Sail across the river |
| `S` | Auto-solve with BFS |
| `R` | Restart |
| `N` | Day / night theme |
| `Q` or `Esc` | Quit |

## Build and run (Windows)

The game uses **WinBGIm**, the Windows version of `graphics.h` used in most graphics lab courses.

### Code::Blocks

1. Install Code::Blocks with MinGW and set up WinBGIm: copy `graphics.h` and `winbgim.h` into
   MinGW's `include` folder and `libbgi.a` into its `lib` folder.
2. Create an empty console project and add the files in `src/`.
3. In **Project → Build options → Linker settings**, add these to *Other linker options*:
   ```
   -lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32
   ```
4. Build and run (F9).

### Command line (MinGW)

```bash
mingw32-make
game.exe
```

## Tests

The puzzle logic and raster algorithms are plain C++ and are tested without a window
(works on Windows, Linux or macOS):

```bash
make test
# or
g++ -std=c++17 -Isrc tests/test_logic.cpp src/solver.cpp src/raster.cpp -o test_logic && ./test_logic
```

22 tests cover move validation, the BFS solution (11 crossings), unsolvable cases, and the
circle, line, DDA and transformation functions.

## Project structure

```
src/game.cpp         Window, drawing, input, animation (graphics.h)
src/solver.h/.cpp    State model, move validation and BFS solver
src/raster.h/.cpp    Midpoint Circle, Bresenham, DDA, translation and scaling
tests/test_logic.cpp Unit tests
Makefile
```

## How the solver works

A state is *(missionaries on the left, cannibals on the left, boat on the left?)*. From each
state the boat can carry one of five loads: 1M, 2M, 1C, 2C or 1M+1C. Invalid states (where a
bank's missionaries are outnumbered) are skipped. BFS explores states level by level, so the
first time it reaches *(0, 0, right)* it has found a shortest solution.

## Author

**Abidur Rahman** – Department of CSE, Daffodil International University
