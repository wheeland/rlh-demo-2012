# Define project
cmake_minimum_required(VERSION 2.6)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Define source files
set(LIBSOURCES
	FlyManipulator.cpp
	FlyManipulator.h
	OsgTexture.cpp
	OsgTexture.h
)

# Create Library
add_library(RlhOsg SHARED ${LIBSOURCES})

target_link_libraries(RlhOsg
    ${OPENSCENEGRAPH_LIBRARIES}
)
