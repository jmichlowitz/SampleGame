add_executable(TriangleGame
    src/main.cpp
    src/TriangleGame.cpp
)

target_link_libraries(TriangleGame PRIVATE engine)

set_target_properties(TriangleGame PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
)
