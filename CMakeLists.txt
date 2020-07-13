cmake_minimum_required(VERSION 3.0)
project(movalyzer)

# Set CMAKE_MODULE_PATH variable to the project cmake folder.
set(CMAKE_MODULE_PATH ${PROJECT_SOURCE_DIR}/cmake ${CMAKE_MODULE_PATH})
# Find includes in corresponding build directories.
set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_CXX_FLAGS "-fPIC")

include_directories(src)

# Find the QtWidgets library
find_package(Qt5Widgets CONFIG REQUIRED)
find_package(Qwt REQUIRED)
find_package(OpenCV 4 REQUIRED)

add_subdirectory(src)
