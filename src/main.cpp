#include "Window.h"
#include "Renderer.h"
#include "Vec2.h"
#include "Input.h"
#include "GameObject.h"
#include "AnimatedGameObject.h"
#include "Scene.h"
#include "TextureManager.h"
#include "Physics.h"
#include <Camera2D.h>
#include <iostream>

int main(int argc, char* argv[]) {
    Window window("2D Engine - Egor", 1280, 720);

    // Создаем рендерер и передаем ему сырое окно
    Renderer renderer(window.GetNativeWindow());

    //создаем менеджер текстур
    TextureManager texManager(&renderer);

    texManager.Load("player_anim", "assets/player_mini_anim.png");
    texManager.Load("box", "assets/box (3).png");

    //создаем пустую сцену
    Scene scene;

    //создаем игрока и отдаем сцене
    GameObject* player = scene.AddObject(std::make_unique<AnimatedGameObject>(100.0f, 300.0f, texManager.Get("player_anim"), 58, 70, 4, 0.1f));

    GameObject* box1 = scene.AddObject(std::make_unique<GameObject>(500.0f, 300.0f, texManager.Get("box")));
    box1->isSolid = true; // жесткость объекту

    GameObject* box2 = scene.AddObject(std::make_unique<GameObject>(1500.0f, 400.0f, texManager.Get("box")));
    box2->isSolid = true; // жесткость объекту

    // камера
    Camera2D camera(1280, 720);
    camera.SetTarget(&player->position, player->width, player->height);
    camera.SetMode(CameraMode::SmothFollow);

    // Главный цикл
    while (window.IsRunning()) {
        // Обработка ввода
        window.ProcessEvents();

        // 2. Обновление логики (здесь будет Update)
        float dt = window.GetDeltaTime();

        // управление режимами камеры (тест)
        if (Input::IsKeyHeld(SDL_SCANCODE_1)) {
            camera.SetMode(CameraMode::SmothFollow);
        }
        if (Input::IsKeyHeld(SDL_SCANCODE_2)) {
            camera.SetMode(CameraMode::DirectFollow);
        }
        if (Input::IsKeyHeld(SDL_SCANCODE_3)) {
            camera.LockAt(Vec2(500.f, 300.0f));
        }

        //управление ввод
        player->velocity = Vec2(0.0f, 0.0f);
        float speed = 200.0f; // скорость пикселях/секунду

        if (Input::IsKeyHeld(SDL_SCANCODE_W) || Input::IsKeyHeld(SDL_SCANCODE_UP)) player->velocity.y -= speed; // вверх
        if (Input::IsKeyHeld(SDL_SCANCODE_S) || Input::IsKeyHeld(SDL_SCANCODE_DOWN)) player->velocity.y += speed; // вниз
        if (Input::IsKeyHeld(SDL_SCANCODE_A) || Input::IsKeyHeld(SDL_SCANCODE_LEFT)) player->velocity.x -= speed; // влево
        if (Input::IsKeyHeld(SDL_SCANCODE_D) || Input::IsKeyHeld(SDL_SCANCODE_RIGHT)) player->velocity.x += speed; // вправо

        // движение по диагонали
        if (player->velocity.x != 0.0f && player->velocity.y != 0.0f) {
            player->velocity.x *= 0.7071f;
            player->velocity.y *= 0.7071f;
        }


        //объект сам изменяет скорость
        scene.Update(dt);

        // обновение позиции камеры
        camera.Update(dt);

        // 3. Отрисовка графики 

        renderer.Clear(); // Сначала стираем прошлый кадр

        //Отрисовка через класс
        scene.Draw(&renderer, &camera);

        renderer.Present(); // Выводим новый кадр на экран

        // 4. Конец кадра
        window.Tick();
    }

    std::cout << "Engine shut down successfully.\n";
    return 0;
}