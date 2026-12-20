#pragma once
#include "Application.h"
#include "AnimatedGameObject.h"
#include "AnimationSystem.h"
#include "AIController.h"
#include "AISystem.h"
#include "Combat.h"
#include "CombatSystem.h"
#include "DamageSystem.h"
#include "GameEvents.h"
#include "FactionManager.h"
#include "Health.h"
#include "HealthBarSystem.h"
#include "Inventory.h"
#include "Interactable.h"
#include "InteractionSystem.h"
#include "MovementSystem.h"
#include "ParticleSystem.h"
#include "Physics.h"
#include "Tilemap.h"
#include "QuestCommon.h"
#include <vector>

namespace ember {
// Игровая сцена одной главы. Реализация разделена по подсистемам.
class QuestScene : public GameScene {
    // Состояние кампании и камера текущей главы.
    Campaign& campaign;
    int level;
    Labels labels;
    std::unique_ptr<Tilemap> map;
    Camera2D camera{W, H};

    // Системы движка, используемые игровой сценой.
    MovementSystem movement;
    AISystem ai;
    AnimationSystem animations;
    InteractionSystem interaction;
    FactionManager factions;
    EventManager events;
    CombatSystem defeated;
    HealthBarSystem bars;
    ParticleSystem particles{700};
    ParticleEmitter sparks{ParticleEmitterConfig{{255, 192, 103, 255}, 40, 150, .25f, .6f, 3, 7, {0, 20}}};
    ParticleEmitter wounds{ParticleEmitterConfig{{239, 80, 74, 255}, 50, 120, .2f, .45f, 3, 6, {0, 20}}};

    // Ссылки на объекты, которыми владеет Scene.
    GameObject* player = nullptr;
    Interactable* gate = nullptr;
    Interactable* bonusGate = nullptr;
    GameObject* exit = nullptr;
    std::vector<Enemy> enemies;
    std::vector<Trap> traps;
    std::vector<std::uint64_t> dead, villagers, merchants;

    // Таймеры интерфейса, эффектов и игровых состояний.
    std::string message;
    float messageTime = 0, clock = 0, hazardCooldown = 0, slash = 0;
    Vec2 slashTarget{};
    bool paused = false, inventoryOpen = false, gameOver = false, seal = false, bossDead = false,
         debug = false, transitioning = false;
    int testFrames = 0;

    // Количество ключей в инвентаре.
    int Keys() const;

    // Доступ к текущему прогрессу кампании.
    Progress& CurrentProgress();

    // Показ сообщения игроку на несколько секунд.
    void Notify(std::string text, float seconds = 3);

    // Создание объекта окружения с необязательным коллайдером.
    GameObject* Prop(EngineContext& c, const std::string& tex, int x, int y, int w, int h, bool solid = false,
                     int layer = 1, SDL_Rect collider = {});

    // Создание подбираемого предмета в мировых координатах.
    void PickupAt(EngineContext& c, const std::string& id, Vec2 center);

    // Размещение предмета по координатам тайла.
    void Loot(EngineContext& c, const std::string& id, int x, int y);

    // Создание анимированного персонажа и его коллайдера.
    AnimatedGameObject* Actor(EngineContext& c, const std::string& sprite, int x, int y, int size);

    // Создание противника с компонентами здоровья, боя и ИИ.
    void EnemyAt(EngineContext& c, const std::string& type, int x, int y, int hp, int atk, bool boss = false);

    // Проверяет полную область спрайта при спавне, а не только центр тайла.
    bool SpawnCellClear(Site cell, int size);

    // Поиск ближайшей свободной клетки.
    Site FindSpawnCell(Site requested, int size);

    // Патруль строится по свободным направлениям с возвратом в исходную точку.
    std::vector<Vec2> PatrolPoints(const GameObject& actor, int distance);

    // Безопасное размещение декорации.
    void Decor(EngineContext& c, const std::string& texture, Site site, int width, int height,
               bool solid = false, SDL_Rect collider = {});

    // Мирное животное с простым патрулём.
    void Animal(EngineContext& c, Site site, const std::string& sprite);

    // Наполнение отдельных локаций — см. QuestLevels.cpp.

    // Размещает объекты, животных и противников равнин.
    void BuildPlains(EngineContext& c);

    // Создает здания, жителей и противников города.
    void BuildTown(EngineContext& c);

    // Наполняет замок ловушками и усиленными противниками.
    void BuildCastle(EngineContext& c);

    // Создает окружение логова, демонов и финального босса.
    void BuildLair(EngineContext& c);

    // Создание мирного жителя, который патрулирует улицу.
    void Villager(EngineContext& c, int x, int y, bool merchant = false);

    // Создание запертой двери: открытие расходует один ключ.
    Interactable* Door(EngineContext& c, Site cell, bool main);

    // Создание запертой двери вместе с единственным ключом.
    Interactable* DoorWithKey(EngineContext& c, Site door, Site key, bool main);

    // Размещение периодической ловушки.
    void TrapAt(EngineContext& c, int x, int y, float phase);

    // Проверка активной фазы ловушки.
    bool Active(const Trap& t) const;

    // Объединение соседних тайлов стен в коллайдеры для ускорения поиска пути.
    void Walls();

    // Регистрация обработчиков предметов и событий боя.
    void RegisterItems(EngineContext& c);

    // Наполнение карты предметами, декорациями и персонажами.
    void MakeWorld(EngineContext& c);

    // Применение лечебного зелья.
    void Heal(EngineContext& c);

    // Атака ближайшего видимого враждебного объекта.
    void Attack(EngineContext& c);

    // Проверка атак противников с учетом дальности, брони и препятствий.
    void EnemyAttacks();

    // Безопасное удаление погибших сущностей после обработки событий.
    void RemoveDead();

    // Переход между главами при выполнении условий.
    void Advance(EngineContext& c);

    // Взаимодействие с дверями, выходом и горожанами.
    void Interact(EngineContext& c);

    // Отрисовка здоровья, инвентаря, мини-карты и подсказок.
    void HUD(EngineContext& c);

    // Отрисовка паузы, экипировки и экрана поражения.
    void Overlay(EngineContext& c);

    // Проверка доступности клетки по сетке с учетом коллайдеров.
    bool Reach(Vec2 from, Vec2 to);

    // Запись результата проверки в журнал тестов.
    void TestCheck(bool ok, const std::string& text);

    // Подбор предмета в режиме автоматической проверки.
    void TestCollect(const std::string& id);

    // Автоматическая проверка игровой логики каждой главы.
    void RunTests(EngineContext& c);

  public:
    // Создание сцены конкретной главы.
    QuestScene(Campaign& run, int n);

    // Загрузка карты и начальная настройка главы.
    void OnEnter(EngineContext& c) override;

    // Обновление игровой логики в течение кадра.
    void OnUpdate(EngineContext& c, float dt) override;

    // Отрисовка мира, эффектов и интерфейса.
    void OnRender(EngineContext& c) override;
};
} // namespace ember
