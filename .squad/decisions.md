# Squad Decisions

## Active Decisions

### First Steps Plan (2026-03-09)

**Author:** Otacon (Lead)

Four-part plan to bootstrap the empty repository:

1. **Otacon** — Project scaffold with CMakeLists.txt (C++17, Windows), directory structure (`src/game/`, `src/editor/`, `src/app/`, `tests/`), minimal `main.cpp`, Google Test via FetchContent, README.md build instructions.

2. **Meryl** — Game data model: `src/game/grid.h` (coordinate types), `src/game/snake.h/.cpp` (std::deque<Position>, movement, growth), `src/game/game_state.h/.cpp` (state struct), `src/game/collision.h/.cpp` (wall, self, food collision detection).

3. **Mei Ling** — GUI framework evaluation: decide between Win32 API, Dear ImGui+SDL2, or Qt. Produce decision document. Deliver `src/editor/editor_window.h/.cpp` with minimal window and CMake integration.

4. **Gray Fox** — Test framework validation and first tests: `tests/test_snake.cpp` (initialization, movement, growth), `tests/test_collision.cpp` (wall, self, food collisions). Verify `ctest` works.

**Dependencies:** Otacon → {Meryl, Mei Ling} (parallel) → Gray Fox

**Status:** In Progress — Otacon working on CMake scaffold

## Governance

- All meaningful changes require team consensus
- Document architectural decisions here
- Keep history focused on work, decisions focused on direction
