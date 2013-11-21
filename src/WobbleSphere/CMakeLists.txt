
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Create executable
add_executable(WobbleSphere main.cpp)
target_link_libraries(WobbleSphere
    ${OPENSCENEGRAPH_LIBRARIES}
    ${SDL_LIBRARY}
)
