cmake_minimum_required(VERSION 3.29)
project(AVL_Tree)

set(CMAKE_CXX_STANDARD 14)

add_executable(AVL_Tree main.cpp
        AVL.h
        AVL.cpp
        test.cpp)
