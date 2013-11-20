# Define project
cmake_minimum_required(VERSION 2.6)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Define source files
set(LIBSOURCES
	FlyManipulator.cpp
	FlyManipulator.h
)

# Create Library
add_library(OsgUtil SHARED ${LIBSOURCES})
target_link_libraries(OsgUtil ${OPENSCENEGRAPH_LIBRARIES})
