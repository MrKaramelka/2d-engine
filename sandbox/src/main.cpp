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
#include "EventManager.h"
#include "GameEvents.h"
#include "DamageSystem.h"
#include "PlayerController.h"
#include "AISystem.h"
#include "CombatSystem.h"
#include "MovementSystem.h"
#include "InteractionSystem.h"
#include "TriggerSystem.h"
#include "HealthBarSystem.h"
#include "AnimationSystem.h"
#include <filesystem>
#include <system_error>
#include <SDL_filesystem.h>
#include <Camera2D.h>
#include <iostream>
#include <cmath>
#include <algorithm>

int main(int argc, char* argv[]) {

    const int SCREEN_WIDTH = 1280;
    const int SCREEN_HEIGHT = 720;

    Window window("2D Engine - Egor", SCREEN_WIDTH, SCREEN_HEIGHT);

    //==================================================================
    // Получаем абсолютный путь к каталогу приложения
    char* basePath = SDL_GetBasePath();

    // Проверяем возможность определения каталога
    if (!basePath) {

        std::cerr << "Failed to get application path: "
                << SDL_GetError() << '\n';

        return 1;
    }

    // Устанавливаем рабочий каталог приложения
    std::error_code pathError;

    std::filesystem::current_path(
        std::filesystem::u8path(basePath),
        pathError
    );

    // Освобождаем память, выделенную SDL
    SDL_free(basePath);

    // Проверяем успешность изменения каталога
    if (pathError) {

        std::cerr << "Failed to set working directory: "
                << pathError.message() << '\n';

        return 1;
    }
    //==================================================================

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
    //=================Система событий====================
    EventManager events;

    // Система управления анимациями
    AnimationSystem animationSystem;
    //====================================================
    // Система управления боевыми действиями
    CombatSystem combatSystem;

    //==================события на урон===========================
    events.Subscribe<DamageEvent>(
        [&](const DamageEvent& event) {

            Vec2 center{
                event.target.position.x +
                    event.target.width / 2.0f,

                event.target.position.y +
                    event.target.height / 2.0f
            };

            hitEmitter.Emit(
                particles,
                center,
                15
            );
        }
    );

    events.Subscribe<DamageEvent>(
        [](const DamageEvent& event) {

            std::cout << "Damage: "
                    << event.amount
                    << " | HP: "
                    << event.remainingHealth
                    << '\n';
        }
    );
    // Запуск анимации при успешном начале атаки
    events.Subscribe<AttackStartedEvent>(
        [&](const AttackStartedEvent& event) {

            // Пока анимация атаки настроена только у игрока
            if (&event.attacker != player) {
                return;
            }

            // Запускаем направленную анимацию атаки
            animationSystem.PlayDirectional(
                event.attacker,
                "attack_",
                event.target,
                true
            );
        }
    );
    //===================событие на гибель================================
    events.Subscribe<EntityDiedEvent>(
        [&](const EntityDiedEvent& event) {

            // Игрок остаётся в сцене при проигрыше
            if (&event.target != player) {

                combatSystem.QueueDefeated(
                    event.target
                );
            }
        }
    );
    //==========================звук=======================
    events.Subscribe<InteractionEvent>(
        [&](const InteractionEvent& event) {

            if (event.action == "door_open") {
                audio.PlaySound("door_open");
            }
        }
    );
    //=====================подбор предметов==========================
    events.Subscribe<PickupCollectedEvent>(
        [](const PickupCollectedEvent& event) {

            std::cout << "Picked up: "
                    << event.id << '\n';
        }
    );
    //===============переход между уровнями======================
    events.Subscribe<LevelTransitionEvent>(
        [&](const LevelTransitionEvent& event) {

            transitionEmitter.Emit(
                particles,
                event.position,
                60
            );

            audio.PlaySound("level_transition");
        }
    );
    //==========================================================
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

        events.Emit(InteractionEvent{
            obj,
            "door_open"
        });

        return true;
    };

    TriggerZone trapZone({640, 288, 96, 72});
    constexpr int trapDamage = 15;

    // Система обработки интерактивных тайлов и зон
    TriggerSystem triggerSystem;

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

        config.collider = ColliderConfig{
            8,
            32,
            40,
            24
        };

        config.collider->layer = 1u << 1;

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
        // Очищаем очередь удаления при загрузке уровня
        combatSystem.ClearDefeated();
        //========частицы=============
        particles.Clear();
        distanceSinceDust = 0.0f;
        //============ловушка=========
        // Восстанавливаем активность ловушки
        trapZone.SetEnabled(true);

        // Сбрасываем контакты всех триггерных зон
        triggerSystem.ResetContacts();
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

        playerConfig.collider = ColliderConfig{
            9,     // offsetX
            42,    // offsetY
            40,    // width
            28     // height
        };

        playerConfig.collider->layer = 1u << 1;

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
        // Настройки направленной анимации атаки
        DirectionalAnimationConfig attackAnimationConfig;

        attackAnimationConfig.prefix = "attack_";
        attackAnimationConfig.frameCount = 4;
        attackAnimationConfig.frameDuration = 0.08f;
        attackAnimationConfig.loop = false;

        // Регистрируем анимации атаки игрока
        animationSystem.AddDirectionalAnimations(
            *p,
            texManager.Get("player_attack"),
            attackAnimationConfig
        );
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

            events.Emit(LevelTransitionEvent{
                levelManager.GetCurrentLevelIndex(),
                center
            });
        }
    };

    // 5. уровень загрузить при нажатии на кнопку play

    //===============Аудио-фон==============
    audio.PlayMusic("assets/audio/exploration.wav");
    //============Триггеры===========

    // Флаг запроса перехода между уровнями
    bool tileRequestedNextLevel = false;

    // Регистрируем тайл выхода с текущего уровня
    triggerSystem.RegisterTileRule(

        [&](const TileCell& cell) {

            return cell.id ==
                levelManager.GetCurrentExitTileID();
        },

        [&](GameObject&, const TileCell&) {

            // Запрашиваем переход после обработки триггеров
            tileRequestedNextLevel = true;
        }
    );
    // Регистрируем тайл шипов
    triggerSystem.RegisterTileHandler(
        SPIKE_TILE_ID,

        [&](GameObject& actor, const TileCell&) {

            // Наносим урон сущности, наступившей на шипы
            DamageSystem::ApplyDamage(
                actor,
                spikeDamaga,
                events
            );
        }
    );
    // Регистрируем ловушку второго уровня
    triggerSystem.RegisterZone(
        trapZone,
        1,

        [&](GameObject& actor) {

            // Наносим урон при входе в активную ловушку
            DamageSystem::ApplyDamage(
                actor,
                trapDamage,
                events
            );
        }
    );
    //=================Управление игроком=================

    PlayerControlConfig controlConfig;

    controlConfig.speed = 200.0f;

    PlayerController playerController(controlConfig);
    //=================управление исусственным интелектом====
    AISystem aiSystem;
    //=====================================================
    //=======Система физического перемещения объектов========
    MovementSystem movementSystem;
    //=======================================================
    // Система взаимодействия с игровыми объектами
    InteractionSystem interactionSystem;

    // Регистрируем предметы инвентаря
    interactionSystem.RegisterInventoryItem("key");

    interactionSystem.RegisterInventoryItem("coin");

    // Регистрируем аптечку с пользовательским поведением
    interactionSystem.RegisterPickupHandler(
        "medkit",

        [medkitHeal](GameObject& collector, const Pickup&) {

            // Получаем компонент здоровья сущности
            auto* health =
                collector.GetComponent<Health>();

            // Если здоровья нет, подобрать аптечку нельзя
            if (!health) {
                return false;
            }

            // Восстанавливаем здоровье
            return health->Heal(medkitHeal);
        }
    );
    //=================Отображение здоровья=================

    HealthBarSystem healthBarSystem;

    // Настройки полоски здоровья игрока
    HealthBarConfig playerHealthBarConfig;

    playerHealthBarConfig.width = 160;
    playerHealthBarConfig.height = 14;

    // Настройки полосок здоровья остальных сущностей
    HealthBarConfig worldHealthBarConfig;

    worldHealthBarConfig.height = 6;
    worldHealthBarConfig.offsetY = -10;
    //=======================================================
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

        playerController.BeginFrame(); // очищает нажатие кнопок

        if(!window.ProcessEvents([&](const SDL_Event& event) {
            if (event.type == SDL_KEYDOWN && 
                event.key.repeat == 0 &&
                event.key.keysym.scancode == SDL_SCANCODE_P) {
                    pauseRequested = true;
            }
            if (stateAtStart == GameState::Playing) {

                playerController.HandleEvent(event);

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
            // Обрабатываем взаимодействия игрока
            interactionSystem.HandlePressedKeys(
                scene,
                *player,
                playerController.GetPressedKeys()
            );
            //рестарт
            if (restartRequested && levelManager.ReloadCurrentLevel()) {
                spawnPlayer(maxHealth);
            }

            auto& playerHealth = *player->GetComponent<Health>();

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

            //управление персонажем
            playerController.Update(*player);
            //==================сохраняем предыдущую позицию игрока========================
            // Сохраняем тайл до перемещения игрока
            TileCell previousCell = triggerSystem.GetCell(tilemap,*player);
            Vec2 previousPosition = player->position;

            //=====Обновляем искусственный интеллект всех сущностей====
            aiSystem.Update(
                scene,
                factionManager,
                tilemap.GetWorldWidth(),
                tilemap.GetWorldHeight(),
                dt,
                player
            );
            // Физическое перемещение всех объектов
            movementSystem.Update(scene, dt);
            // ==========обновление сцены=================
            scene.Update(dt);

            // Обновление анимаций игровых объектов
            animationSystem.Update(scene, dt);
            //==============обновление частиц======================
            particles.Update(dt);

            //==============Проверяем подбор игровых предметов===============
            interactionSystem.TryCollectPickup(scene,*player,events);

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
            //==================Атака игрока====================

            // Проверяем запрос атаки от контроллера игрока
            if (playerController.IsAttackRequested()) {

                combatSystem.TryAttackNearest(
                    *player,
                    scene,
                    factionManager,
                    events
                );
            }

            //==================Атака NPC=======================

            // Обрабатываем атаки сущностей под управлением ИИ
            combatSystem.UpdateAI(
                scene,
                factionManager,
                events,
                player
            );

            //==================Удаление сущностей==============

            // Удаляем объекты после завершения всех атак
            combatSystem.RemoveDefeated(scene);
            //=====================================================

            //==================Обработка триггеров==================

            // Сбрасываем запрос перехода текущего кадра
            tileRequestedNextLevel = false;

            // Проверяем вход игрока в триггерные зоны
            if (!playerHealth.IsDead()) {

                triggerSystem.UpdateZones(
                    *player,
                    levelManager.GetCurrentLevelIndex()
                );
            }

            // Проверяем вход на интерактивный тайл
            if (!playerHealth.IsDead()) {

                triggerSystem.UpdateTile(
                    *player,
                    tilemap,
                    previousCell
                );
            }

            // Проверяем состояние игрока после обработки триггеров
            if (playerHealth.IsDead()) {

                gameStates.SetState(GameState::GameOver);
            }

            // Выполняем запрошенный переход между уровнями
            else if (tileRequestedNextLevel) {

                goToNextLevel();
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

            // Отображение коллайдеров в режиме отладки
            if (Input::IsKeyHeld(SDL_SCANCODE_F3)) {
                scene.DrawColliders(&renderer, &camera);
            }
        }

        if (drawState == GameState::Playing) {
            auto& inventory = *player->GetComponent<Inventory>();

            fpsLabel.Draw(12, 12);
            levelLabel.Draw(12, 40);
            //=================Здоровье объектов=================

            // Отображаем здоровье сущностей в игровом мире
            healthBarSystem.DrawWorld(
                scene,
                renderer,
                camera,
                player,
                worldHealthBarConfig
            );

            // Отображаем здоровье игрока в интерфейсе
            healthBarSystem.DrawScreen(
                *player,
                renderer,
                12,
                70,
                playerHealthBarConfig
            );
            //=============================================================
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