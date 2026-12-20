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
    src/Time.cpp
    src/SystemManager.cpp
    src/InputActionMap.cpp
    src/SceneManager.cpp
    src/Logger.cpp
    src/Profiler.cpp
    src/Application.cpp
    src/FontManager.cpp
    src/ResourceManager.cpp
    src/PrefabManager.cpp
    src/ShapeRenderer.cpp
    src/SpriteRenderer.cpp
    src/UIManager.cpp
    src/SpatialGrid.cpp
    src/CollisionSystem.cpp
    src/Raycast.cpp
    src/Rigidbody2D.cpp
    src/TimerManager.cpp
    src/TweenSystem.cpp
    src/FiniteStateMachine.cpp
    src/AnimationStateMachine.cpp
    src/Parallax.cpp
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
# Встроенные проверки движка (без окна и внешних ассетов).
if(ENGINE2D_BUILD_TESTS)
    add_executable(engine_tests tests/EngineTests.cpp)
    if(WIN32)
        target_link_libraries(engine_tests PRIVATE SDL2::SDL2main)
    endif()
    target_link_libraries(engine_tests PRIVATE Engine2D::Core)
    set_target_properties(engine_tests PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")
    if(WIN32)
        add_custom_command(TARGET engine_tests POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_RUNTIME_DLLS:engine_tests> $<TARGET_FILE_DIR:engine_tests>
            COMMAND_EXPAND_LISTS)
    endif()
    add_test(NAME engine_core_tests COMMAND engine_tests "${CMAKE_CURRENT_SOURCE_DIR}/tests/prefabs.json")
endif()
