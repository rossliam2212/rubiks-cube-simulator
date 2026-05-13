cmake_minimum_required(VERSION 3.27)

if (NOT DEFINED CMAKE_CXX_STANDARD)
    set(CMAKE_CXX_STANDARD 17)
endif()

project(
    RubiksCubeSimulator
    VERSION 1.0.0
    DESCRIPTION "A 3D Rubik's Cube Simulator"
    LANGUAGES CXX C
)

set(LIB_NAME  rcs-lib)
set(EXE_NAME  rc-sim)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)
set(CMAKE_MODULE_PATH           ${PROJECT_SOURCE_DIR}/cmake/)

option(ENABLE_WARNINGS           "Enable compiler warnings"    ON)
option(ENABLE_WARNINGS_AS_ERRORS "Treat warnings as errors"    OFF)

include(Dependencies)
setup_dependencies()

include(Warnings)

add_subdirectory(configured)
add_subdirectory(src)
