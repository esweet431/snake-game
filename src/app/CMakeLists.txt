add_executable(snake_game
    main.cpp
)

target_link_libraries(snake_game PRIVATE
    snake_game_core
    snake_editor
)
