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
#include "TileTriggers.h"
#include "AudioManager.h"
#include "TextLabel.h"
#include "Button.h"
#include "GameStateManager.h"
#include <Camera2D.h>
#include <iostream>
#include <cmath>

int main(int argc, char* argv[]) {

    const int SCREEN_WIDTH = 1280;
    const int SCREEN_HEIGHT = 720;

    Window window("2D Engine - Egor", SCREEN_WIDTH, SCREEN_HEIGHT);

    // Создаем рендерер и передаем ему сырое окно
    Renderer renderer(window.GetNativeWindow());

    AudioManager audio;
    audio.LoadSound("door_open", "assets/audio/door_open.wav");

    audio.LoadSound("level_transition", "assets/audio/level_transition.wav");

    audio.LoadSound("footstep", "assets/audio/footstep.wav");

    audio.LoadSound("collision", "assets/audio/collision.wav");


    //===============================Аудио=====================================

    //создаем менеджер текстур
    TextureManager texManager(&renderer);

    texManager.Load("player_anim", "assets/player_mini_anim.png");
    texManager.Load("box", "assets/box (3).png");

    texManager.Load("tileset", "assets/tile_grass2.png");

    //==========================Текст=================================
    TextLabel fpsLabel(renderer, "assets/fonts/DejaVuSansMono.ttf", 20);
    fpsLabel.SetText("FPS: --");

    float fpsElapsed = 0.0f;
    int fpsFrames = 0;

    TextLabel levelLabel(renderer, "assets/fonts/DejaVuSansMono.ttf", 20);
    //==============================================================
    Button nextLevelButton(renderer, SDL_Rect{SCREEN_WIDTH - 168, 12, 156, 42}, "Next level");

    GameStateManager gameStates;

    const int menuX = SCREEN_WIDTH / 2;
    const int menuY = SCREEN_HEIGHT / 2;

    TextLabel screenTitle(renderer, "assets/fonts/DejaVuSansMono.ttf", 32);

    Button primaryButton(
        renderer, SDL_Rect{menuX - 78, menuY - 10, 156, 42}, "Play"
    );
    Button quitButton(
        renderer, SDL_Rect{menuX - 78, menuY + 46, 156, 42}, "Quit"
    );

    //===================================================================
    //создаем пустую сцену
    Scene scene;
    // камера
    Camera2D camera(SCREEN_WIDTH, SCREEN_HEIGHT);
    camera.SetMode(CameraMode::SmothFollow);

    Tilemap tilemap(128, texManager.Get("tileset"), 14, 14); // размер тайла который будет отображаться на картинке
    
    LevelManager levelManager(scene, tilemap, camera, texManager);
    levelManager.AddLevel({"levels/level1.csv", Vec2{150.0f, 150.0f}, 1, 10,
        {
            {"box", Vec2{500.0f, 300.0f}, true},
            {"box", Vec2{1500.0f, 400.0f}, true}
        }
    });
    levelManager.AddLevel({"levels/level2.csv", Vec2{200.0f, 300.0f}, 1, 10,
        {
            {"box", Vec2{350.0f, 250.0f}, true, ObjectSpawnType::Door}
        }
    });

    // указатель на игрока
    GameObject* player = nullptr;

    constexpr float footstepSpacing = 96.0f;
    float distanceSinceFootstep = 0.0f;

    bool wasMovementBlocked = false;

    // Лямбда для создания игрока и привязки камеры после загрузки уровня
    auto spawnPlayer = [&]() {
        Vec2 spawn = levelManager.GetCurrentSpawnPoint();
        auto p = std::make_unique<AnimatedGameObject>(spawn.x, spawn.y, texManager.Get("player_anim"), 58, 70, 4, 0.1f);
        player = scene.AddObject(std::move(p));
        camera.SetTarget(&player->position, player->width, player->height);
        distanceSinceFootstep = 0.0f;
        wasMovementBlocked = false;

        int levelNumber = levelManager.GetCurrentLevelIndex() + 1;
        levelLabel.SetText("Level: " + std::to_string(levelNumber));
    };

    //Лямбда функция для звука по перехода между уровнями
    auto goToNextLevel = [&]() {
        if (levelManager.LoadNextLevel()) {
            spawnPlayer();
            audio.PlaySound("level_transition");
        }
    };

    // 5. уровень загрузить при нажатии на кнопку play

    //===============Аудио-фон==============
    audio.PlayMusic("assets/audio/exploration.wav");
    //==================================

    auto getPlayerCell = [&]() {
        float centerX = player->position.x + player->width / 2.0f;
        float centerY = player->position.y + player->height / 2.0f;
        return tilemap.GetCellAt(centerX, centerY);
    };
    //N
    bool nWasPressed = false;
    // R
    bool rWasPressed = false;
    //E
    bool eWasPressed = false;

    // Главный цикл
    while (window.IsRunning()) {
        // Обработка ввода
        //===========================Обработка Кнопок в меню=========================================
        const GameState stateAtStart = gameStates.GetState();

        bool nextLevelClicked = false;
        bool primaryClicked = false;
        bool quitClicked = false;
        bool pauseRequested = false;

        if(!window.ProcessEvents([&](const SDL_Event& event) {
            if (event.type == SDL_KEYDOWN && 
                event.key.repeat == 0 &&
                event.key.keysym.scancode == SDL_SCANCODE_P) {
                    pauseRequested = true;
            }

            if (stateAtStart == GameState::Playing) {
                if (nextLevelButton.HandleEvent(event)) {
                    nextLevelClicked = true;
                }
            }
            else {
                if (primaryButton.HandleEvent(event)) {
                    primaryClicked = true;
                }
                if (quitButton.HandleEvent(event)) {
                    quitClicked = true;
                }
            }
        })) {
            break;
        }

        if (quitClicked) {
            break;
        }

        if (stateAtStart == GameState::Playing && pauseRequested) {
            gameStates.SetState(GameState::Pause);
        }
        else if (stateAtStart == GameState::Pause && (pauseRequested || primaryClicked)) {
            gameStates.SetState(GameState::Playing);
        }
        else if (primaryClicked && (stateAtStart == GameState::Menu || stateAtStart == GameState::GameOver)) {
            bool loaded = stateAtStart == GameState::Menu ? levelManager.LoadLevel(0) : levelManager.ReloadCurrentLevel();
            
            if (loaded) {
                spawnPlayer();
                gameStates.SetState(GameState::Playing);
            }
            else {
                std::cerr << "Could not start level\n";
            }
        }

        //===============================================================================================================

        // 2. Обновление логики (здесь будет Update)
        float dt = window.GetDeltaTime();

        //=======================Отображение fps===================================
        if (dt > 0.0f) {
            fpsElapsed += dt;
            ++fpsFrames;

            if (fpsElapsed >= 0.25f) {
                int fps = static_cast<int>(fpsFrames / fpsElapsed + 0.5f);
                fpsLabel.SetText("FPS: " + std::to_string(fps));
                fpsElapsed = 0.0f;
                fpsFrames = 0;
            }
        }
        // =============================функционал кнопок===========================
        // Переключение уровней (срабатывает 1 раз при нажатии)
        bool nPressed = Input::IsKeyHeld(SDL_SCANCODE_N);
        bool ePressed = Input::IsKeyHeld(SDL_SCANCODE_E);
        bool rPressed = Input::IsKeyHeld(SDL_SCANCODE_R);

        bool nextLevelRequested = (nPressed && !nWasPressed) || nextLevelClicked;
        bool interactRequested = ePressed && !eWasPressed;
        bool restartRequested = rPressed & !rWasPressed;

        nWasPressed = nPressed;
        eWasPressed = ePressed;
        rWasPressed = rPressed;

        if (stateAtStart == GameState::Playing && gameStates.GetState() == GameState::Playing) {
            if (nextLevelRequested) {
                goToNextLevel();
            }
            //дверь
            if (interactRequested && scene.TryInteract(*player)) {
                std::cout << "Door opened\n";
                audio.PlaySound("door_open");
            }
            //рестарт
            if (restartRequested && levelManager.ReloadCurrentLevel()) {
                spawnPlayer();
            }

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
            // звук ходьбы
            //==================Аудио-логика========================
            TileCell previousCell = getPlayerCell();
            Vec2 previousPosition = player->position;

            //объект сам изменяет скорость
            // ==========обновление сцены=================
            scene.Update(dt);
            //===========Аудио-коллизий===================
            if (player->movementBlocked && !wasMovementBlocked) {
                audio.PlaySound("collision");
            }
            wasMovementBlocked = player->movementBlocked;
            //===============Аудио-ходьбы=======================

            float movedX = player->position.x - previousPosition.x;
            float movedY = player->position.y - previousPosition.y;
            distanceSinceFootstep += std::hypot(movedX, movedY);

            if (distanceSinceFootstep >= footstepSpacing) {
                audio.PlaySound("footstep");
                distanceSinceFootstep = std::fmod(distanceSinceFootstep, footstepSpacing);
            }
            //=====================================================

            TileCell currentCell = getPlayerCell();

            TileAction action = GetTileEnterAction(
                previousCell,
                currentCell,
                levelManager.GetCurrentExitTileID()
            );

            if (action == TileAction::NextLevel) {
                goToNextLevel();
            }
            else if (action == TileAction::Spikes) {
                std::cout << "Spikes: row=" << currentCell.row << ", col=" << currentCell.col << '\n';
            }
        }
        
        // обновение позиции камеры
        camera.Update(dt);

        if (Input::IsKeyHeld(SDL_SCANCODE_F9)) {
            gameStates.SetState(GameState::GameOver);
        }

        // 3. Отрисовка графики 

        const GameState drawState = gameStates.GetState();

        if (drawState != stateAtStart) {
            nextLevelButton.CancelPress();
            primaryButton.CancelPress();
            quitButton.CancelPress();
        }

        //очитска кадра
        renderer.Clear();

        if (drawState != GameState::Menu) {
            tilemap.Draw(&renderer, &camera);
            scene.Draw(&renderer, &camera);
        }

        if (drawState == GameState::Playing) {
            fpsLabel.Draw(12, 12);
            levelLabel.Draw(12, 40);
            nextLevelButton.Draw(renderer);
        }
        else {
            switch (drawState) {
                case GameState::Menu:
                    screenTitle.SetText("2D Engine");
                    primaryButton.SetText("Play");
                    break;
                case GameState::Pause:
                    screenTitle.SetText("Paused");
                    primaryButton.SetText("Resume");
                    break;
                case GameState::GameOver:
                    screenTitle.SetText("Game Over");
                    primaryButton.SetText("Retry");
                    break;
            }

            renderer.DrawRect(menuX - 180, menuY - 102, 360, 214, 30, 32, 54);

            screenTitle.Draw(menuX - 88, menuY - 74);
            primaryButton.Draw(renderer);
            quitButton.Draw(renderer);
        }

        renderer.Present(); // Выводим новый кадр на экран

        // 4. Конец кадра
        window.Tick();
    }

    std::cout << "Engine shut down successfully.\n";
    return 0;
}