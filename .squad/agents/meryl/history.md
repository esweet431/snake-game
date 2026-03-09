# Project Context

- **Project:** snake-game — A snake game in C++ with a GUI editor
- **Stack:** C++, CMake, Windows
- **User:** ersweet
- **Created:** 2026-03-09

## Core Context

Agent Meryl initialized as Game Dev. Responsible for C++ game logic, snake mechanics, and rendering.

## Recent Updates

📌 Team initialized on 2026-03-09

## Learnings

Initial setup complete.

### 2026-03-09: Core Game Data Model Implemented
- **Architecture:** Split into 5 header/source units: `direction.h`, `position.h`, `snake.h/.cpp`, `grid.h/.cpp`, `game_state.h/.cpp`
- **Design decision:** Collision detection is inline in `GameState::update()` rather than a separate `collision.h/.cpp`. Keeps the API surface small and avoids indirection for simple checks.
- **Position::stepped(Direction)** computes neighbor positions — keeps movement logic out of Snake.
- **Snake** uses `std::deque<Position>` with push_front/pop_back for O(1) move. `grow()` sets a pending flag so the tail is retained on next `move()`.
- **GameState** owns the RNG (`std::mt19937`) with `seedRandom()` for deterministic testing. `placeFood()` collects all empty cells and picks uniformly at random.
- **Grid convention:** x = column, y = row. Up decreases y, Down increases y (screen coordinates).
- **180-degree turn prevention** in `setDirection()` — only blocked when snake length > 1.
- **Namespace:** Everything is in `snake_game`.
- **Key files:** `src/game/direction.h`, `src/game/position.h`, `src/game/snake.h`, `src/game/snake.cpp`, `src/game/grid.h`, `src/game/grid.cpp`, `src/game/game_state.h`, `src/game/game_state.cpp`
- **Build:** cmake is at `C:\Program Files\CMake\bin\cmake.exe`, needs PATH set in this env. MSVC/MSBuild builds fine.
- **For Gray Fox:** All types are pure logic, no I/O. `GameState::seedRandom(seed)` enables deterministic test scenarios. Headers expose everything needed for unit testing.

### 2026-03-09: Game Loop & SDL2 Rendering
- **Architecture:** Two new classes in `src/game/`: `GameRenderer` (SDL2 window/renderer ownership, drawing) and `GameLoop` (event handling, fixed-timestep tick, game lifecycle).
- **Public entry point:** `snake_game::runGame()` in `game_loop.h` — blocks until player quits. Returns 0 on clean exit. Can be called from `main()` when ready.
- **SDL2 reuse:** Linked `snake_game_core` against `SDL2::SDL2-static` and `SDL2::SDL2main` — same targets Mei Ling uses. No duplicate FetchContent.
- **Rendering (no TTF):** All drawing uses SDL2 primitives (filled rects, lines). Score is shown as dot indicators. Game over uses a dark overlay + red cross + blinking restart hint. No font dependency.
- **Cell size:** 24px per cell. 20×20 grid = 480×520 window (40px score bar at bottom).
- **Fixed timestep:** Starts at 150ms per tick, decreases by 3ms per food eaten, floors at 60ms. Feels like classic snake acceleration.
- **Input:** Arrow keys + WASD for direction, R to restart after game over, ESC to quit.
- **Key files:** `game_renderer.h/.cpp`, `game_loop.h/.cpp`
- **Impact:** All 88 existing tests still pass. `snake_game_core` now depends on SDL2.

### 2026-03-09: First Steps Plan (from Otacon)
- **Your Task:** Implement core game data model
- **Deliverables:** 
  - `src/game/grid.h` — Grid/coordinate types
  - `src/game/snake.h/.cpp` — Snake as std::deque<Position>, direction, move(), grow()
  - `src/game/game_state.h/.cpp` — Game state struct (snake, food, score, alive/dead)
  - `src/game/collision.h/.cpp` — Wall, self, food collision detection
- **Constraint:** Pure logic, no rendering, no I/O — easy to test
- **Dependency:** Waits for Otacon's CMake scaffold, then runs parallel with Mei Ling
- **Successor:** Gray Fox will write unit tests against your types

### 2026-03-09: Cross-Agent Status (End of Cycle)
- **Mei Ling (GUI):** Dear ImGui + SDL2 integration complete. EditorWindow PoC with pimpl pattern, 1280x720 window rendering, event loop working. Can now `#include <game/game_state.h>` for state inspection and visualization.
- **Gray Fox (Tester):** 88 comprehensive tests written and passing. Zero bugs found in your implementation. All API contracts validated under adversarial testing (edge cases, boundary conditions, complex multi-step scenarios). Test coverage includes all 5 types: Direction, Position, Snake, Grid, GameState.

### 2026-03-09T2240: Cycle Complete — Game Loop & Rendering Shipped
- **Game Loop & SDL2 Rendering:** Built `GameRenderer` (window/renderer ownership, grid/snake/food/score drawing) and `GameLoop` (SDL lifecycle, fixed-timestep 150–60ms, input handling). Entry point: `snake_game::runGame()`. Blocks until player quits.
- **Integration:** `snake_game_core` now links SDL2::SDL2-static + SDL2::SDL2main (reuses Mei Ling's SDL2 FetchContent).
- **Test Status:** All 88 existing tests pass. No breakage.
- **Deliverables:** `game_renderer.h/.cpp`, `game_loop.h/.cpp` in `src/game/`. Game is now playable as standalone module.
- **Cross-Agent:** Mei Ling delivered full level editor (4-panel UI, LevelData model, JSON I/O) in parallel. 88 tests still pass. Both agents on success path.
- **Architectural Debt:** `snake_game_core` now depends on SDL2 (was pure logic pre-Meryl). Acceptable trade-off for gameplay.
- **Next:** main.cpp or editor can call `snake_game::runGame()`. Editor can integrate game preview using GameRenderer.

### 2026-03-09T22:45: Integration Complete — Game Fully Wired to CLI
- **Milestone achieved:** Game playable via `--play` mode from main.cpp. All 154 tests passing (88 game + 66 editor). No breakage in existing code.
- **API integration:** main.cpp calls `snake_game::runGame()` for play mode. Blocks until player quits. Handles input (arrows/WASD/R/ESC).
- **Cross-Agent:** Otacon wired CLI dispatcher. Gray Fox validated all code with 154 passing tests. Mei Ling's editor also playable via `--editor` (default).
- **Next:** Level file loading integration. When `runGame()` gains level parameter, wire --play <level.json> through. Optional: game preview pane in editor.
