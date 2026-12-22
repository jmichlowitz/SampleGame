cmake_minimum_required(VERSION 3.28)

project(TriangleGame VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    engine
    GIT_REPOSITORY https://github.com/jmichlowitz/GameEngine.git
    GIT_TAG main
)

FetchContent_MakeAvailable(engine)

add_executable(game
    src/main.cpp
    src/TriangleGame.cpp
)

target_link_libraries(game PRIVATE engine)

set_target_properties(game PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)
