# Define project
cmake_minimum_required(VERSION 2.6)
project(rlh_nature)

# Set target name
set(target nature)

# Include QT4 libraries
#find_package(Qt4 COMPONENTS QtCore QtGui QtOpenGL REQUIRED)
find_package(OpenGL REQUIRED)
find_package(SDL REQUIRED)
find_package(SDL_image REQUIRED)
find_package(SDL_ttf REQUIRED)

include_directories("src")

# Define source files
set(sources
	src/containers/syncqueue.h
	src/containers/simplelist.h
	src/containers/list.cpp
	src/containers/list.h
	src/system/job.h
	src/system/workerthread.h
	src/flyview.cpp
	src/flyview.h
	src/main.cpp
	src/noise.h
	src/random.cpp
	src/random.h
	src/texture2d.cpp
	src/texture2d.h
	src/bitmap.cpp
	src/bitmap.h
	src/util.cpp
	src/util.h
	src/vec3.cpp
	src/vec3.h
	src/view.h
	src/global.h
	src/terrain/chunkdata.cpp
	src/terrain/chunkdata.h
	src/terrain/heightmap.cpp
	src/terrain/heightmap.h
	src/terrain/terrain.cpp
	src/terrain/terrain.h
	src/terrain/terrainnode.cpp
	src/terrain/terrainnode.h
)

# Create executable
add_executable(${target} ${sources})
target_link_libraries(${target}
    ${OPENGL_LIBRARIES}
    ${SDL_LIBRARY}
    ${SDLIMAGE_LIBRARY}
    ${SDLTTF_LIBRARY}
)

# set(CMAKE_CXX_FLAGS "-Os")
