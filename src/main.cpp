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
#include "Pickup.h"
#include "Inventory.h"
#include "Interactable.h"
#include "Health.h"
#include "AIController.h"
#include "Combat.h"
#include "TriggerZone.h"
#include "ParticleSystem.h"
#include "EntityFactory.h"
#include "Faction.h"
#include "FactionManager.h"
#include <Camera2D.h>
#include <iostream>
#include <cmath>
#include <algorithm>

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

    texManager.Load("player_anim", "assets/texture/player_mini_anim.png");
    texManager.Load("player_attack", "assets/texture/player_attack.png");
    texManager.Load("box", "assets/texture/box (3).png");
    texManager.Load("tileset", "assets/texture/tile_grass2.png");
    texManager.Load("medkit", "assets/texture/medkit.png");
    const bool hasClosedDoorTexture = texManager.Load("door_closed", "assets/texture/door_closed.png");
    texManager.Load("door_open", "assets/texture/door_open.png");
    texManager.Load("coin", "assets/texture/coin.png");
    texManager.Load("key", "assets/texture/key.png");
    texManager.Load("trap_active", "assets/texture/trap_active.png");
    texManager.Load("trap_inactive", "assets/texture/trap_inactive.png");
    texManager.Load("zombie_anim", "assets/texture/zombie_walk.png");

    //==========================Текст=================================
    TextLabel fpsLabel(renderer, "assets/fonts/DejaVuSansMono.ttf", 20);
    fpsLabel.SetText("FPS: --");

    float fpsElapsed = 0.0f;
    int fpsFrames = 0;

    TextLabel levelLabel(renderer, "assets/fonts/DejaVuSansMono.ttf", 20);

    TextLabel inventoryLabel(renderer, "assets/fonts/DejaVuSansMono.ttf", 20);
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
    //===============================частицы==================================
    // пыль
    ParticleSystem particles(1000);

    ParticleEmitterConfig dustConfig;

    dustConfig.color = {185, 164, 125, 210};
    dustConfig.minSpeed = 15.0f;
    dustConfig.maxSpeed = 45.0f;
    dustConfig.minLifetime = 0.2f;
    dustConfig.maxLifetime = 0.5f;
    dustConfig.minSize = 3.0f;
    dustConfig.maxSize = 7.0f;

    ParticleEmitter dustEmitter(dustConfig);

    //урон
    ParticleEmitterConfig hitConfig;

    hitConfig.color = {235, 65, 50, 255};
    hitConfig.minSpeed = 50.0f;
    hitConfig.maxSpeed = 150.0f;
    hitConfig.minLifetime = 0.3f;
    hitConfig.maxLifetime = 0.7f;
    hitConfig.minSize = 4.0f;
    hitConfig.maxSize = 8.0f;

    hitConfig.acceleration = {0.0f, 80.0f};

    ParticleEmitter hitEmitter(hitConfig);

    auto emitHit = [&](const GameObject& obj) {
        Vec2 center{
            obj.position.x + obj.width / 2.0f,
            obj.position.y + obj.height / 2.0f
        };

        hitEmitter.Emit(particles, center, 15);
    };

    //переход
    ParticleEmitterConfig transitionConfig;

    transitionConfig.color = {70, 180, 255, 255};
    transitionConfig.minSpeed = 60.0f;
    transitionConfig.maxSpeed = 180.0f;
    transitionConfig.minLifetime = 0.5f;
    transitionConfig.maxLifetime = 1.2f;
    transitionConfig.minSize = 4.0f;
    transitionConfig.maxSize = 10.0f;

    ParticleEmitter transitionEmitter(transitionConfig);
    //================================================================

    // камера
    Camera2D camera(SCREEN_WIDTH, SCREEN_HEIGHT);
    camera.SetMode(CameraMode::SmothFollow);

    //==================================================================

    Tilemap tilemap(128, texManager.Get("tileset"), 14, 14); // размер тайла который будет отображаться на картинке

    //=================================================================
    GameObject* player = nullptr; // сам игрок
    //конфиги
    InteractionConfig doorConfig;

    doorConfig.key = SDL_SCANCODE_E;
    doorConfig.range = 16;
    doorConfig.width = 128;
    doorConfig.height = 128;

    doorConfig.onInteract = [&](Interactable& obj, const GameObject& actor) {
        if (!player || &actor != player) {
            return false;
        }

        auto* inventory = player->GetComponent<Inventory>();

        if (!inventory || !inventory->TryConsume("key")) {
            std::cout << "Door is locked\n";
            return false;
        }

        obj.isSolid = false;
        obj.texture = texManager.Get("door_open");
        obj.visible = obj.texture != nullptr;
        obj.interactionEnabled = false;

        audio.PlaySound("door_open");

        return true;
    };

    TriggerZone trapZone({640, 288, 96, 72});
    constexpr int trapDamage = 15;

    InteractionConfig terminalConfig;

    terminalConfig.key = SDL_SCANCODE_F;
    terminalConfig.range = 64;
    terminalConfig.width = 44;
    terminalConfig.height = 36;

    terminalConfig.onInteract = [&trapZone](Interactable&, const GameObject&) {
        trapZone.SetEnabled(!trapZone.IsEnabled());

        std::cout << (trapZone.IsEnabled() ? "Trap enabled\n" : "Trap disabled");
        
        return true;
    };

    //===============================================================================

    LevelManager levelManager(scene, tilemap, camera, texManager);
    //======================настройка команд================================
    FactionManager factionManager;

    // Игрок и монстры
    factionManager.SetRelation(
        "players",
        "monsters",
        FactionRelation::Hostile
    );

    // Охрана и монстры
    factionManager.SetRelation(
        "guards",
        "monsters",
        FactionRelation::Hostile
    );

    // Игрок и охрана
    factionManager.SetRelation(
        "players",
        "guards",
        FactionRelation::Friendly
    );
    //=========================указатель на NPC=============================

    AIConfig aiConfig;

    aiConfig.patrolPoints = {
        {420.0f, 520.0f},
        {900.0f, 520.0f}
    };

    aiConfig.patrolSpeed = 90.0f;
    aiConfig.chaseSpeed = 140.0f;
    aiConfig.detectionRange = 240.0f;
    aiConfig.stopDistance = 90.0f;
    //===========================лямбда для бота===============================

    auto makeZombieConfig = [](Vec2 position, const AIConfig& aiConfig, const std::string& faction = "monsters") {
        EntityConfig config;

        config.textureKey = "zombie_anim";
        config.fallbackTextureKey = "box";

        config.position = position;

        config.type = ObjectSpawnType::Animated;

        config.width = 56;
        config.height = 56;

        config.isSolid = true;
        config.collisionGroup = 1;

        config.animation.frameCount = 4;
        config.animation.frameDuration = 0.14f;

        // Подключаем необходимые компоненты
        config.configure = [aiConfig, faction](GameObject& object) {

            object.AddComponent<Health>(60);

            object.AddComponent<Combat>(
                AttackConfig{10, 110.0f, 1.0f}
            );

            object.AddComponent<AIController>(aiConfig);

            object.AddComponent<Faction>(faction);

        };

        return config;
    };
    //====================создание ботов======================
    EntityConfig zombie1 = makeZombieConfig(
        {392.0f, 492.0f},
        aiConfig
    );

    AIConfig secondConfig = aiConfig;

    secondConfig.patrolPoints = {
        {788.0f, 548.0f},
        {1000.0f, 548.0f}
    };

    secondConfig.chaseSpeed = 160.0f;

    EntityConfig zombie2 = makeZombieConfig(
        {760.0f, 520.0f},
        secondConfig, "guards"
    );
    //========================ящик конфиг==================================
    EntityConfig boxConfig;

    boxConfig.textureKey = "box";
    boxConfig.position = {300.0f, 400.0f};

    boxConfig.width = 64;
    boxConfig.height = 64;

    boxConfig.isSolid = true;

    boxConfig.configure = [](GameObject& object) {

        object.AddComponent<Health>(50);
    };
    //======================================================================

    levelManager.AddLevel({"levels/level1.csv", Vec2{150.0f, 150.0f}, 1, 10,
        {
            {"box", Vec2{500.0f, 300.0f}, true},
            {"box", Vec2{1500.0f, 400.0f}, true},
            {"medkit", Vec2{172.0f, 682.0f}, false, ObjectSpawnType::Pickup, "medkit"},
            zombie1,
            zombie2,
            boxConfig
        },
        {{"levels/level1_foreground.csv", TileLayerType::Foreground}}
    });

    levelManager.AddLevel({"levels/level2.csv", Vec2{200.0f, 300.0f}, 1, 10,
        {
            {hasClosedDoorTexture ? "door_closed" : "box", Vec2{350.0f, 250.0f}, true, 
                ObjectSpawnType::Interactable, "", doorConfig},
            {"key", Vec2{212.0f, 450.0f}, false, 
                ObjectSpawnType::Pickup, "key"},
            {"coin", Vec2{520.0f, 310.0f}, false, 
                ObjectSpawnType::Pickup, "coin"},
            {"box", Vec2{540.0f, 160.0f}, false, 
                ObjectSpawnType::Interactable, "", terminalConfig}
        }
    });

    // =====================указатель на игрока======================================
    
    // параметры игрока
    constexpr int maxHealth = 100;
    constexpr int medkitHeal = 30;
    constexpr int spikeDamaga = 25;
    // для звука шагов==============================
    constexpr float footstepSpacing = 96.0f;
    float distanceSinceFootstep = 0.0f;
    //=================частицы====================
    constexpr float dustSpacing = 24.0f;
    float distanceSinceDust = 0.0f;
    //=============================================
    bool wasMovementBlocked = false;
    //========================================================================
    EntityFactory entityFactory(texManager);

    // Лямбда для создания игрока и привязки камеры после загрузки уровня
    auto spawnPlayer = [&](int initialHealth) {
        //========частицы=============
        particles.Clear();
        distanceSinceDust = 0.0f;
        //============ловушка=========
        trapZone.SetEnabled(true);
        trapZone.ResetContact();
        //=========================
        EntityConfig playerConfig;

        playerConfig.textureKey = "player_anim";

        playerConfig.position =
            levelManager.GetCurrentSpawnPoint();

        playerConfig.type = ObjectSpawnType::Animated;

        playerConfig.isSolid = true;
        playerConfig.collisionGroup = 1;

        playerConfig.animation.frameWidth = 58;
        playerConfig.animation.frameHeight = 70;
        playerConfig.animation.frameCount = 4;
        playerConfig.animation.frameDuration = 0.1f;

        auto p = entityFactory.Create(playerConfig);
        //============добавляем компаненты===========================
        auto& health = p->AddComponent<Health>(maxHealth); 
        health.TakeDamage(maxHealth - initialHealth); // чтобы при переход между уровнями сохранялось хп

        p->AddComponent<Combat>(
            AttackConfig{10, 110.0f, 1.0f}
        );

        p->AddComponent<Inventory>();

        p->AddComponent<Faction>("players");
        //===============вычисление как разрезать анимацию атаки ========================
        auto* animatedPlayer = dynamic_cast<AnimatedGameObject*>(p.get());

        SDL_Texture* attackTexture = texManager.Get("player_attack");

        int attackWidth = 0;
        int attackHeight = 0;

        if (animatedPlayer && attackTexture &&
            SDL_QueryTexture(
                attackTexture,
                nullptr,
                nullptr,
                &attackWidth,
                &attackHeight
            ) == 0 &&
            attackWidth >= 4 &&
            attackHeight >= 4) {

            const char* directions[] = {
                "down",
                "up",
                "left",
                "right"
            };

            for (int row = 0; row < 4; ++row) {

                AnimationClip attackClip;

                attackClip.texture = attackTexture;
                attackClip.frameDuration = 0.08f;
                attackClip.loop = false;

                for (int col = 0; col < 4; ++col) {

                    int x = col * attackWidth / 4;
                    int y = row * attackHeight / 4;

                    int nextX = (col + 1) * attackWidth / 4;
                    int nextY = (row + 1) * attackHeight / 4;

                    attackClip.frames.push_back({
                        x,
                        y,
                        nextX - x,
                        nextY - y
                    });
                }

                animatedPlayer->GetAnimator().AddAnimation(
                    std::string("attack_") + directions[row],
                    attackClip
                );
            }
        }
        //========================================================
        player = scene.AddObject(std::move(p));
        camera.SetTarget(&player->position, player->width, player->height);
        //==================================================
        distanceSinceFootstep = 0.0f;
        wasMovementBlocked = false;

        int levelNumber = levelManager.GetCurrentLevelIndex() + 1;
        levelLabel.SetText("Level: " + std::to_string(levelNumber));
    };

    //Лямбда функция для звука по перехода между уровнями
    auto goToNextLevel = [&]() {

        int savedHealth = player->GetComponent<Health>()->GetCurrent();

        if (levelManager.LoadNextLevel()) {
            spawnPlayer(savedHealth);

            Vec2 center{
                player->position.x + player->width / 2.0f,
                player->position.y + player->height / 2.0f
            };

            transitionEmitter.Emit(particles, center, 60);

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

    // Главный цикл
    while (window.IsRunning()) {
        // Обработка ввода
        //===========================Обработка Кнопок в меню=========================================
        const GameState stateAtStart = gameStates.GetState();

        bool nextLevelClicked = false;
        bool primaryClicked = false;
        bool quitClicked = false;
        bool pauseRequested = false;

        std::vector<SDL_Scancode> interactionKeys; // массив вызовов кнопок

        if(!window.ProcessEvents([&](const SDL_Event& event) {
            if (event.type == SDL_KEYDOWN && 
                event.key.repeat == 0 &&
                event.key.keysym.scancode == SDL_SCANCODE_P) {
                    pauseRequested = true;
            }
            
            if (stateAtStart == GameState::Playing) {

                if (event.type == SDL_KEYDOWN && event.key.repeat == 0) {
                    interactionKeys.push_back(event.key.keysym.scancode);
                }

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
                spawnPlayer(maxHealth); // создаем игрока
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
        bool rPressed = Input::IsKeyHeld(SDL_SCANCODE_R);

        bool nextLevelRequested = (nPressed && !nWasPressed) || nextLevelClicked;
        bool restartRequested = rPressed & !rWasPressed;

        nWasPressed = nPressed;
        rWasPressed = rPressed;

        if (stateAtStart == GameState::Playing && gameStates.GetState() == GameState::Playing) {
            if (nextLevelRequested) {
                goToNextLevel();
            }
            //взаимодействие с обектами
            for (SDL_Scancode key : interactionKeys) {
                scene.TryInteract(*player, key);
            }
            //рестарт
            if (restartRequested && levelManager.ReloadCurrentLevel()) {
                spawnPlayer(maxHealth);
            }

            auto& playerHealth = *player->GetComponent<Health>();

            auto& playerCombat = *player->GetComponent<Combat>();

            auto& inventory = *player->GetComponent<Inventory>();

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

            //=================Обновление ИИ=================
            for (GameObject* object :
                scene.GetObjectsWithComponent<AIController>()) {

                if (object == player) {
                    continue;
                }

                auto* health = object->GetComponent<Health>();

                if (health && health->IsDead()) {
                    continue;
                }

                auto* aiController =
                    object->GetComponent<AIController>();

                // Поиск ближайшего врага
                GameObject* target = scene.FindNearestObject(
                    *object,
                    aiController->GetSearchRange(),

                    [&](const GameObject& candidate) {

                        const auto* targetHealth =
                            candidate.GetComponent<Health>();

                        return targetHealth &&
                            !targetHealth->IsDead() &&
                            factionManager.IsHostile(
                                *object,
                                candidate
                            );
                    }
                );

                // Обновление поведения объекта
                aiController->Update(
                    *object,
                    target,
                    scene,
                    tilemap.GetWorldWidth(),
                    tilemap.GetWorldHeight(),
                    dt
                );
            }
            // ==========обновление сцены=================
            scene.Update(dt);
            //==============обновление частиц======================
            particles.Update(dt);

            //=========================поднимаем обект===============

            scene.TryCollectPickup(*player, [&](const Pickup& pickup) {
                if (pickup.GetId() == "key" || pickup.GetId() == "coin") {
                    inventory.Add(pickup.GetId());
                    return true;
                }
                if (pickup.GetId() != "medkit" || !playerHealth.Heal(medkitHeal)) {
                    return false;
                }

                std::cout << "Medkit picked up. HP: " << playerHealth.GetCurrent() << "\n";
                return true;
            });


            //===========Аудио-коллизий===================
            if (player->movementBlocked && !wasMovementBlocked) {
                audio.PlaySound("collision");
            }
            wasMovementBlocked = player->movementBlocked;
            //===============Аудио-ходьбы=======================

            float movedX = player->position.x - previousPosition.x;
            float movedY = player->position.y - previousPosition.y;
            //======================================================
            distanceSinceDust += std::hypot(movedX, movedY);

            if (distanceSinceDust >= dustSpacing) {

                Vec2 feetPosition{
                    player->position.x + player->width / 2.0f,
                    player->position.y + player->height
                };

                dustEmitter.Emit(particles, feetPosition, 5);

                distanceSinceDust = std::fmod(
                    distanceSinceDust,
                    dustSpacing
                );
            }
            //=============================================================
            distanceSinceFootstep += std::hypot(movedX, movedY);

            if (distanceSinceFootstep >= footstepSpacing) {
                audio.PlaySound("footstep");
                distanceSinceFootstep = std::fmod(distanceSinceFootstep, footstepSpacing);
            }
            //======================проверка тайлов (телепорта шипов)=================

            TileCell currentCell = getPlayerCell();

            TileAction action = GetTileEnterAction(
                previousCell,
                currentCell,
                levelManager.GetCurrentExitTileID()
            );

            //==========атака=============================
            //==================Атака игрока======================

            bool attackRequested = std::find(
                interactionKeys.begin(),
                interactionKeys.end(),
                SDL_SCANCODE_SPACE
            ) != interactionKeys.end();

            if (attackRequested && !playerHealth.IsDead()) {

                // Ищем ближайший объект, которому можно нанести урон
                GameObject* target = scene.FindNearestVisibleObject(
                    *player,
                    playerCombat.GetRange(),

                    [&](const GameObject& obj) {

                        const auto* health =
                            obj.GetComponent<Health>();

                        return health &&
                            !health->IsDead() &&
                            factionManager.CanDamage(
                                *player,
                                obj
                            );
                    }
                );

                bool attackStarted = false;

                if (target) {
                    // Атака объекта
                    auto& targetHealth = *target->GetComponent<Health>();

                    attackStarted = playerCombat.TryAttack(
                        *player,
                        *target,
                        targetHealth
                    );
                }
                else {
                    // Удар в воздух
                    attackStarted = playerCombat.TryBeginAttack();
                }

                // Запускаем анимацию успешного начала атаки
                if (attackStarted) {

                    auto* animatedPlayer =
                        dynamic_cast<AnimatedGameObject*>(player);

                    if (animatedPlayer) {

                        std::string direction =
                            animatedPlayer->GetDirection();

                        // Если есть цель, направляем удар в её сторону
                        if (target) {

                            float dx =
                                target->position.x + target->width / 2.0f -
                                (player->position.x + player->width / 2.0f);

                            float dy =
                                target->position.y + target->height / 2.0f -
                                (player->position.y + player->height / 2.0f);

                            if (std::abs(dx) > std::abs(dy)) {
                                direction = dx > 0.0f ? "right" : "left";
                            }
                            else {
                                direction = dy > 0.0f ? "down" : "up";
                            }
                        }

                        animatedPlayer->PlayAnimation(
                            "attack_" + direction,
                            true
                        );
                    }

                    // Обрабатываем последствия попадания
                    if (target) {

                        auto& targetHealth =
                            *target->GetComponent<Health>();

                        emitHit(*target);

                        std::cout << "Target HP: "
                                << targetHealth.GetCurrent()
                                << '\n';

                        // Уничтожаем объект
                        if (targetHealth.IsDead()) {
                            scene.RemoveObject(target);
                        }
                    }
                }
            }
            //==================Атака сущностей==================

            std::vector<GameObject*> defeatedObjects;

            for (GameObject* object :
                scene.GetObjectsWithComponent<AIController>()) {

                if (object == player) {
                    continue;
                }

                auto* health = object->GetComponent<Health>();

                if (health && health->IsDead()) {
                    continue;
                }

                auto* combat = object->GetComponent<Combat>();

                auto* aiController =
                    object->GetComponent<AIController>();

                if (!combat ||
                    aiController->GetState() != AIState::Chase) {
                    continue;
                }

                // Поиск доступной цели для атаки
                GameObject* target = scene.FindNearestVisibleObject(
                    *object,
                    combat->GetRange(),

                    [&](const GameObject& candidate) {

                        const auto* targetHealth =
                            candidate.GetComponent<Health>();

                        return targetHealth &&
                            !targetHealth->IsDead() &&
                            factionManager.IsHostile(
                                *object,
                                candidate
                            );
                    }
                );

                if (!target) {
                    continue;
                }

                auto& targetHealth =
                    *target->GetComponent<Health>();

                // Выполняем атаку
                if (combat->TryAttack(
                    *object,
                    *target,
                    targetHealth
                )) {

                    emitHit(*target);

                    // Запоминаем уничтоженные сущности
                    if (targetHealth.IsDead() &&
                        target != player) {

                        defeatedObjects.push_back(target);
                    }
                }
            }

            // Удаляем объекты после завершения цикла
            for (GameObject* object : defeatedObjects) {
                scene.RemoveObject(object);
            }
            //=====================================================

            if (levelManager.GetCurrentLevelIndex() == 1 &&
                !playerHealth.IsDead() &&
                trapZone.CheckEnter(player->GetCollider())) {
                playerHealth.TakeDamage(trapDamage);

                emitHit(*player);

                std::cout << "Trap! HP: " << playerHealth.GetCurrent() << '\n';
            }

            if (playerHealth.IsDead()) {
                gameStates.SetState(GameState::GameOver);
            }
            else if (action == TileAction::NextLevel) {
                goToNextLevel();
            }
            else if (action == TileAction::Spikes) {
                playerHealth.TakeDamage(spikeDamaga);

                emitHit(*player);

                std::cout << "Spike! HP: " << playerHealth.GetCurrent() << "\n";

                if (playerHealth.IsDead()) {
                    gameStates.SetState(GameState::GameOver);
                }
            }

            // обновение позиции камеры
            camera.Update(dt);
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

        //===============================отрисовка текстов на поле=====================================

        if (drawState != GameState::Menu) {
            tilemap.Draw(&renderer, &camera);
            if (levelManager.GetCurrentLevelIndex() == 1) {
                const SDL_Rect& area = trapZone.GetArea();
                const bool trapEnabled = trapZone.IsEnabled();
                SDL_Texture* trapTexture = texManager.Get(
                    trapEnabled ? "trap_active" : "trap_inactive"
                );

                if (trapTexture) {
                    renderer.DrawTexture(trapTexture, area.x, area.y, area.w, area.h, &camera);
                } else {
                    const int x = area.x - static_cast<int>(camera.position.x);
                    const int y = area.y - static_cast<int>(camera.position.y);
                    const SDL_Color color = trapEnabled
                        ? SDL_Color{180, 54, 60, 255}
                        : SDL_Color{48, 116, 88, 255};

                    renderer.DrawRect(x, y, area.w, area.h, color.r, color.g, color.b);
                }
            }
            //отрисовка сцены
            scene.Draw(&renderer, &camera);
            //отрисовка частиц
            particles.Draw(&renderer, &camera);

            //отрисовка тайлов (верхний слой)
            tilemap.DrawForeground(&renderer, &camera);
        }

        if (drawState == GameState::Playing) {
            auto& playerHealth = *player->GetComponent<Health>();
            auto& inventory = *player->GetComponent<Inventory>();

            fpsLabel.Draw(12, 12);
            levelLabel.Draw(12, 40);
            //=================Здоровье объектов=================

            for (GameObject* object :
                scene.GetObjectsWithComponent<Health>()) {

                // Здоровье игрока отображается отдельно в интерфейсе
                if (object == player) {
                    continue;
                }

                const auto* health = object->GetComponent<Health>();

                int x =
                    static_cast<int>(object->position.x) -
                    static_cast<int>(camera.position.x);

                int y =
                    static_cast<int>(object->position.y) -
                    static_cast<int>(camera.position.y) - 10;

                int filledWidth = static_cast<int>(
                    object->width * health->GetRatio()
                );

                renderer.DrawRect(
                    x, y,
                    object->width, 6,
                    52, 48, 57
                );

                renderer.DrawRect(
                    x, y,
                    filledWidth, 6,
                    220, 65, 75
                );
            }
            //===================================
            constexpr int healthBarWidth = 160;
            const int filledWidth = static_cast<int>(healthBarWidth * playerHealth.GetRatio());

            renderer.DrawRect(12, 70, healthBarWidth, 14, 52, 48, 57);
            renderer.DrawRect(12, 70, filledWidth, 14, 220, 65, 75);

            inventoryLabel.SetText(
                "Keys: " + std::to_string(inventory.Count("key")) + 
                " Coins: " + std::to_string(inventory.Count("coin"))
            );

            inventoryLabel.Draw(12, 92);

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