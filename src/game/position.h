#pragma once

#include "direction.h"
#include <cstddef>
#include <functional>

namespace snake_game {

struct Position {
    int x = 0;
    int y = 0;

    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(const Position& other) const {
        return !(*this == other);
    }

    // Returns the position one step in the given direction.
    // Grid convention: x is column, y is row. Up decreases y, Down increases y.
    Position stepped(Direction dir) const {
        switch (dir) {
            case Direction::Up:    return {x, y - 1};
            case Direction::Down:  return {x, y + 1};
            case Direction::Left:  return {x - 1, y};
            case Direction::Right: return {x + 1, y};
        }
        return *this;
    }
};

} // namespace snake_game

// Hash support so Position can be used in unordered containers
template<>
struct std::hash<snake_game::Position> {
    std::size_t operator()(const snake_game::Position& p) const noexcept {
        auto h1 = std::hash<int>{}(p.x);
        auto h2 = std::hash<int>{}(p.y);
        return h1 ^ (h2 << 16);
    }
};
