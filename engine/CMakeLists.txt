#========================================
# Статическая библиотека игрового движка
#========================================

add_library(engine_core STATIC

    src/Window.cpp
    src/Renderer.cpp
    src/Input.cpp

    src/GameObject.cpp
    src/Scene.cpp
    src/TextureManager.cpp

    src/AnimatedGameObject.cpp
    src/Animator.cpp
    src/AnimationSystem.cpp

    src/Physics.cpp
    src/MovementSystem.cpp
    src/Camera2D.cpp

    src/Tilemap.cpp
    src/LevelManager.cpp
    src/TriggerZone.cpp
    src/TriggerSystem.cpp

    src/AudioManager.cpp
    src/TextLabel.cpp
    src/HealthBarSystem.cpp

    src/AIController.cpp
    src/AISystem.cpp
    src/Pathfinder.cpp

    src/Combat.cpp
    src/CombatSystem.cpp
    src/DamageSystem.cpp

    src/ParticleSystem.cpp

    src/EntityFactory.cpp
    src/FactionManager.cpp

    src/PlayerController.cpp
    src/InteractionSystem.cpp
)

# Предоставляем доступ к заголовочным файлам движка
target_include_directories(engine_core PUBLIC

    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Требуем поддержку стандарта C++17
target_compile_features(engine_core PUBLIC cxx_std_17)

# Подключаем зависимости игрового движка
target_link_libraries(engine_core PUBLIC

    SDL2::SDL2
    SDL2_image::SDL2_image
    SDL2_mixer::SDL2_mixer
    SDL2_ttf::SDL2_ttf
)

# Сохраняем статическую библиотеку в корне каталога сборки
set_target_properties(engine_core PROPERTIES

    ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}"
)

# Создаём удобное альтернативное имя библиотеки
add_library(Engine2D::Core ALIAS engine_core)