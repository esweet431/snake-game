#include "game_state.h"
#include <algorithm>
#include <vector>

namespace snake_game {

GameState::GameState(int gridWidth, int gridHeight)
    : grid_(gridWidth, gridHeight)
    , snake_(Position{gridWidth / 2, gridHeight / 2}, Direction::Right)
    , direction_(Direction::Right)
    , food_{0, 0}
    , rng_(std::random_device{}())
{
    placeFood();
}

void GameState::update() {
    if (gameOver_) return;

    snake_.move(direction_);

    // Wall collision
    if (!grid_.inBounds(snake_.head())) {
        gameOver_ = true;
        return;
    }

    // Self collision
    if (snake_.selfCollision()) {
        gameOver_ = true;
        return;
    }

    // Food collision
    if (snake_.head() == food_) {
        score_ += 10;
        snake_.grow();
        placeFood();
    }
}

void GameState::setDirection(Direction dir) {
    // Prevent 180-degree reversal (only matters when snake length > 1)
    if (snake_.length() > 1 && dir == oppositeDirection(direction_)) {
        return;
    }
    direction_ = dir;
}

bool GameState::placeFood() {
    // Collect all empty cells
    std::vector<Position> emptyCells;
    for (int y = 0; y < grid_.height(); ++y) {
        for (int x = 0; x < grid_.width(); ++x) {
            Position p{x, y};
            if (!isCellOccupied(p)) {
                emptyCells.push_back(p);
            }
        }
    }

    if (emptyCells.empty()) return false;

    std::uniform_int_distribution<int> dist(0, static_cast<int>(emptyCells.size()) - 1);
    food_ = emptyCells[dist(rng_)];
    return true;
}

bool GameState::isGameOver() const {
    return gameOver_;
}

int GameState::score() const {
    return score_;
}

Direction GameState::direction() const {
    return direction_;
}

const Position& GameState::foodPosition() const {
    return food_;
}

const Snake& GameState::snake() const {
    return snake_;
}

const Grid& GameState::grid() const {
    return grid_;
}

void GameState::seedRandom(unsigned int seed) {
    rng_.seed(seed);
}

bool GameState::isCellOccupied(const Position& pos) const {
    const auto& body = snake_.body();
    return std::find(body.begin(), body.end(), pos) != body.end();
}

} // namespace snake_game
