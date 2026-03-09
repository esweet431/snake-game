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
