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

# Define source files
set(sources
	src/chunkdata.cpp
	src/chunkdata.h
	src/flyview.cpp
	src/flyview.h
	src/heightmap.cpp
	src/heightmap.h
	src/main.cpp
	src/noise.h
	src/random.cpp
	src/random.h
	src/terrain.cpp
	src/terrain.h
	src/terrainnode.cpp
	src/terrainnode.h
	src/util.cpp
	src/util.h
	src/vec3.cpp
	src/vec3.h
	src/view.h
)

# Create executable
add_executable(${target} ${sources})
target_link_libraries(${target}
    ${OPENGL_LIBRARIES}
    ${SDL_LIBRARY}
    ${SDLIMAGE_LIBRARY}
    ${SDLTTF_LIBRARY}
)


