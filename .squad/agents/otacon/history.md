# Project Context

- **Project:** snake-game — A snake game in C++ with a GUI editor
- **Stack:** C++, CMake, Windows
- **User:** ersweet
- **Created:** 2026-03-09

## Core Context

Agent Otacon initialized as Lead. Responsible for architecture, CMake build system, and code review.

## Recent Updates

📌 Team initialized on 2026-03-09

## Learnings

Initial setup complete.

### 2026-03-09: Repository Analysis & First Steps Plan
- **Repo state:** Completely empty — no source code, no CMake, no dependencies. Only Git scaffolding and .squad/ infrastructure.
- **Architecture decision:** Project will use `src/game/`, `src/editor/`, `src/app/`, `tests/` directory structure.
- **Build system:** CMake with C++17, Google Test via FetchContent.
- **Game model:** Snake as `std::deque<Position>`, pure logic separated from rendering.
- **GUI framework:** Needs evaluation — Win32, Dear ImGui+SDL2, or Qt. Mei Ling to decide.
- **Dependency order:** Otacon (scaffold) → Meryl + Mei Ling (parallel) → Gray Fox (tests).
- **Key file:** `.squad/decisions/inbox/otacon-first-steps-plan.md` — full first-steps plan with dependency graph.
- **User preference:** ersweet wants the team to self-organize and propose concrete tasks.

### 2026-03-09: Project Scaffold Complete
- **Build system:** CMake 3.20+ with C++17, `CMAKE_CXX_EXTENSIONS OFF`, `CMAKE_EXPORT_COMPILE_COMMANDS ON`.
- **Generator used:** Visual Studio 18 2026 (default on ersweet's machine). MSVC 19.50.
- **CMake on this machine:** `C:\Program Files\CMake\bin\cmake.exe` (v4.3.0-rc2). Not on PATH — use full path or add to PATH.
- **GoogleTest:** v1.16.0 via FetchContent, `gtest_force_shared_crt ON` for Windows.
- **Libraries:** `snake_game_core` (src/game/), `snake_editor` (src/editor/) — both STATIC.
- **Executable:** `snake_game` (src/app/main.cpp), links both libs.
- **Tests:** `snake_tests` (tests/sanity_test.cpp), uses `gtest_discover_tests()`.
- **Style:** `.clang-format` based on Google style, 4-space indent, 100 col limit.
- **Key files:** `CMakeLists.txt` (root), `src/game/CMakeLists.txt`, `src/editor/CMakeLists.txt`, `src/app/CMakeLists.txt`, `tests/CMakeLists.txt`.
- **Build verified:** `cmake -B build -G "Visual Studio 18 2026"` + `cmake --build build --config Debug` + `ctest --test-dir build -C Debug` — all pass.
- **Meryl, Mei Ling, Gray Fox are now unblocked.** Meryl can add game files to `src/game/`, Mei Ling to `src/editor/`, Gray Fox to `tests/`.
