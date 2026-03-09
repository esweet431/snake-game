#pragma once

#include "game_state.h"

struct SDL_Window;
struct SDL_Renderer;

namespace snake_game {

// Renders the snake game using SDL2.
// Owns the SDL window and renderer. Designed to be called each frame.
class GameRenderer {
public:
    static constexpr int kCellSize = 24;
    static constexpr int kBorderPad = 1;

    explicit GameRenderer(int gridWidth, int gridHeight);
    ~GameRenderer();

    GameRenderer(const GameRenderer&) = delete;
    GameRenderer& operator=(const GameRenderer&) = delete;

    // Initialize SDL window and renderer. Returns false on failure.
    bool init();

    // Draw the current game state. Call once per frame.
    void render(const GameState& state);

    // Clean up SDL resources.
    void shutdown();

    SDL_Window* window() const { return window_; }

private:
    int gridWidth_;
    int gridHeight_;
    int windowWidth_;
    int windowHeight_;

    SDL_Window* window_ = nullptr;
    SDL_Renderer* renderer_ = nullptr;

    void drawGrid();
    void drawSnake(const Snake& snake);
    void drawFood(const Position& food);
    void drawScore(int score);
    void drawGameOver(int score);
};

}  // namespace snake_game
