#pragma once

#include "direction.h"
#include "position.h"
#include <deque>

namespace snake_game {

class Snake {
public:
    // Construct a snake with an initial head position and direction.
    // The snake starts as a single segment.
    explicit Snake(Position head, Direction facing = Direction::Right);

    // Move the snake one step in the given direction.
    // If grow() was called beforehand, the tail is retained (the snake gets longer).
    void move(Direction dir);

    // Flag the snake to grow on its next move.
    void grow();

    const Position& head() const;
    const Position& tail() const;

    const std::deque<Position>& body() const;
    std::size_t length() const;

    // Returns true if the head occupies the same position as any other body segment.
    bool selfCollision() const;

private:
    std::deque<Position> body_;
    bool pendingGrow_ = false;
};

} // namespace snake_game
