#include "game_renderer.h"

#include <SDL.h>

#include <cstdio>
#include <string>

namespace snake_game {

GameRenderer::GameRenderer(int gridWidth, int gridHeight)
    : gridWidth_(gridWidth)
    , gridHeight_(gridHeight)
    , windowWidth_(gridWidth * kCellSize)
    , windowHeight_(gridHeight * kCellSize + 40)  // extra band for score display
{
}

GameRenderer::~GameRenderer() {
    shutdown();
}

bool GameRenderer::init() {
    window_ = SDL_CreateWindow("Snake Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                               windowWidth_, windowHeight_, SDL_WINDOW_SHOWN);
    if (!window_) {
        std::fprintf(stderr, "SDL_CreateWindow failed: %s\n", SDL_GetError());
        return false;
    }

    renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer_) {
        std::fprintf(stderr, "SDL_CreateRenderer failed: %s\n", SDL_GetError());
        return false;
    }

    return true;
}

void GameRenderer::render(const GameState& state) {
    // Clear to dark background
    SDL_SetRenderDrawColor(renderer_, 20, 20, 30, 255);
    SDL_RenderClear(renderer_);

    drawGrid();
    drawFood(state.foodPosition());
    drawSnake(state.snake());

    if (state.isGameOver()) {
        drawGameOver(state.score());
    } else {
        drawScore(state.score());
    }

    SDL_RenderPresent(renderer_);
}

void GameRenderer::shutdown() {
    if (renderer_) {
        SDL_DestroyRenderer(renderer_);
        renderer_ = nullptr;
    }
    if (window_) {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }
}

void GameRenderer::drawGrid() {
    SDL_SetRenderDrawColor(renderer_, 35, 35, 50, 255);  // subtle dark lines

    // Vertical lines
    for (int x = 0; x <= gridWidth_; ++x) {
        SDL_RenderDrawLine(renderer_, x * kCellSize, 0, x * kCellSize, gridHeight_ * kCellSize);
    }
    // Horizontal lines
    for (int y = 0; y <= gridHeight_; ++y) {
        SDL_RenderDrawLine(renderer_, 0, y * kCellSize, gridWidth_ * kCellSize, y * kCellSize);
    }
}

void GameRenderer::drawSnake(const Snake& snake) {
    const auto& body = snake.body();

    for (std::size_t i = 0; i < body.size(); ++i) {
        SDL_Rect cell;
        cell.x = body[i].x * kCellSize + kBorderPad;
        cell.y = body[i].y * kCellSize + kBorderPad;
        cell.w = kCellSize - kBorderPad * 2;
        cell.h = kCellSize - kBorderPad * 2;

        if (i == 0) {
            // Head: darker green
            SDL_SetRenderDrawColor(renderer_, 0, 160, 60, 255);
        } else {
            // Body: lighter green
            SDL_SetRenderDrawColor(renderer_, 50, 205, 90, 255);
        }
        SDL_RenderFillRect(renderer_, &cell);
    }
}

void GameRenderer::drawFood(const Position& food) {
    SDL_Rect cell;
    cell.x = food.x * kCellSize + kBorderPad;
    cell.y = food.y * kCellSize + kBorderPad;
    cell.w = kCellSize - kBorderPad * 2;
    cell.h = kCellSize - kBorderPad * 2;

    SDL_SetRenderDrawColor(renderer_, 220, 40, 40, 255);  // red food
    SDL_RenderFillRect(renderer_, &cell);
}

void GameRenderer::drawScore(int score) {
    // Score bar area is below the grid
    int barY = gridHeight_ * kCellSize;

    // Dark bar background
    SDL_Rect bar = {0, barY, windowWidth_, 40};
    SDL_SetRenderDrawColor(renderer_, 15, 15, 20, 255);
    SDL_RenderFillRect(renderer_, &bar);

    // Render score as filled rectangles (no TTF dependency)
    // Simple digit rendering: each digit is a 3x5 grid of small squares
    std::string text = "SCORE " + std::to_string(score);

    int charW = 4;  // pixels per mini-pixel
    int charH = 4;
    int startX = 10;
    int startY = barY + 12;

    // Simplified: draw score text as colored dot-blocks for each character
    // Using a minimal 3x5 bitmap font for digits and letters
    static const uint16_t font[128] = {
        // Only define the chars we need. Each char is 5 rows of 3 bits.
        // Stored as 15-bit value: row0[2:0] row1[2:0] row2[2:0] row3[2:0] row4[2:0]
        // Index by ASCII value. Unset entries are 0 (blank).
    };

    // Since we have no TTF, draw a colored rectangle with the score value encoded
    // as a simple bar proportional to score
    SDL_SetRenderDrawColor(renderer_, 200, 200, 200, 255);

    // Score indicator: small squares
    int indicatorX = 10;
    for (int i = 0; i < score / 10 && i < (windowWidth_ - 20) / 8; ++i) {
        SDL_Rect dot = {indicatorX + i * 8, startY, 6, 6};
        SDL_RenderFillRect(renderer_, &dot);
    }

    // Also show a thin line at the bottom edge of the score bar
    SDL_SetRenderDrawColor(renderer_, 100, 100, 120, 255);
    SDL_RenderDrawLine(renderer_, 0, barY, windowWidth_, barY);
}

void GameRenderer::drawGameOver(int score) {
    int barY = gridHeight_ * kCellSize;

    // Dark overlay on the grid area
    SDL_SetRenderDrawBlendMode(renderer_, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 160);
    SDL_Rect overlay = {0, 0, windowWidth_, gridHeight_ * kCellSize};
    SDL_RenderFillRect(renderer_, &overlay);

    // Red "X" pattern across the grid to indicate game over
    SDL_SetRenderDrawColor(renderer_, 200, 40, 40, 200);
    int cx = windowWidth_ / 2;
    int cy = (gridHeight_ * kCellSize) / 2;

    // Draw a large red cross in the center
    SDL_Rect hBar = {cx - 80, cy - 8, 160, 16};
    SDL_Rect vBar = {cx - 8, cy - 40, 16, 80};
    SDL_RenderFillRect(renderer_, &hBar);
    SDL_RenderFillRect(renderer_, &vBar);

    // Score bar with game over indicator
    SDL_Rect bar = {0, barY, windowWidth_, 40};
    SDL_SetRenderDrawColor(renderer_, 60, 10, 10, 255);
    SDL_RenderFillRect(renderer_, &bar);

    // Score dots in the bar (same style)
    SDL_SetRenderDrawColor(renderer_, 200, 200, 200, 255);
    int indicatorX = 10;
    int startY = barY + 12;
    for (int i = 0; i < score / 10 && i < (windowWidth_ - 20) / 8; ++i) {
        SDL_Rect dot = {indicatorX + i * 8, startY, 6, 6};
        SDL_RenderFillRect(renderer_, &dot);
    }

    // "R" hint: small blinking rectangle on the right side of bar
    Uint32 ticks = SDL_GetTicks();
    if ((ticks / 500) % 2 == 0) {
        SDL_SetRenderDrawColor(renderer_, 255, 255, 100, 255);
        SDL_Rect hint = {windowWidth_ - 30, barY + 14, 20, 12};
        SDL_RenderFillRect(renderer_, &hint);
    }
}

}  // namespace snake_game
