add_library(snake_game_core STATIC
    snake.cpp
    grid.cpp
    game_state.cpp
    game_renderer.cpp
    game_loop.cpp
)

target_include_directories(snake_game_core PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(snake_game_core PUBLIC
    SDL2::SDL2-static
    SDL2::SDL2main
)
