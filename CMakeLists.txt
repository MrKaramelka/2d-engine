cmake_minimum_required(VERSION 3.20)

project(Engine2D
    VERSION 0.1.0
    DESCRIPTION "2D game engine on C++ (course project)"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(engine
    src/main.cpp
)

target_include_directories(engine PRIVATE include)