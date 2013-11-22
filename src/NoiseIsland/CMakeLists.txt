# Define project
cmake_minimum_required(VERSION 2.6)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

include_directories(".")

# Define source files
set(sources
	main.cpp
	HeightMapDrawable.cpp
	HeightMapDrawable.h
	NoiseIsland.cpp
	NoiseIsland.h
)

# Create executable
add_executable(NoiseIsland ${sources})

# Link
target_link_libraries(NoiseIsland
    ${OPENSCENEGRAPH_LIBRARIES}
    ${OPENGL_LIBRARIES}
    ${SDL_LIBRARY}
    ${SDLIMAGE_LIBRARY}
    ${SDLTTF_LIBRARY}
    ${GLEW_LIBRARY}
    RlhUtil
    RlhOsg
    TerrainLib
)

