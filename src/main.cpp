#include "Window.h"
#include "Renderer.h"
#include <iostream>

int main(int argc, char* argv[]) {
    Window window("2D Engine - Egor", 1280, 720);

    // Создаем рендерер и передаем ему сырое окно
    Renderer renderer(window.GetNativeWindow());

    // Переменная для хранения позиции нашего квадрата
    float rectX = 100.0f;

    // Главный цикл
    while (window.IsRunning()) {
        // Обработка ввода
        window.ProcessEvents();

        // 2. Обновление логики (здесь будет Update)
        float dt = window.GetDeltaTime();

        rectX += 200.0f * dt;

        // 3. Отрисовка графики 

        renderer.Clear(); // Сначала стираем прошлый кадр

        // Рисуем красный квадрат 100x100.
        // Кастуем rectX в int, так как монитор не может нарисовать "половину" пикселя
        renderer.DrawRect(static_cast<int>(rectX), 300, 100, 100, 255, 0, 0, 255);

        renderer.Present(); // Выводим новый кадр на экран

        // 4. Конец кадра
        window.Tick();
    }

    std::cout << "Engine shut down successfully.\n";
    return 0;
}