#include "Window.h"
#include "Renderer.h"
#include "Vec2.h"
#include "Input.h"
#include <iostream>

int main(int argc, char* argv[]) {
    Window window("2D Engine - Egor", 1280, 720);

    // Создаем рендерер и передаем ему сырое окно
    Renderer renderer(window.GetNativeWindow());

    //Загружаем текстуру ДО начала главного цикла
    SDL_Texture* playerTex = renderer.LoadTexture("assets/player.png");

    // Задаем позицию и скорость с помощью наших векторов
    Vec2 playerPos(100.0f, 300.0f);

    // Главный цикл
    while (window.IsRunning()) {
        // Обработка ввода
        window.ProcessEvents();

        // 2. Обновление логики (здесь будет Update)
        float dt = window.GetDeltaTime();

        //управление ввод
        Vec2 playerVelocity(0.0f, 0.0f);
        float speed = 400.0f; // скорость пикселях/секунду

        if (Input::IsKeyHeld(SDL_SCANCODE_W) || Input::IsKeyHeld(SDL_SCANCODE_UP)) {
            playerVelocity.y -= speed; // вверх
        }
        if (Input::IsKeyHeld(SDL_SCANCODE_S) || Input::IsKeyHeld(SDL_SCANCODE_DOWN)) {
            playerVelocity.y += speed; // вниз
        }
        if (Input::IsKeyHeld(SDL_SCANCODE_A) || Input::IsKeyHeld(SDL_SCANCODE_LEFT)) {
            playerVelocity.x -= speed; // влево
        }
        if (Input::IsKeyHeld(SDL_SCANCODE_D) || Input::IsKeyHeld(SDL_SCANCODE_RIGHT)) {
            playerVelocity.x += speed; // вправо
        }

        playerPos += playerVelocity * dt;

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