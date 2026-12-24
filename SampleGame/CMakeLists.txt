add_executable(SampleGame
    src/main.cpp
    src/SampleGame.cpp
)

target_link_libraries(SampleGame PRIVATE engine)

set_target_properties(SampleGame PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)
