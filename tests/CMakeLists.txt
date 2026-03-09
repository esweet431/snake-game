add_executable(snake_tests
    sanity_test.cpp
    test_direction.cpp
    test_position.cpp
    test_snake.cpp
    test_grid.cpp
    test_game_state.cpp
)

target_link_libraries(snake_tests PRIVATE
    GTest::gtest_main
    snake_game_core
)

include(GoogleTest)
gtest_discover_tests(snake_tests)

# Editor tests — separate executable to isolate SDL2/ImGui link deps
add_executable(editor_tests
    test_level_data.cpp
    test_level_io.cpp
)

target_link_libraries(editor_tests PRIVATE
    GTest::gtest_main
    snake_editor
)

gtest_discover_tests(editor_tests)
