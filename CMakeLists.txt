cmake_minimum_required(VERSION 3.28)

project(kaleidoscope-jit)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "-Wall -Wextra")

add_subdirectory(src)
