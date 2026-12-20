#========================================
# Демонстрационное игровое приложение
#========================================

add_executable(engine
    src/main.cpp
)

# Поддержка точки входа SDL2 на Windows
if(WIN32)

    target_link_libraries(engine PRIVATE
        SDL2::SDL2main
    )

endif()

# Подключаем библиотеку игрового движка
target_link_libraries(engine PRIVATE
    Engine2D::Core
)

# Сохраняем исполняемый файл в корне каталога сборки
set_target_properties(engine PROPERTIES

    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}"
)

# Копирование зависимостей и ресурсов приложения
add_custom_command(TARGET engine POST_BUILD

    # Копирование динамических библиотек
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:engine>
        $<TARGET_FILE_DIR:engine>

    # Копирование игровых уровней
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/levels
        $<TARGET_FILE_DIR:engine>/levels

    # Копирование текстур, звуков и шрифтов
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:engine>/assets

    COMMAND_EXPAND_LISTS
)