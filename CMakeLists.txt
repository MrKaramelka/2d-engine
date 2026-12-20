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

# Подключаем SDL_image для работы с PNG и JPG
FetchContent_Declare(
    SDL2_image
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
    GIT_TAG        release-2.8.2
    GIT_SHALLOW    TRUE
)
set(SDL2IMAGE_SAMPLES OFF CACHE BOOL "" FORCE)
set(SDL2IMAGE_TESTS OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(SDL2_image)

#Работы с музыкой
FetchContent_Declare(
    SDL2_mixer
    GIT_REPOSITORY https://github.com/libsdl-org/SDL_mixer.git
    GIT_TAG        release-2.8.1
    GIT_SHALLOW    TRUE
)

set(SDL2MIXER_SAMPLES OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_MOD OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_MIDI OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_OPUS OFF CACHE BOOL "" FORCE)
set(SDL2MIXER_WAVPACK OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SDL2_mixer)

#Работа с текстами 
FetchContent_Declare(
    SDL2_ttf
    URL https://www.libsdl.org/projects/SDL_ttf/release/SDL2_ttf-2.22.0.tar.gz
)

set(SDL2TTF_VENDORED ON CACHE BOOL "" FORCE)
set(SDL2TTF_SAMPLES OFF CACHE BOOL "" FORCE)
set(SDL2TTF_HARFBUZZ OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SDL2_ttf)

#========================================
# Подключение модулей проекта
#========================================

option(ENGINE2D_BUILD_TESTS "Build engine automated tests" ON)
if(ENGINE2D_BUILD_TESTS)
    enable_testing()
endif()

# Подключаем каталог библиотеки движка
add_subdirectory(engine)

# Возможность сборки демонстрационной игры
option(
    ENGINE2D_BUILD_SANDBOX
    "Build demonstration application"
    ON
)

# Подключаем демонстрационную игру при необходимости
if(ENGINE2D_BUILD_SANDBOX)

    add_subdirectory(sandbox)

endif()
# Доступ к примерам через тот же CMake (по умолчанию отключён).
option(ENGINE2D_BUILD_EXAMPLES "Build independent examples" OFF)
if(ENGINE2D_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()
