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
