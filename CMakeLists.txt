cmake_minimum_required(VERSION 3.10.0)

set(CMAKE_C_COMPILER "/usr/local/bin/gcc") 
set(CMAKE_CXX_COMPILER "/usr/local/bin/g++")

project(gcc-cpp26 VERSION 0.1.0 LANGUAGES C CXX)

# Disable CMake's automatic C++ standard flag so we can control it manually
set(CMAKE_CXX_STANDARD_REQUIRED False)
set(CMAKE_CXX_EXTENSIONS OFF)
# Use CXX_FLAGS to set both standard and reflection flag
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++26 -freflection")

# Export a compile_commands.json for language servers / tools
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(gcc-cpp26 main.cpp)

include(CTest)
enable_testing()

set(CPACK_PROJECT_NAME ${PROJECT_NAME})
set(CPACK_PROJECT_VERSION ${PROJECT_VERSION})
include(CPack)
