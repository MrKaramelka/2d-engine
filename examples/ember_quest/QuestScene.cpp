#include "QuestScene.h"
#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace ember {
// Количество ключей в инвентаре.
int QuestScene::Keys() const {
    return player->GetComponent<Inventory>()->Count("key");
}

// Доступ к текущему прогрессу кампании.
Progress& QuestScene::CurrentProgress() {
    return campaign.current;
}

// Показ сообщения игроку на несколько секунд.
void QuestScene::Notify(std::string text, float seconds) {
    message = std::move(text);
    messageTime = seconds;
}

// Переход между главами при выполнении условий.
void QuestScene::Advance(EngineContext& c) {
    if (!seal) {
        Notify("Для перехода нужна печать из запертой комнаты.");
        return;
    }

    // В финальной главе также требуется победить дракона.
    if (level == 3 && !bossDead) {
        Notify("Победи дракона!");
        return;
    }

    // Восстанавливаем часть здоровья перед переходом.
    CurrentProgress().hp = std::min(MAX_HP, player->GetComponent<Health>()->GetCurrent() + 45);
    Sound(c, "victory_sound");
    transitioning = true;

    // Последняя глава ведет на экран победы, остальные — на следующую карту.
    if (level == 3) {
        campaign.finished = true;
        c.scenes.Request("victory");
    } else {
        campaign.level = level + 1;
        campaign.checkpoint = CurrentProgress();
        c.scenes.Request(LevelKey(level + 1));
    }
}

// Взаимодействие с дверями, выходом и горожанами.
void QuestScene::Interact(EngineContext& c) {
    if (interaction.TryInteract(world, *player, SDL_SCANCODE_E)) {
        return;
    }

    // Проверяем, находится ли игрок рядом с выходом.
    if (Dist(Center(*player), Center(*exit)) < 90) {
        Advance(c);
        return;
    }

    // Взаимодействие с ближайшим жителем или покупка зелья.
    for (auto id : villagers) {
        if (auto* n = world.FindByID(id); n && Dist(Center(*n), Center(*player)) < 85) {
            if (std::find(merchants.begin(), merchants.end(), id) != merchants.end()) {
                if (CurrentProgress().coins >= 5) {
                    CurrentProgress().coins -= 5;
                    ++CurrentProgress().potions;
                    Sound(c, "pickup_sound");
                    Notify("Торговец: зелье за 5 монет!");
                } else {
                    Notify("Торговец: зелье стоит 5 монет.");
                }
            } else {
                Notify("Житель: берегись разбойников за южными воротами!", 5);
            }

            return;
        }
    }

    Notify("Подойди к двери, вратам или жителю.", 2);
}

// Создание сцены конкретной главы.
QuestScene::QuestScene(Campaign& run, int n) : campaign(run), level(n) {
}

// Загрузка карты и начальная настройка главы.
void QuestScene::OnEnter(EngineContext& c) {
    map = std::make_unique<Tilemap>(T, Tex(c, "terrain"), 32, 32);
    if (!map->LoadFromFile(
            c.resources.Resolve(Asset("level" + std::to_string(level + 1) + ".csv")).u8string())) {
        throw std::runtime_error("Map load failed");
    }

    // Настраиваем сортировку отрисовки, куллинг и камеру.
    world.SetYSort(true);
    world.SetRenderCulling(true);
    camera.SetMode(CameraMode::SmothFollow);
    camera.SetSmooth(9);
    map->ApplyBoundsToCamera(camera);

    // Создаем коллайдеры карты и игрока с его компонентами.
    Walls();
    player = Actor(c, "hero", 3, 16, 52);
    player->AddComponent<Health>(MAX_HP);
    player->AddComponent<Inventory>();
    player->AddComponent<Faction>("hero");
    player->AddComponent<Combat>(AttackConfig{1, 100, .42f});

    // Устанавливаем взаимную враждебность игрока и монстров и восстанавливаем здоровье.
    factions.SetRelation("monster", "hero", FactionRelation::Hostile);
    factions.SetRelation("hero", "monster", FactionRelation::Hostile);
    player->GetComponent<Health>()->TakeDamage(MAX_HP - std::clamp(CurrentProgress().hp, 1, MAX_HP));

    // Привязываем камеру к позиции игрока.
    camera.SetTarget(&player->position, player->width, player->height);
    camera.position = {0, player->position.y - H / 2.0f};
    camera.Update(0);

    // Подключаем обработчики событий и наполняем карту объектами.
    RegisterItems(c);
    MakeWorld(c);
    Notify("Глава " + std::to_string(level + 1) + ": " + names[level], 4);
    std::cout << "Entered chapter " << level + 1 << ", " << enemies.size() << " enemies, " << villagers.size()
              << " citizens" << std::endl;
}

// Обновление игровой логики в течение кадра.
void QuestScene::OnUpdate(EngineContext& c, float dt) {
    if (campaign.test) {
        if (++testFrames == 2) {
            RunTests(c);
        }

        return;
    }

    // Управление отладкой и перезапуском уровня.
    auto& input = c.input;
    if (input.Pressed("debug")) {
        debug = !debug;
    }

    if (input.Pressed("restart")) {
        campaign.current = campaign.checkpoint;
        c.scenes.Reload();
        return;
    }

    // Не обновляем мир после поражения или во время перехода.
    if (gameOver || transitioning) {
        return;
    }

    // Переключение паузы и инвентаря.
    if (input.Pressed("pause")) {
        paused = !paused;
        inventoryOpen = false;
    }

    if (input.Pressed("inventory")) {
        inventoryOpen = !inventoryOpen;
        paused = false;
    }

    if (paused || inventoryOpen) {
        return;
    }

    // Ограничиваем временной шаг и обновляем таймеры эффектов.
    dt = std::min(dt, .04f);
    clock += dt;
    messageTime = std::max(0.0f, messageTime - dt);
    hazardCooldown = std::max(0.0f, hazardCooldown - dt);
    slash = std::max(0.0f, slash - dt);

    // Вычисляем направление и нормализуем скорость движения по диагонали.
    Vec2 dir{float(input.Held("right")) - float(input.Held("left")),
             float(input.Held("down")) - float(input.Held("up"))};
    float len = std::hypot(dir.x, dir.y);
    player->velocity = len > 0 ? dir * (230.0f / len) : Vec2{};

    // Обновляем ИИ, перемещение с коллизиями и компоненты сцены.
    ai.Update(world, factions, COLS * T, ROWS * T, dt, player);
    movement.Update(world, dt);
    world.Update(dt);

    // Боевой блок: удар игрока, удаление погибших и атаки монстров.
    if (input.Held("attack")) {
        Attack(c);
    }

    RemoveDead();
    EnemyAttacks();

    // Лечение и взаимодействия выполняются по одиночному нажатию.
    if (input.Pressed("heal") && !gameOver) {
        Heal(c);
    }

    if (input.Pressed("interact") && !gameOver) {
        Interact(c);
    }

    if (transitioning) {
        return;
    }

    // Автоматически подбираем не более четырех предметов за кадр.
    for (int i = 0; i < 4; i++) {
        if (!interaction.TryCollectPickup(world, *player, events)) {
            break;
        }
    }

    // Обновляем активность ловушек и проверяем столкновение с игроком.
    for (auto& t : traps) {
        bool active = Active(t);
        t.object->texture = Tex(c, active ? "trap_on" : "trap");
        if (active && hazardCooldown <= 0 &&
            Physics::CheckAABB(t.object->GetCollider(), player->GetCollider())) {
            DamageSystem::ApplyDamage(
                *player, std::max(4, 15 + level * 3 - defense[CurrentProgress().armor] / 2), events);
            hazardCooldown = .9f;
            Notify("Ловушка!");
        }
    }

    // Проверяем, находится ли игрок на лаве в финальной главе.
    auto origin = Center(*player);
    if (level == 3 && map->GetTileAt(origin.x, origin.y) == 7 && hazardCooldown <= 0) {
        DamageSystem::ApplyDamage(*player, 12, events);
        hazardCooldown = .8f;
        Notify("Лава обжигает!");
    }

    // Сохраняем здоровье, обновляем анимации, частицы и камеру.
    CurrentProgress().hp = player->GetComponent<Health>()->GetCurrent();
    animations.Update(world, dt);
    particles.Update(dt);
    camera.Update(dt);
}

} // namespace ember
