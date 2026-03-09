add_executable(snake_tests
    sanity_test.cpp
)

target_link_libraries(snake_tests PRIVATE
    GTest::gtest_main
    snake_game_core
)

include(GoogleTest)
gtest_discover_tests(snake_tests)
