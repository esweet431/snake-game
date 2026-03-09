# Project Context

- **Project:** snake-game — A snake game in C++ with a GUI editor
- **Stack:** C++, CMake, Windows
- **User:** ersweet
- **Created:** 2026-03-09

## Core Context

Agent Mei Ling initialized as GUI Dev. Responsible for the GUI editor, Windows UI, and editor tools.

## Recent Updates

📌 Team initialized on 2026-03-09

## Learnings

Initial setup complete.

### 2026-03-09: First Steps Plan (from Otacon)
- **Your Task:** GUI framework evaluation and proof-of-concept window
- **Deliverables:**
  - Decision document: Recommend Win32 API, Dear ImGui+SDL2, or Qt with rationale
  - `src/editor/editor_window.h/.cpp` — Minimal window that opens, shows title, handles close
  - CMake integration for chosen framework
- **Options to evaluate:** 
  - Win32 API (native, zero deps, verbose)
  - Dear ImGui+SDL2 (lightweight, great for tool UIs)
  - Qt (heavy, rich widgets)
- **Parallelism:** Can research frameworks NOW before Otacon's scaffold is ready
- **Dependency:** Otacon's CMake for integration, then runs parallel with Meryl

### 2026-03-09: Framework Research & Decision

**Decision:** Dear ImGui + SDL2 (submitted to decisions.md)

**Key Findings:**

1. **Dear ImGui Strengths for Game Editors:**
   - Immediate-mode paradigm = frame-by-frame UI definition in code (perfect for grid editors)
   - Minimal deps: ~2MB footprint, SDL2 only external dependency
   - CMake integration via FetchContent is trivial (3–4 source files, no moc/uic overhead)
   - Industry standard for game engine editor tools and debug UIs
   - Shallow learning curve for programmers, intuitive API

2. **Win32 API Rejected:**
   - Boilerplate-heavy (event loops, window procedures, WM_* dispatch)
   - GDI/Direct2D painting quickly becomes maintenance nightmare
   - No modern C++ affordances; requires frameworks like WinLamb to be tolerable
   - Only viable for standalone Windows apps, not game-integrated editors

3. **Qt Rejected:**
   - Over-engineered: 50+ MB footprint, dozens of runtime libraries
   - CMake integration complex: AUTOMOC, AUTOUIC, AUTORCC, signal/slot machinery
   - Retained-mode paradigm ill-suited to frame-by-frame game editor workflow
   - Better suited to standalone IDEs, DCC integration (Maya plugins), enterprise apps
   - Learning curve steep for programmers, designer tooling overkill for our needs

4. **Editor Architecture Pattern:**
   - Grid-based tile placement = immediate-mode UI loop reading grid cells + handling mouse clicks
   - Undo/redo = clean C++ patterns (memento, command patterns) in presenter layer
   - Toolbars, panels, dialogs = ImGui dockable windows + modal popups
   - File I/O = standard C++ file streams, JSON serialization (nlohmann/json via FetchContent)

5. **SDL2 Notes:**
   - Battle-tested windowing/input library, industry-standard for game dev
   - Clean CMake integration, no build system magic
   - Sufficient for editor (mouse events, keyboard, window management)

**Next Task:** Await Otacon's CMakeLists.txt scaffold with SDL2 + ImGui integrated. Then implement `src/editor/editor_window.h/.cpp` minimal proof-of-concept.

### 2026-03-09: Editor PoC — Dear ImGui + SDL2 Integration

**What was done:**
- Added SDL2 (release-2.30.10) and Dear ImGui (v1.91.6) via FetchContent in root CMakeLists.txt
- Created imgui CMake target manually (imgui has no CMakeLists.txt — 7 source files + backends)
- Built `src/editor/editor_window.h/.cpp` with pimpl pattern (std::unique_ptr<Impl>)
- Updated `src/app/main.cpp` to launch editor window directly
- SDL2 built as static library (SDL_SHARED=OFF, SDL_STATIC=ON)

**Key Files:**
- `CMakeLists.txt` — FetchContent for SDL2 + ImGui, imgui library target
- `src/editor/editor_window.h` — EditorWindow class (init/run/shutdown)
- `src/editor/editor_window.cpp` — SDL2 + ImGui integration, event loop
- `src/editor/CMakeLists.txt` — snake_editor links imgui + SDL2::SDL2-static
- `src/app/main.cpp` — launches EditorWindow

**API Notes:**
- ImGui v1.91.6: `ImGui_ImplSDLRenderer2_RenderDrawData()` takes 2 args (draw_data, renderer) — not 1 like older versions
- Must `#define SDL_MAIN_HANDLED` before including SDL.h to avoid main() redefinition
- Call `SDL_SetMainReady()` before `SDL_Init()` when using SDL_MAIN_HANDLED
- FetchContent_Populate used for imgui (deprecated in CMake 4.x but required for CMake 3.20+ target)

**Architecture Patterns:**
- Pimpl idiom keeps SDL/ImGui headers out of the public editor_window.h interface
- EditorWindow owns the SDL window + renderer + ImGui context lifecycle
- Event loop: SDL_PollEvent → ImGui frame → render → present (standard immediate-mode pattern)
- Dark background color (45, 45, 48) matches VS-style dark theme

### 2026-03-09: Team Status Update (Cross-Agent)
- **Otacon (Lead) completed:** Full CMake scaffold with C++17, modular libs (game_core, editor), GoogleTest via FetchContent, build verified.
- **Implication:** GUI framework decision ready for CMakeLists.txt integration. Meryl & Gray Fox can proceed in parallel on game model and tests while Otacon integrates SDL2 + ImGui.
- **Next:** Await SDL2 + ImGui in CMakeLists.txt; then begin `src/editor/editor_window.h/.cpp` PoC.

### 2026-03-09: Cross-Agent Status (End of Cycle)
- **Meryl (Game Dev):** Core game data model complete. 5 units: Direction, Position, Snake, Grid, GameState (pure logic, no I/O). Your headers can be included by the editor.
- **Gray Fox (Tester):** 88 comprehensive tests written for Meryl's code. All passing, zero bugs. Test coverage includes all game types with adversarial edge cases and boundary conditions.
