# Define project
cmake_minimum_required(VERSION 2.6)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

include_directories(".")
include_directories("../TerrainUtil")

# Define source files
set(sources
	bitmap.cpp
	bitmap.h
	main.cpp
	texture.cpp
	texture.h
	vec3.h
	osg/osgtexture.cpp
	osg/osgtexture.h
	osg/terraindrawable.cpp
	osg/terraindrawable.h
	terrain/chunkdb.h
	terrain/chunk.h
	terrain/geometrychunk.cpp
	terrain/geometrychunk.h
	terrain/heightmap.cpp
	terrain/heightmap.h
	terrain/renderbackend.cpp
	terrain/renderbackend.h
	terrain/surfacechunk.cpp
	terrain/surfacechunk.h
	terrain/surface.cpp
	terrain/surface.h
	terrain/terrain.cpp
	terrain/terrain.h
	terrain/terrainrenderer.cpp
	terrain/terrainrenderer.h
)

# Create executable
add_executable(GenTerrain ${sources})

# Link
target_link_libraries(GenTerrain
    ${OPENSCENEGRAPH_LIBRARIES}
    ${OPENGL_LIBRARIES}
    ${SDL_LIBRARY}
    ${SDLIMAGE_LIBRARY}
    ${SDLTTF_LIBRARY}
    ${GLEW_LIBRARY}
    OsgUtil
    TerrainUtil
)
