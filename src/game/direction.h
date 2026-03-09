#pragma once

namespace snake_game {

enum class Direction {
    Up,
    Down,
    Left,
    Right
};

inline Direction oppositeDirection(Direction dir) {
    switch (dir) {
        case Direction::Up:    return Direction::Down;
        case Direction::Down:  return Direction::Up;
        case Direction::Left:  return Direction::Right;
        case Direction::Right: return Direction::Left;
    }
    return Direction::Up; // unreachable, silences compiler warning
}

} // namespace snake_game
