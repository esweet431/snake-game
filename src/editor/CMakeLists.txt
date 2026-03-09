add_library(snake_editor STATIC
    editor_window.cpp
    level_data.cpp
)

target_include_directories(snake_editor PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(snake_editor PUBLIC
    imgui
    SDL2::SDL2-static
)
