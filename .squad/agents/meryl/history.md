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
