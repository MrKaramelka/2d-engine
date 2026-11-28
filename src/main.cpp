#include "Window.h"
#include "Renderer.h"
#include "Vec2.h"
#include "Input.h"
#include "GameObject.h"
#include "AnimatedGameObject.h"
#include "Scene.h"
#include "TextureManager.h"
#include "Physics.h"
#include "Tilemap.h"
#include "LevelManager.h"
#include <Camera2D.h>
#include <iostream>

int main(int argc, char* argv[]) {

    const int SCREEN_WIDTH = 1280;
    const int SCREEN_HEIGHT = 720;

    Window window("2D Engine - Egor", SCREEN_WIDTH, SCREEN_HEIGHT);

    // Создаем рендерер и передаем ему сырое окно
    Renderer renderer(window.GetNativeWindow());


    //===========================================================================

    //создаем менеджер текстур
    TextureManager texManager(&renderer);

    texManager.Load("player_anim", "assets/player_mini_anim.png");
    texManager.Load("box", "assets/box (3).png");

    texManager.Load("tileset", "assets/tile_grass2.png");

    //===========================================================================

    //создаем пустую сцену
    Scene scene;
    // камера
    Camera2D camera(SCREEN_WIDTH, SCREEN_HEIGHT);
    camera.SetMode(CameraMode::SmothFollow);

    Tilemap tilemap(128, texManager.Get("tileset"), 14, 14); // размер тайла который будет отображаться на картинке
    
    LevelManager levelManager(scene, tilemap, camera, texManager);
    levelManager.AddLevel({"levels/level1.csv", Vec2{150.0f, 150.0f}, 1, 
        {
            {"box", Vec2{500.0f, 300.0f}, true},
            {"box", Vec2{1500.0f, 400.0f}, true}
        }
    });
    levelManager.AddLevel({"levels/level2.csv", Vec2{200.0f, 300.0f}, 1,
        {
            {"box", Vec2{350.0f, 250.0f}, true}
        }
    });

    // указатель на игрока
    GameObject* player = nullptr;

    // Лямбда для создания игрока и привязки камеры после загрузки уровня
    auto spawnPlayer = [&]() {
        Vec2 spawn = levelManager.GetCurrentSpawnPoint();
        auto p = std::make_unique<AnimatedGameObject>(spawn.x, spawn.y, texManager.Get("player_anim"), 58, 70, 4, 0.1f);
        player = scene.AddObject(std::move(p));
        camera.SetTarget(&player->position, player->width, player->height);
    };

    // 5. Загрузка стартового уровня (индекс 0 -> level1.csv)
    if (levelManager.LoadLevel(0)) {
        spawnPlayer();
    }
    else {
        std::cerr << "Critical Error: Could not load initial level!\n";
        return -1;
    }

    bool nWasPressed = false;
    bool rWasPressed = false;

    // Главный цикл
    while (window.IsRunning()) {
        // Обработка ввода
        window.ProcessEvents();

        // 2. Обновление логики (здесь будет Update)
        float dt = window.GetDeltaTime();

        // Переключение уровней (срабатывает 1 раз при нажатии)
        bool nPressed = Input::IsKeyHeld(SDL_SCANCODE_N);
        if (nPressed && !nWasPressed) {
            if (levelManager.LoadNextLevel()) {
                spawnPlayer();
            }
        }
        nWasPressed = nPressed;

        // Рестарт текущего уровня
        bool rPressed = Input::IsKeyHeld(SDL_SCANCODE_R);
        if (rPressed && !rWasPressed) {
            if (levelManager.ReloadCurrentLevel()) {
                spawnPlayer();
            }
        }
        rWasPressed = rPressed;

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

        // рисуем карту тайлов
        tilemap.Draw(&renderer, &camera);

        //Отрисовка персонажей и обектов
        scene.Draw(&renderer, &camera);

        renderer.Present(); // Выводим новый кадр на экран

        // 4. Конец кадра
        window.Tick();
    }

    std::cout << "Engine shut down successfully.\n";
    return 0;
}