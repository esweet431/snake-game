#include "grid.h"

namespace snake_game {

Grid::Grid(int width, int height)
    : width_(width), height_(height)
{
}

int Grid::width() const {
    return width_;
}

int Grid::height() const {
    return height_;
}

bool Grid::inBounds(const Position& pos) const {
    return pos.x >= 0 && pos.x < width_ && pos.y >= 0 && pos.y < height_;
}

int Grid::cellCount() const {
    return width_ * height_;
}

} // namespace snake_game
