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

#---------------------------------------
# Подключаем SDL2 через FeatchContent
#----------------------------------------

include(FetchContent)

FetchContent_Declare(
    SDL2
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG        release-2.30.2   # стабильная версия SDL2
    GIT_SHALLOW    TRUE             # скачиваем только этот тег, быстрее
)

set(SDL_TEST OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SDL2)

#------------------------------------
# Исполняемы файл
#------------------------------------


add_executable(engine
    src/main.cpp
    src/Window.cpp
    src/Renderer.cpp
)

target_include_directories(engine PRIVATE include)


if(WIN32)
    target_link_libraries(engine PRIVATE SDL2::SDL2main)
endif()

target_link_libraries(engine PRIVATE SDL2::SDL2)