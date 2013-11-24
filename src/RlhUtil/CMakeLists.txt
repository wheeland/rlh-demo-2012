# Define project
cmake_minimum_required(VERSION 2.6)

set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# Define source files
set(LIBSOURCES
	array2d.h
	bitmap.cpp
	bitmap.h
	formatstring.cpp
	formatstring.h
	mathutil.h
	random.cpp
	random.h
	sdnoise1234.cpp
	sdnoise1234.h
	syncqueue.h
	texture.cpp
	texture.h
	threadpool.cpp
	threadpool.h
	vec3.h
	workerthread.cpp
	workerthread.h
)

# Create Library
add_library(RlhUtil SHARED ${LIBSOURCES})

target_link_libraries(RlhUtil 
	${SDL_LIBRARY}
    ${SDLIMAGE_LIBRARY}
    ${SDLTTF_LIBRARY}
)

