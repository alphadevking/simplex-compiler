cmake_minimum_required(VERSION 3.10)
project(SimplexCompiler)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED True)
add_definitions(-D_CRT_SECURE_NO_WARNINGS)

# Include headers
include_directories(include)

# Grab all .c files
file(GLOB SOURCES "src/*.c")
list(APPEND SOURCES src/ast.c src/utils.c)

# Build the executable
add_executable(simplex ${SOURCES})