include_directories(".")

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Define source files
set(sources
	image.h
	layer.h
	layerparser.h
	layertree.h
	main.cpp
	osgbinding.h
	vec.h
)

# Create executable
add_executable(TexGen ${sources})
target_link_libraries(TexGen
    ${OPENSCENEGRAPH_LIBRARIES}
    TerrainUtil
)
