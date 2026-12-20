cmake_minimum_required(VERSION 3.20)

# Пример можно собрать отдельно или подключить через add_subdirectory(examples).
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(Engine2DExamples LANGUAGES CXX)

    # Используем уже собранный движок, не изменяя его каталог сборки.
    get_filename_component(ENGINE_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
    set(ENGINE_BUILD_DIR "${ENGINE_ROOT}/build" CACHE PATH "Existing Engine2D build directory")
    set(DEPS "${ENGINE_BUILD_DIR}/_deps")

    if(NOT MINGW)
        message(FATAL_ERROR "Use the same MinGW compiler as the existing engine build.")
    endif()

    if(NOT EXISTS "${ENGINE_BUILD_DIR}/libengine_core.a")
        message(FATAL_ERROR "Build engine_core in the main project first.")
    endif()

    # Импортируем готовые динамические библиотеки SDL и их заголовки.
    function(import_sdl target name include_dir)
        add_library(${target} SHARED IMPORTED)
        set_target_properties(${target} PROPERTIES
            IMPORTED_IMPLIB "${DEPS}/${name}-build/lib${target}.dll.a"
            IMPORTED_LOCATION "${DEPS}/${name}-build/${target}.dll"
            INTERFACE_INCLUDE_DIRECTORIES "${include_dir}"
        )
    endfunction()

    import_sdl(SDL2 sdl2 "${DEPS}/sdl2-build/include;${DEPS}/sdl2-build/include/SDL2;${DEPS}/sdl2-build/include-config-/SDL2")
    import_sdl(SDL2_image sdl2_image "${DEPS}/sdl2_image-src/include")
    import_sdl(SDL2_mixer sdl2_mixer "${DEPS}/sdl2_mixer-src/include")
    import_sdl(SDL2_ttf sdl2_ttf "${DEPS}/sdl2_ttf-src")

    add_library(SDL2::SDL2main STATIC IMPORTED)
    set_target_properties(SDL2::SDL2main PROPERTIES
        IMPORTED_LOCATION "${DEPS}/sdl2-build/libSDL2main.a"
        INTERFACE_LINK_LIBRARIES "shell32"
        INTERFACE_LINK_OPTIONS "-Wl,--undefined=WinMain"
    )

    add_library(Engine2D::Core STATIC IMPORTED)
    set_target_properties(Engine2D::Core PROPERTIES
        IMPORTED_LOCATION "${ENGINE_BUILD_DIR}/libengine_core.a"
        INTERFACE_INCLUDE_DIRECTORIES "${ENGINE_ROOT}/engine/include"
        INTERFACE_LINK_LIBRARIES "SDL2_image;SDL2_mixer;SDL2_ttf;SDL2"
        INTERFACE_COMPILE_FEATURES cxx_std_17
    )
endif()

add_executable(basic_demo basic_demo/main.cpp)

if(WIN32)
    target_link_libraries(basic_demo PRIVATE SDL2::SDL2main)
endif()

target_link_libraries(basic_demo PRIVATE Engine2D::Core)
target_compile_features(basic_demo PRIVATE cxx_std_17)

if(WIN32)
    # Копируем DLL рядом с исполняемым файлом, только в каталог сборки примера.
    add_custom_command(TARGET basic_demo POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:basic_demo> $<TARGET_FILE_DIR:basic_demo>
        COMMAND_EXPAND_LISTS
    )
endif()

enable_testing()
add_test(NAME basic_demo_logic COMMAND basic_demo --self-test)


# Ember Quest — независимая демонстрационная игра на Engine2D.
add_executable(ember_quest
    ember_quest/main.cpp
    ember_quest/QuestApp.cpp
    ember_quest/QuestScene.cpp
    ember_quest/QuestWorld.cpp
    ember_quest/QuestLevels.cpp
    ember_quest/QuestCombat.cpp
    ember_quest/QuestRender.cpp
    ember_quest/QuestTests.cpp
)
if(WIN32)
    target_link_libraries(ember_quest PRIVATE SDL2::SDL2main)
endif()
target_link_libraries(ember_quest PRIVATE Engine2D::Core)
target_compile_features(ember_quest PRIVATE cxx_std_17)
add_custom_command(TARGET ember_quest POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/ember_quest/assets" "$<TARGET_FILE_DIR:ember_quest>/ember_assets"
)
if(WIN32)
    add_custom_command(TARGET ember_quest POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:ember_quest> $<TARGET_FILE_DIR:ember_quest>
        COMMAND_EXPAND_LISTS
    )
endif()
add_test(NAME ember_quest_campaign COMMAND ember_quest --self-test)
set_tests_properties(ember_quest_campaign PROPERTIES TIMEOUT 120)

