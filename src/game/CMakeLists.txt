add_library(snake_game_core STATIC
    placeholder.cpp
)

target_include_directories(snake_game_core PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}
)
