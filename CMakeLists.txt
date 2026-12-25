cmake_minimum_required(VERSION 3.28)

project(SampleGame VERSION 1.0 LANGUAGES CXX)

include(CTest)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(GameEngine)
add_subdirectory(SampleGame)

set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT SampleGame)
