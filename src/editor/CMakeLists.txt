add_library(snake_editor STATIC
    placeholder.cpp
)

target_include_directories(snake_editor PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}
)
