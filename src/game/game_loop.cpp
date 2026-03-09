#include "game_loop.h"

#include <SDL.h>

#include <algorithm>

namespace snake_game {

int GameLoop::run() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }

    GameRenderer renderer(kGridWidth, kGridHeight);
    if (!renderer.init()) {
        SDL_Quit();
        return 1;
    }

    GameState state(kGridWidth, kGridHeight);

    Uint32 lastTick = SDL_GetTicks();
    bool running = true;

    while (running) {
        // --- Event handling ---
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    running = false;
                    break;

                case SDL_KEYDOWN:
                    switch (event.key.keysym.sym) {
                        case SDLK_ESCAPE:
                            running = false;
                            break;

                        // Arrow keys
                        case SDLK_UP:
                        case SDLK_w:
                            if (!state.isGameOver()) state.setDirection(Direction::Up);
                            break;
                        case SDLK_DOWN:
                        case SDLK_s:
                            if (!state.isGameOver()) state.setDirection(Direction::Down);
                            break;
                        case SDLK_LEFT:
                        case SDLK_a:
                            if (!state.isGameOver()) state.setDirection(Direction::Left);
                            break;
                        case SDLK_RIGHT:
                        case SDLK_d:
                            if (!state.isGameOver()) state.setDirection(Direction::Right);
                            break;

                        // Restart
                        case SDLK_r:
                            if (state.isGameOver()) {
                                state = GameState(kGridWidth, kGridHeight);
                            }
                            break;
                    }
                    break;
            }
        }

        // --- Fixed timestep update ---
        Uint32 now = SDL_GetTicks();
        int interval = tickIntervalMs(state.score());

        if (!state.isGameOver() && (now - lastTick) >= static_cast<Uint32>(interval)) {
            state.update();
            lastTick = now;
        }

        // --- Render ---
        renderer.render(state);

        // Small delay to avoid burning CPU (vsync handles most of it)
        SDL_Delay(1);
    }

    renderer.shutdown();
    SDL_Quit();
    return 0;
}

int GameLoop::tickIntervalMs(int score) const {
    int speedup = (score / 10) * kSpeedupPerFood;
    return std::max(kMinTickMs, kBaseTickMs - speedup);
}

int runGame() {
    GameLoop loop;
    return loop.run();
}

}  // namespace snake_game
