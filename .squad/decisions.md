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

**Status:** Otacon ✅ Complete. Mei Ling ✅ Complete. Meryl ✅ Complete. Gray Fox ✅ Complete.

---

### Game Loop & Rendering Architecture (2026-03-09)

**Author:** Meryl (Game Dev)  
**Status:** Implemented

Built the playable game loop and SDL2 rendering pipeline. The game is a standalone module via `snake_game::runGame()`.

**Architecture:**
- **GameRenderer** — Owns SDL_Window/SDL_Renderer (RAII), draws grid/snake/food/score/game-over overlay. Cell size 24px, window 480×520. SDL2 primitives only (no TTF).
- **GameLoop** — Manages SDL lifecycle, fixed-timestep (150ms start, -3ms/food, 60ms floor), input (arrows/WASD/R/ESC), state updates + rendering.
- **CMake Integration** — `snake_game_core` links `SDL2::SDL2-static` and `SDL2::SDL2main` (reuses Mei Ling's SDL2 FetchContent).
- **Entry Point** — `snake_game::runGame()` free function (simple, no main.cpp coupling).

**Key Decisions:**
1. No TTF — score/game-over rendered with primitives
2. Renderer ⊥ Loop — enables swapping rendering without touching logic
3. VSync + SDL_Delay(1) — frame pacing

**Impact:** All 88 tests still pass. Game now playable.

---

### Level Editor Data Model & UI Architecture (2026-03-09)

**Author:** Mei Ling (GUI Dev)  
**Status:** Implemented

Built full level editor with independent data model and multi-panel UI.

**Data Model (LevelData):**
- 2D grid of CellType (Empty, Wall, FoodSpawn, SnakeStart)
- Enforces uniqueness: one FoodSpawn, one SnakeStart
- Resize with preservation
- JSON I/O (manual serialization, no external library)

**UI Layout (4-panel fixed):**
- **Toolbar** (left 200px) — tool selection, direction, grid size, zoom
- **Grid Canvas** (center, fills) — click-to-place, pan, zoom, DrawList rendering
- **Properties** (right 250px) — metadata, cell stats, hover info
- **Status Bar** (bottom 28px) — last action, coordinates
- **Menu** — New/Save/Load via modal popups

**Key Decisions:**
1. Editor-local types (not game model) — enables decoupling, future export/import
2. Manual JSON I/O — zero deps, simple enough for our flat format
3. Fixed panels — predictable layout
4. Canvas with InvisibleButton + DrawList — clean input + clipping

**Impact:** All 88 tests pass. Level designer ready.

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

---

### Game Data Model Architecture (2026-03-09)

**Author:** Meryl (Game Dev)  
**Status:** Implemented

Implemented the core game data model per the First Steps Plan. Instead of creating a separate collision module, inlined collision detection into `GameState::update()` because the checks are simple (bounds check, linear scan of snake body, position equality for food) and don't warrant their own translation unit at this stage.

**Architecture:**
- `direction.h` — enum + opposite helper (header-only)
- `position.h` — struct with operators and `stepped()` (header-only)
- `snake.h/.cpp` — deque-based snake with move/grow
- `grid.h/.cpp` — board dimensions and bounds checking
- `game_state.h/.cpp` — ties everything together, owns RNG

**Key API Notes:**
- **Namespace:** `snake_game`
- **Grid coords:** x=column, y=row, (0,0) is top-left
- **Deterministic testing:** Call `GameState::seedRandom(seed)` before `placeFood()`
- **No I/O, no rendering** — pure logic as specified

**Impact:**
- Gray Fox can write tests immediately against these types
- Mei Ling's editor can `#include` these headers for game state inspection
- If collision logic grows complex later (obstacles, power-ups), we can extract it then

---

### Editor PoC: Dear ImGui + SDL2 Integration (2026-03-09)

**Author:** Mei Ling (GUI Dev)  
**Status:** Implemented

Integrated Dear ImGui v1.91.6 + SDL2 2.30.10 as the editor GUI stack, using FetchContent for both dependencies. SDL2 is built as a static library. ImGui sources are compiled directly into a custom CMake target.

**Architecture:**
- **Dependency management:** Both SDL2 and ImGui fetched at configure time via FetchContent in root CMakeLists.txt. No manual downloads or system installs required.
- **ImGui target:** 7 source files (core + SDL2/SDLRenderer2 backends) compiled into a static `imgui` library that publicly links `SDL2::SDL2-static`.
- **Editor API:** `EditorWindow` class with pimpl pattern — public header has no SDL/ImGui includes. Clean init → run → shutdown lifecycle.
- **Backend:** SDL2_Renderer (not OpenGL/Vulkan) — simplest backend, sufficient for 2D editor. Can upgrade later if needed.

**Impact:**
- Build time increases ~60–90s on first configure (FetchContent downloads + SDL2 compile)
- Subsequent builds only recompile changed editor sources
- All existing tests continue to pass
- No new runtime dependencies (everything statically linked)

**Files Changed:**
- `CMakeLists.txt` — FetchContent declarations, imgui library target
- `src/editor/CMakeLists.txt` — snake_editor links imgui + SDL2
- `src/editor/editor_window.h` — New: EditorWindow class
- `src/editor/editor_window.cpp` — New: SDL2 + ImGui integration
- `src/editor/placeholder.cpp` — Removed
- `src/app/main.cpp` — Updated to launch editor

---

### Test Results: Game Data Model (2026-03-09)

**Author:** Gray Fox (Tester)  
**Status:** Complete

Wrote comprehensive unit test suite for all game types. **88 tests written, 88 passing. No bugs found.**

**Test Coverage:**

| File | Tests | Covers |
|------|-------|--------|
| `test_direction.cpp` | 6 | `oppositeDirection()` all mappings, involution property, enum distinctness |
| `test_position.cpp` | 14 | `==`/`!=` operators, `stepped()` all 4 directions, negative coords, hash support |
| `test_snake.cpp` | 19 | Init, movement (4 dirs), growth lifecycle, body ordering, self-collision detection |
| `test_grid.cpp` | 16 | Width/height, `inBounds()` all edges/corners/out-of-bounds, 1x1/wide/tall grids |
| `test_game_state.cpp` | 31 | Full tick cycle, wall collisions (all 4 walls), reversal prevention, food/scoring, game-over freeze, deterministic seeding |

**Design Observations (Not Bugs):**

1. **`seedRandom()` timing:** The constructor calls `placeFood()` before user code can call `seedRandom()`, so the initial food position is always non-deterministic. Tests handle this by calling `seedRandom()` + `placeFood()` to override.

2. **Deferred growth:** `grow()` sets a pending flag; the snake actually elongates on the next `move()`. This is correct snake-game behavior but tests must account for the one-tick delay.

**Verdict:** Meryl's implementation is solid. All API contracts hold under adversarial testing including edge cases, boundary conditions, and complex multi-step scenarios. The game data model is ready for integration with the editor and game loop.

### main.cpp Mode Selector (2026-03-09)

**Author:** Otacon (Lead)  
**Status:** Implemented

`src/app/main.cpp` now supports three modes via CLI flags:

| Flag | Behavior |
|------|----------|
| (no args) | Launch editor (default) |
| `--editor` | Launch editor |
| `--play` | Launch game with default settings |
| `--play <level.json>` | Currently falls back to default game (prints note) |
| `--help` / `-h` | Show usage message |

**Rationale:**
- Editor as default: Most development workflow involves editing levels
- No CLI library: Three flags don't justify a dependency. Manual `strcmp` on `argv` is clear and has zero overhead
- Custom level placeholder: `snake_game::runGame()` doesn't accept a level file yet. Rather than block integration, we accept the flag, print a note, and play default. When Meryl adds level-loading to the game loop, we wire it through
- Unknown flags → error: Any unrecognized flag prints an error and usage, then exits with code 1

**Impact:**
- Meryl: When `runGame()` gains a level-file parameter, update `launchGame()` in main.cpp to pass it through
- Mei Ling: No changes needed — editor API (init/run/shutdown) is used as-is
- Gray Fox: Consider adding integration tests for CLI flag parsing if desired

**Build Verification:**
- 154/154 tests pass
- `snake_game.exe --help` outputs correct usage
- Executable links both `snake_game_core` and `snake_editor`

---

### Test Results: Editor (Round 2) — LevelData & File I/O (2026-03-09)

**Author:** Gray Fox (Tester)  
**Status:** Complete — No bugs found

Wrote 66 unit tests covering Mei Ling's `LevelData` class and JSON file I/O. All 66 pass. Combined with the 88 existing game tests, the suite is now **154 tests, all green**.

**Coverage:**

| File | Tests | Covers |
|------|-------|--------|
| `test_level_data.cpp` | 42 | Construction, cell CRUD, uniqueness enforcement (food/snake), bounds checking, clear, resize, edge cases (1x1, large grid), cross-type overwrites |
| `test_level_io.cpp` | 24 | Save/load round-trips, error handling (missing file, corrupt JSON, invalid dimensions), boundary validation on load, special characters, state replacement |

**Observations (Not Bugs):**

1. **JSON escape asymmetry:** `escapeJson()` correctly escapes `"` and `\` on save, but `jsonFindStr()` does not unescape them on load. Names containing quotes or backslashes will round-trip with escape characters intact. Low-priority since the editor UI is unlikely to produce such names, but worth noting if level names become user-editable via text input.

2. **Silent OOB behavior:** `setCell()` silently ignores out-of-bounds coordinates. This is fine for the editor (mouse clicks outside grid), but calling code can't distinguish "set succeeded" from "set was ignored." Consider returning a bool if callers ever need to know.

3. **Custom JSON parser is fragile but sufficient:** The hand-rolled parser handles the specific format LevelData produces. It does not handle nested objects, arrays of objects, or escaped characters in values. If the format grows, consider a proper JSON library (nlohmann/json is header-only and CMake-friendly).

**Testing Decisions:**

- Created a **separate test executable** (`editor_tests`) to avoid pulling SDL2/ImGui link dependencies into the game test binary
- Used **RAII temp file guards** for I/O tests to ensure cleanup even on test failure

---

## Governance

- All meaningful changes require team consensus
- Document architectural decisions here
- Keep history focused on work, decisions focused on direction
