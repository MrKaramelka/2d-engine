#include "Window.h"
#include "Renderer.h"
#include "Vec2.h"
#include "Input.h"
#include "GameObject.h"
#include <iostream>

int main(int argc, char* argv[]) {
    Window window("2D Engine - Egor", 1280, 720);

    // Создаем рендерер и передаем ему сырое окно
    Renderer renderer(window.GetNativeWindow());

    //Загружаем текстуру ДО начала главного цикла
    SDL_Texture* playerTex = renderer.LoadTexture("assets/player.png");

    //создаем игрока
    GameObject player(100.0f, 300.0f, playerTex);

    // Главный цикл
    while (window.IsRunning()) {
        // Обработка ввода
        window.ProcessEvents();

        // 2. Обновление логики (здесь будет Update)
        float dt = window.GetDeltaTime();

        //управление ввод
        player.velocity = Vec2(0.0f, 0.0f);
        float speed = 400.0f; // скорость пикселях/секунду

        if (Input::IsKeyHeld(SDL_SCANCODE_W) || Input::IsKeyHeld(SDL_SCANCODE_UP)) {
            player.velocity.y -= speed; // вверх
        }
        if (Input::IsKeyHeld(SDL_SCANCODE_S) || Input::IsKeyHeld(SDL_SCANCODE_DOWN)) {
            player.velocity.y += speed; // вниз
        }
        if (Input::IsKeyHeld(SDL_SCANCODE_A) || Input::IsKeyHeld(SDL_SCANCODE_LEFT)) {
            player.velocity.x -= speed; // влево
        }
        if (Input::IsKeyHeld(SDL_SCANCODE_D) || Input::IsKeyHeld(SDL_SCANCODE_RIGHT)) {
            player.velocity.x += speed; // вправо
        }
        //объект сам изменяет скорость
        player.Updata(dt);

        // 3. Отрисовка графики 

        renderer.Clear(); // Сначала стираем прошлый кадр

        //Отрисовка через класс
        player.Draw(&renderer);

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