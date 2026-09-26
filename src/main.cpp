#include "Window.h"
#include "Renderer.h"
#include <iostream>

int main(int argc, char* argv[]) {
    Window window("2D Engine - Egor", 1280, 720);

    // Создаем рендерер и передаем ему сырое окно
    Renderer renderer(window.GetNativeWindow());

    // Главный цикл
    while (window.IsRunning()) {
        // Обработка ввода
        window.ProcessEvents();

        // 2. Обновление логики (здесь будет Update)
        // float dt = window.GetDeltaTime();

        // 3. Отрисовка графики 
        renderer.Clear(); // Сначала стираем прошлый кадр
        renderer.Present(); // Выводим новый кадр на экран

        // 4. Конец кадра
        window.SwapBuffers();
    }

    std::cout << "Engine shut down successfully.\n";
    return 0;
}