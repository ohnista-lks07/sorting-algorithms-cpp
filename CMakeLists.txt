cmake_minimum_required(VERSION 3.20)
project(sorting_algorithms)

set(CMAKE_CXX_STANDARD 17)

add_executable(sorting main.cpp sorting.cpp)
add_executable(tests tests.cpp sorting.cpp)
