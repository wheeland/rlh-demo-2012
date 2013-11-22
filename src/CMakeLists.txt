#define Project
cmake_minimum_required(VERSION 2.6)
project(rlhDemos)

# find packacges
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

# Set output directory
set(CMAKE_BINARY_DIR "${CMAKE_BINARY_DIR}/bin")

include_directories(".")

# add sub-projects
add_subdirectory(RlhUtil)
add_subdirectory(RlhOsg)
add_subdirectory(TerrainLib)
add_subdirectory(NoiseIsland)
#add_subdirectory(GenTerrain)
add_subdirectory(TexGen)
add_subdirectory(WobbleSphere)
