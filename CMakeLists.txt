cmake_minimum_required(VERSION 3.24)

project(GameEngine
    VERSION 0.1.0
    DESCRIPTION "Game-Engine- : C++20 + Vulkan game engine"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

option(GE_BUILD_PLATFORM "Build platform module (window, needs GLFW + display libs)" ON)
option(GE_BUILD_SAMPLES "Build sample applications" ON)
option(GE_BUILD_TESTS   "Build unit tests"          ON)
option(GE_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
include(CompilerWarnings)
include(Dependencies)

add_subdirectory(engine)

if(GE_BUILD_SAMPLES AND GE_BUILD_PLATFORM)
    add_subdirectory(samples)
endif()

if(GE_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
