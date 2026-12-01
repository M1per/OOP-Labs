cmake_minimum_required(VERSION 3.16)

project(Lab5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(Lab5 ../tests/test_main.cpp)

target_include_directories(Lab5 PRIVATE ../include)

target_compile_options(Lab5 PRIVATE
        -Wall
        -Wextra
        -Wpedantic
)