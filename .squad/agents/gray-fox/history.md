# Project Context

- **Project:** snake-game — A snake game in C++ with a GUI editor
- **Stack:** C++, CMake, Windows
- **User:** ersweet
- **Created:** 2026-03-09

## Core Context

Agent Gray Fox initialized as Tester. Responsible for tests, quality assurance, and edge case coverage.

## Recent Updates

📌 Team initialized on 2026-03-09

## Learnings

Initial setup complete.

### 2026-03-09: Comprehensive Unit Tests for Game Data Model
- **88 tests total, all passing.** No bugs found in Meryl's code.
- **Files created:**
  - `tests/test_direction.cpp` — 6 tests: opposite mapping, involution, distinctness
  - `tests/test_position.cpp` — 14 tests: equality, inequality, stepped() all directions, hash support
  - `tests/test_snake.cpp` — 19 tests: init, movement all directions, growth lifecycle, body ordering, self-collision (both positive & negative)
  - `tests/test_grid.cpp` — 16 tests: dimensions, bounds checking all edges/corners, out-of-bounds, 1x1/wide/tall edge cases
  - `tests/test_game_state.cpp` — 31 tests: init state, movement, 180-reversal prevention, wall collisions all 4 edges, game-over freeze, food scoring/growth, food-not-on-snake invariant, deterministic seeding, tiny grid stress
- **Updated** `tests/CMakeLists.txt` with all new source files
- **Testing patterns:**
  - Use `seedRandom()` + `placeFood()` for deterministic food placement tests
  - Seed scanning: iterate seeds 0–999 to find one placing food adjacent to snake head (robust across platforms)
  - Self-collision requires snake length ≥ 7 segments to loop back; carefully traced body positions step-by-step
  - Wall collision tested on small (5x5) grids so snake hits walls within 3 updates
  - `cmake` not on PATH by default; needs `C:\Program Files\CMake\bin`
- **Design notes (not bugs):**
  - `seedRandom()` only affects future `placeFood()` calls; initial food in constructor uses `random_device`. Tests work around this by calling `placeFood()` after seeding.
  - `grow()` is deferred — snake grows on the NEXT `move()` after `grow()` is called. Tests verify this two-phase behavior.

### 2026-03-09: First Steps Plan (from Otacon)
- **Your Task:** Test framework validation and first unit tests
- **Deliverables:**
  - `tests/test_snake.cpp` — Tests for snake init, movement (4 directions), growth
  - `tests/test_collision.cpp` — Tests for wall collision, self-collision, food pickup
  - Verify `ctest` runs cleanly from build directory
- **Test Cases:**
  - Snake starts at expected position with length 1
  - Moving in each direction updates head correctly
  - Snake grows when eating food (length +1)
  - Wall collision detected at boundaries
  - Self-collision when head meets body
  - No false collision on valid moves
- **Dependencies:** Otacon's scaffold (test framework) + Meryl's game types (what to test)
- **Parallelism:** Can write test structure/stubs after Otacon, fill in assertions after Meryl

### 2026-03-09: Cross-Agent Status (End of Cycle)
- **Meryl (Game Dev):** Core game data model complete. 5 units (Direction, Position, Snake, Grid, GameState) with pure logic, no I/O. Your test suite validates all contracts.
- **Mei Ling (GUI Dev):** Dear ImGui + SDL2 editor PoC complete. FetchContent integration, EditorWindow pimpl pattern, 1280x720 window rendering. Can now visualize Meryl's game state.
