#pragma once

#include "position.h"

namespace snake_game {

class Grid {
public:
    Grid(int width, int height);

    int width() const;
    int height() const;

    // Returns true if the position is within the grid bounds.
    bool inBounds(const Position& pos) const;

    // Total number of cells.
    int cellCount() const;

private:
    int width_;
    int height_;
};

} // namespace snake_game
