#pragma once

#include "direction.h"
#include "grid.h"
#include "snake.h"
#include <random>

namespace snake_game {

class GameState {
public:
    // Construct a game on a grid of the given size.
    // The snake starts near the center, facing right.
    explicit GameState(int gridWidth = 20, int gridHeight = 20);

    // Advance the game by one tick: move snake, check collisions, check food.
    void update();

    // Set the direction for the next update.
    // Ignores attempts to reverse into the snake's own body (180-degree turn).
    void setDirection(Direction dir);

    // Place food on a random empty cell. Returns false if the board is full.
    bool placeFood();

    bool isGameOver() const;
    int score() const;
    Direction direction() const;
    const Position& foodPosition() const;
    const Snake& snake() const;
    const Grid& grid() const;

    // Seed the random number generator (useful for deterministic tests).
    void seedRandom(unsigned int seed);

private:
    Grid grid_;
    Snake snake_;
    Direction direction_;
    Position food_;
    int score_ = 0;
    bool gameOver_ = false;

    std::mt19937 rng_;

    bool isCellOccupied(const Position& pos) const;
};

} // namespace snake_game
