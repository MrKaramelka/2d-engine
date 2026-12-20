# Circuit Lab — пример Engine2D

Небольшая самостоятельная игра-головоломка: проведите робота по лаборатории,
активируйте три жёлтые площадки и доберитесь до выхода справа. После активации
всех площадок откроется проход.

## Сборка (Windows / MinGW)

Из корня 2d-engine в PowerShell:

    cmake -S examples -B examples/build -G "MinGW Makefiles" -DCMAKE_CXX_COMPILER=C:/msys64/mingw64/bin/g++.exe
    cmake --build examples/build
    .\examples\build\basic_demo.exe

Используется существующий build/libengine_core.a и зависимости из build/_deps.
Если движок ещё не собран, сначала соберите его обычным способом.
После обновления движка пересоберите пример. Все новые результаты сборки
лежат в examples/build. Папки engine, sandbox и основной build не изменяются.

## Управление

- WASD / стрелки — перемещение.
- R — перезапуск.
- F1 — отображение коллайдеров.
- Esc — выход.

Количество активированных площадок отображается в заголовке окна и тремя
индикаторами над картой. Текстуры, шрифты и аудио не требуются:
графика рисуется через Renderer::DrawRect.

## Проверка логики

    ctest --test-dir examples/build --output-on-failure

Проверяются коллизии, выход из контакта со стеной, блокировка выхода,
триггеры, частицы, победа и перезапуск без открытия окна.

## Архитектура

Пример использует Window, Renderer, GameObject, Scene, PlayerController,
MovementSystem, TriggerZone, TriggerSystem, ParticleSystem и ParticleEmitter
из Engine2D::Core. Класс Panel расширяет GameObject только для собственной
отрисовки; DemoWorld содержит правила головоломки, а не новую реализацию движка.

При желании examples/CMakeLists.txt можно подключить из корневого CMake через
add_subdirectory(examples): в таком режиме используется существующая CMake-цель
Engine2D::Core, а не импорт готового архива. Для отдельной сборки это не нужно.
