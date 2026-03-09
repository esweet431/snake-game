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
