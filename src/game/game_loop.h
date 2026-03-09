#pragma once

#include "game_renderer.h"
#include "game_state.h"

namespace snake_game {

// Runs the playable snake game: event handling, fixed-timestep updates, rendering.
class GameLoop {
public:
    static constexpr int kGridWidth = 20;
    static constexpr int kGridHeight = 20;
    static constexpr int kBaseTickMs = 150;   // starting tick interval
    static constexpr int kMinTickMs = 60;     // fastest tick interval
    static constexpr int kSpeedupPerFood = 3; // ms faster per food eaten

    // Run the game. Blocks until the player quits.
    // Returns 0 on clean exit.
    int run();

private:
    // Compute tick interval based on current score.
    int tickIntervalMs(int score) const;
};

// Public entry point — call this to launch the game window.
int runGame();

}  // namespace snake_game
