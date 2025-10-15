cmake_minimum_required(VERSION 4.0)
project(cslearn)

set(CMAKE_CXX_STANDARD 20)

add_executable(puzzles_cpp lesson1_puzzles/cpp/puzzles.cpp)
add_executable(puzzles_c lesson1_puzzles/c/puzzles.c)
