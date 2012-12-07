# Define project
cmake_minimum_required(VERSION 2.6)
project(rlh_texgen)

# Set target name
set(target texgen)

# Include QT4 libraries
#find_package(Qt4 COMPONENTS QtCore QtGui QtOpenGL REQUIRED)
find_package(OpenSceneGraph REQUIRED osg osgDB)

include_directories("src")

# Define source files
set(sources
	src/image.h
	src/layerparser.h
	src/main.cpp
	src/random.h
	src/random.cpp
	src/vec.h
	src/layer.h
	src/osgbinding.h
	src/layertree.h
)

# Create executable
add_executable(${target} ${sources})
target_link_libraries(${target}
    ${OPENSCENEGRAPH_LIBRARIES}
)
