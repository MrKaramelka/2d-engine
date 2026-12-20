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

#------------------------------------
# Исполняемы файл
#------------------------------------


add_executable(engine
    src/main.cpp
    src/Window.cpp
    src/Renderer.cpp
    src/Input.cpp
    src/GameObject.cpp
    src/Scene.cpp
    src/TextureManager.cpp
    src/AnimatedGameObject.cpp
    src/Physics.cpp
    src/Camera2D.cpp
    src/Tilemap.cpp
    src/LevelManager.cpp
    src/AudioManager.cpp
    src/TextLabel.cpp
    src/AIController.cpp
    src/Pathfinder.cpp
    src/Combat.cpp
    src/TriggerZone.cpp
    src/ParticleSystem.cpp
    src/Animator.cpp
    src/EntityFactory.cpp
    src/FactionManager.cpp
    src/DamageSystem.cpp
    src/PlayerController.cpp
    src/AISystem.cpp
    src/CombatSystem.cpp
    src/MovementSystem.cpp
    src/InteractionSystem.cpp
    src/TriggerSystem.cpp
    src/HealthBarSystem.cpp
    src/AnimationSystem.cpp
)

target_include_directories(engine PRIVATE include)


if(WIN32)
    target_link_libraries(engine PRIVATE SDL2::SDL2main)
endif()

target_link_libraries(engine PRIVATE 
    SDL2::SDL2 
    SDL2_image::SDL2_image
    SDL2_mixer::SDL2_mixer  
    SDL2_ttf::SDL2_ttf  
)

# Автоматически копируем все нужные .dll файлы рядом с нашим .exe после компиляции
add_custom_command(TARGET engine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:engine>
        $<TARGET_FILE_DIR:engine>
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/levels
        $<TARGET_FILE_DIR:engine>/levels
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:engine>/assets
    COMMAND_EXPAND_LISTS
)