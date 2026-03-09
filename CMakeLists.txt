cmake_minimum_required(VERSION 3.20)
project(snake-game
    VERSION 0.1.0
    LANGUAGES CXX
    DESCRIPTION "A snake game with a GUI editor"
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile_commands.json for tooling
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Shared include path
include_directories(${PROJECT_SOURCE_DIR}/include)

# Project modules
add_subdirectory(src/game)
add_subdirectory(src/editor)
add_subdirectory(src/app)

# Testing
option(BUILD_TESTING "Build tests" ON)
if(BUILD_TESTING)
    enable_testing()

    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.16.0
    )
    # Prevent GoogleTest from overriding compiler/linker options on Windows
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    add_subdirectory(tests)
endif()
