cmake_minimum_required(VERSION 2.8)
project(wobbleSphere)

if (NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE "Debug")
endif()

set(target wobble)

find_package(OpenSceneGraph REQUIRED osgDB osgUtil osgViewer osgGA osgParticle osgText osgVolume)
find_package(SDL REQUIRED)

include_directories(
    ${OPENSCENEGRAPH_INCLUDE_DIRS}
    ${OSG_GEN_DIR}
    src/
)

# Define source files
set(sources
    src/main.cpp
)

# Create executable
add_executable(${target} ${sources})
target_link_libraries(${target}
    ${OPENSCENEGRAPH_LIBRARIES}
    ${SDL_LIBRARY}
)
