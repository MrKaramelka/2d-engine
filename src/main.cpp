#include "Window.h"
#include "Renderer.h"
#include <iostream>

int main(int argc, char* argv[]) {
    Window window("2D Engine - Egor", 1280, 720);

    // Создаем рендерер и передаем ему сырое окно
    Renderer renderer(window.GetNativeWindow());

    //Загружаем текстуру ДО начала главного цикла
    SDL_Texture* playerTex = renderer.LoadTexture("assets/player.png");

    // Переменная для хранения позиции нашего квадрата
    float playerX = 100.0f;

    // Главный цикл
    while (window.IsRunning()) {
        // Обработка ввода
        window.ProcessEvents();

        // 2. Обновление логики (здесь будет Update)
        float dt = window.GetDeltaTime();

        playerX += 200.0f * dt;

        // 3. Отрисовка графики 

        renderer.Clear(); // Сначала стираем прошлый кадр

        // Рисуем красный квадрат 100x100.
        // Кастуем rectX в int, так как монитор не может нарисовать "половину" пикселя
        renderer.DrawTexture(playerTex, static_cast<int>(playerX), 300, 100, 100);

        renderer.Present(); // Выводим новый кадр на экран

        // 4. Конец кадра
        window.Tick();
    }

    if (playerTex) {
        SDL_DestroyTexture(playerTex);
    }

    std::cout << "Engine shut down successfully.\n";
    return 0;
}