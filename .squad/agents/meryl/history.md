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
