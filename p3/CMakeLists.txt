cmake_minimum_required(VERSION 3.25)
project(p3)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(p3
        kdtree.hpp
        test.cpp)
