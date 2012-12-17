# Define project
cmake_minimum_required(VERSION 2.6)
project(terrain)

# Set target name
set(target terrain)

# Include QT4 libraries
#find_package(Qt4 COMPONENTS QtCore QtGui QtOpenGL REQUIRED)
find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(SDL REQUIRED)
find_package(SDL_image REQUIRED)
find_package(SDL_ttf REQUIRED)
find_package(OpenSceneGraph REQUIRED osgDB osgUtil osgViewer osgGA osgText)

# compiler flags
set(CMAKE_C_FLAGS "-Wall -O0 -ggdb")
set(CMAKE_C_FLAGS_DEBUG "-Wall -O0 -ggdb")
set(CMAKE_C_FLAGS_RELEASE "-Wall -O3")
set(CMAKE_CXX_FLAGS "-Wall -O0 -ggdb")
set(CMAKE_CXX_FLAGS_DEBUG "-Wall -O0 -ggdb")
set(CMAKE_CXX_FLAGS_RELEASE "-Wall -O3")

include_directories("src")

# Define source files
set(sources
	src/main.cpp
	src/vec3.h
	src/bitmap.h
	src/bitmap.cpp
	src/texture.h
	src/texture.cpp
	src/osg/osgtexture.h
	src/osg/osgtexture.cpp
	src/osg/terraindrawable.h
	src/osg/terraindrawable.cpp
	src/osg/flymanipulator.h
	src/osg/flymanipulator.cpp
	src/terrain/chunkdb.h
	src/terrain/chunk.h
	src/terrain/geometrychunk.cpp
	src/terrain/geometrychunk.h
	src/terrain/heightmap.cpp
	src/terrain/heightmap.h
	src/terrain/renderbackend.cpp
	src/terrain/renderbackend.h
	src/terrain/surfacechunk.cpp
	src/terrain/surfacechunk.h
	src/terrain/surface.cpp
	src/terrain/surface.h
	src/terrain/terrain.cpp
	src/terrain/terrain.h
	src/terrain/terrainrenderer.cpp
	src/terrain/terrainrenderer.h
	src/util/array2d.h
	src/util/job.h
	src/util/math.cpp
	src/util/math.h
	src/util/random.cpp
	src/util/random.h
	src/util/sdnoise1234.cpp
	src/util/sdnoise1234.h
	src/util/syncqueue.h
	src/util/workerthread.h
)

# Create executable
add_executable(${target} ${sources})
target_link_libraries(${target}
    ${OPENSCENEGRAPH_LIBRARIES}
    ${OPENGL_LIBRARIES}
    ${SDL_LIBRARY}
    ${SDLIMAGE_LIBRARY}
    ${SDLTTF_LIBRARY}
    ${GLEW_LIBRARY}
)

set(CMAKE_CXX_FLAGS "-Os")
