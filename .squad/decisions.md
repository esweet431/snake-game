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

**Status:** Otacon ✅ Complete. Mei Ling ✅ Complete. Meryl & Gray Fox In Progress.

---

### Project Scaffold Architecture (2026-03-09)

**Author:** Otacon (Lead)  
**Status:** Implemented

Full project scaffold is in place. All team members are unblocked.

**Architecture:**
- **CMake 3.20+, C++17** — Modern CMake with `CMAKE_CXX_STANDARD 17`, extensions off
- **Modular library structure:**
  - `snake_game_core` (STATIC, `src/game/`) — Meryl's domain
  - `snake_editor` (STATIC, `src/editor/`) — Mei Ling's domain
  - `snake_game` (executable, `src/app/`) — links both libs
- **GoogleTest v1.16.0 via FetchContent** — `gtest_force_shared_crt ON` for Windows MSVC, test discovery via `gtest_discover_tests()`
- **Testing guarded by `BUILD_TESTING` option** — disableable with `-DBUILD_TESTING=OFF`
- **.clang-format** — Google-based style, 4-space indentation, 100 column limit

**Build verified:** All CMake, build, and test commands pass.

**Next:** Teams replace placeholder files with real source; Mei Ling awaits SDL2/ImGui CMakeLists.txt integration.

---

### GUI Framework Selection (2026-03-09)

**Author:** Mei Ling (GUI Dev)  
**Status:** Decided

**Decision:** Dear ImGui + SDL2

**Rationale:**

Dear ImGui + SDL2 is optimal for this snake game editor because:

1. **Lightweight & Lean** — 2 MB footprint, minimal external dependencies (SDL2 only). Contrasts with Qt's 50+ MB deployment.
2. **Straightforward CMake Integration** — FetchContent with 3–4 source files, no moc/uic/resource compilation pipelines.
3. **Purpose-Built for Game Editors** — Immediate-mode paradigm: UI "lives" in code, frame-by-frame declarative style perfect for rapid iteration on editor layouts (grid panel, toolbar, properties panel).
4. **Shallow Learning Curve** — Procedural API, easy to pick up for programmers; no visual designer or signal/slot mechanisms. Productive within hours.
5. **Proven for Grid-Based Editors** — Tile placement via simple loop drawing grid cells, handling mouse clicks, updating tile state. Clean separation of concerns.

**Rejected Options:**

- **Win32 API** — Boilerplate-heavy (hundreds of lines for simple windows), verbose event loops, tedious GDI/Direct2D painting, dated approach.
- **Qt** — Over-engineered (50+ MB), complex CMake (AUTOMOC/AUTOUIC/AUTORCC), retained-mode paradigm ill-suited to frame-by-frame editor workflow, steep learning curve, overkill for focused tool.

**Next:** Otacon integrates SDL2 + ImGui into CMakeLists.txt. Mei Ling builds `src/editor/editor_window.h/.cpp` minimal PoC with ImGui window, SDL2 event loop, and CMake linking.

## Governance

- All meaningful changes require team consensus
- Document architectural decisions here
- Keep history focused on work, decisions focused on direction
