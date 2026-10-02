#include "Window.h"
#include "Renderer.h"
#include "Vec2.h"
#include <iostream>

int main(int argc, char* argv[]) {
    Window window("2D Engine - Egor", 1280, 720);

    // Создаем рендерер и передаем ему сырое окно
    Renderer renderer(window.GetNativeWindow());

    //Загружаем текстуру ДО начала главного цикла
    SDL_Texture* playerTex = renderer.LoadTexture("assets/player.png");

    // Задаем позицию и скорость с помощью наших векторов
    Vec2 playerPos(100.0f, 300.0f);
    Vec2 playerVelocity(200.0f, 150.0f); // Будет двигаться вправо и вниз

    // Главный цикл
    while (window.IsRunning()) {
        // Обработка ввода
        window.ProcessEvents();

        // 2. Обновление логики (здесь будет Update)
        float dt = window.GetDeltaTime();

        //физика движения
        playerPos += playerVelocity * dt;

        // Чтобы картинка не улетала за экран, заставим её отскакивать от краев
        if (playerPos.x > 1180.0f || playerPos.x < 0.0f) playerVelocity.x *= -1;
        if (playerPos.y > 620.0f || playerPos.y < 0.0f) playerVelocity.y *= -1;

        // 3. Отрисовка графики 

        renderer.Clear(); // Сначала стираем прошлый кадр

        // Рисуем красный квадрат 100x100.
        // Кастуем rectX в int, так как монитор не может нарисовать "половину" пикселя
        renderer.DrawTexture(playerTex, static_cast<int>(playerPos.x), static_cast<int>(playerPos.y), 100, 100);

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