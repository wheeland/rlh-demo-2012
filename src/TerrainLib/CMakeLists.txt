# Define project
cmake_minimum_required(VERSION 2.6)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Define source files
set(LIBSOURCES
	Biome.cpp
	Biome.h
	ChunkDB.h
	Chunk.h
	Config.h
	GeometryChunk.cpp
	GeometryChunk.h
	HeightMap.h
	HeightMapRenderer.h
	HeightMapRenderer.cpp
	RenderBackend.cpp
	RenderBackend.h
	StaticHeightMap.cpp
	StaticHeightMap.h
	SurfaceClassifier.h
	BiomeTypes/Beach.cpp
	BiomeTypes/Beach.h
	BiomeTypes/Grassland.cpp
	BiomeTypes/Grassland.h
	BiomeTypes/Snow.cpp
	BiomeTypes/Snow.h
)

# Create Library
add_library(TerrainLib SHARED ${LIBSOURCES})

target_link_libraries(TerrainLib
	${SDL_LIBRARY}
	RlhUtil
)

