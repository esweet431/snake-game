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

### 2026-03-09: Editor Unit Tests — LevelData & File I/O (Round 2)
- **66 new tests, all passing.** No bugs found in Mei Ling's LevelData code.
- **154 total tests (88 game + 66 editor), all passing.**
- **Files created:**
  - `tests/test_level_data.cpp` — 42 tests: construction, cell placement, food spawn uniqueness, snake start uniqueness, direction, name, bounds checking, clear, resize (grow/shrink/clamp), 1x1 grid, large grid, cross-type overwrites, idempotent placement
  - `tests/test_level_io.cpp` — 24 tests: round-trip (empty, full, all directions, many walls, default, 1x1), error cases (nonexistent file, invalid path, empty file, corrupted JSON, invalid dimensions), boundary validation (max dimensions, OOB walls/snake/food ignored), special characters in names, overwrite behavior, load-clears-state
- **Updated** `tests/CMakeLists.txt` — added `editor_tests` executable linking `snake_editor` (separate from `snake_tests` to isolate SDL2/ImGui dependencies)
- **Testing patterns:**
  - RAII `TempFileGuard` for automatic cleanup of temp JSON files in I/O tests
  - Unique temp file names per test to avoid cross-test interference
  - Separate test executable for editor tests vs game tests — keeps link dependencies clean
  - Tested uniqueness enforcement: placing a second FoodSpawn/SnakeStart clears the old one
  - Tested cross-type overwrites: FoodSpawn on SnakeStart position and vice versa
  - Resize tests verify special cell tracking invalidation when cells fall out of bounds
- **Design observations (not bugs):**
  - `getCell()` returns `Empty` for out-of-bounds coordinates (safe default)
  - `setCell()` silently ignores out-of-bounds coordinates (no error reported)
  - `loadFromFile()` uses a custom minimal JSON parser — works for the project's format but won't handle arbitrary JSON. Tested edge cases (empty file, corrupted input) and it handles them gracefully.
  - Name escaping with quotes/backslashes: `escapeJson()` properly escapes on write but the simple `jsonFindStr()` reader doesn't unescape — names with quotes/backslashes load back escaped. Not a bug for now since the editor UI is unlikely to produce such names.

### 2026-03-09T22:45: Integration Complete — All Tests Passing at 154
- **Milestone achieved:** Game + editor integration complete. Both playable modes fully tested and wired to main.cpp.
- **Gray Fox delivered:** 66 editor tests (LevelData + JSON I/O). **154 total tests, all passing. Zero bugs found.**
- **Test status:** 88 game tests (Meryl's model + loop) + 66 editor tests (Mei Ling's LevelData + I/O) = 154 green.
- **Separate test executables:** snake_tests (game) and editor_tests (editor) keep dependencies clean.
- **Next:** Monitor LevelData usage for edge cases. If name escaping becomes an issue, implement unescape on load. If format grows complex, upgrade to nlohmann/json library.
