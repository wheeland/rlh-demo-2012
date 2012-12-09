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

include_directories("src")

# Define source files
set(sources
	src/bitmap.h
	src/bitmap.cpp
	src/terrain/vec3.h
	src/terrain/chunk.h
	src/terrain/heightmap.h
	src/terrain/heightmap.cpp
	src/terrain/geometrychunk.h
	src/terrain/geometrychunk.cpp
	src/terrain/chunkdb.h
	src/terrain/terrain.h
	src/terrain/terrain.cpp
	src/terrain/terrainrenderer.h
	src/terrain/terrainrenderer.cpp
	src/terrain/renderbackend.h
	src/terrain/renderbackend.cpp
	src/terrain/texture.h
	src/terrain/texture.cpp
	src/terrain/surface.h
	src/terrain/surface.cpp
	src/terrain/surfacechunk.h
	src/terrain/surfacechunk.cpp
	src/terrain/osg/drawable.h
	src/terrain/osg/drawable.cpp
	src/terrain/osg/texture.h
	src/terrain/osg/texture.cpp
	src/util/syncqueue.h
	src/util/workerthread.h
	src/util/job.h
	src/util/math.h
	src/util/math.cpp
	src/util/random.h
	src/util/random.cpp
	src/util/sdnoise1234.h
	src/util/sdnoise1234.cpp
	src/main.cpp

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
