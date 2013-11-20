# Define project
cmake_minimum_required(VERSION 2.6)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Define source files
set(LIBSOURCES
	array2d.h
	CMakeLists.txt
	job.h
	mathutil.cpp
	mathutil.h
	random.cpp
	random.h
	sdnoise1234.cpp
	sdnoise1234.h
	syncqueue.h
	workerthread.h
)

# Create Library
add_library(TerrainUtil SHARED ${LIBSOURCES})
