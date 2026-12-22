#include "QuestScene.h"
#include <algorithm>
#include <iostream>
#include <queue>

namespace ember {
// Проверка доступности клетки по сетке с учетом коллайдеров.
bool QuestScene::Reach(Vec2 from, Vec2 to) {
    int sx = int(from.x / T), sy = int(from.y / T), tx = int(to.x / T), ty = int(to.y / T);
    std::queue<Site> q;
    std::array<bool, COLS * ROWS> seen{};

    // Локальная функция добавляет в очередь только свободные непосещенные клетки.
    auto push = [&](int x, int y) {
        if (x < 0 || x >= COLS || y < 0 || y >= ROWS || seen[y * COLS + x]) {
            return;
        }

        Vec2 pos = Cell(x, y);
        auto rect = player->GetColliderAt({pos.x - player->width / 2.0f, pos.y - player->height / 2.0f});
        if (world.CheckCollision(rect, player)) {
            return;
        }

        seen[y * COLS + x] = true;
        q.push({x, y});
    };

    // Поиск в ширину: обходим соседние клетки до достижения цели.
    push(sx, sy);
    while (!q.empty()) {
        auto a = q.front();
        q.pop();
        if (a.x == tx && a.y == ty) {
            return true;
        }

        push(a.x + 1, a.y);
        push(a.x - 1, a.y);
        push(a.x, a.y + 1);
        push(a.x, a.y - 1);
    }

    return false;
}

// Запись результата проверки в журнал тестов.
void QuestScene::TestCheck(bool ok, const std::string& text) {
    std::cout << (ok ? "PASS: " : "FAIL: ") << "level " << level + 1 << " " << text << std::endl;
    if (!ok) {
        campaign.failed = true;
    }
}

// Подбор предмета в режиме автоматической проверки.
void QuestScene::TestCollect(const std::string& id) {
    for (auto* o : world.GetObjects()) {
        if (auto* pickup = dynamic_cast<Pickup*>(o); pickup && pickup->GetId() == id) {
            auto at = Center(*o);
            player->position = {at.x - player->width / 2.0f, at.y - player->height / 2.0f - 8};
            interaction.TryCollectPickup(world, *player, events);
            return;
        }
    }
}

// Автоматическая проверка игровой логики каждой главы.
void QuestScene::RunTests(EngineContext& c) {
    auto start = Center(*player);
    int keyCount = 0;
    int doorCount = 0;
    bool spawnSafe = true;
    for (auto* object : world.GetObjects()) {
        if (auto* pickup = dynamic_cast<Pickup*>(object); pickup && pickup->GetId() == "key") {
            ++keyCount;
        }

        if (auto* door = dynamic_cast<Interactable*>(object); door && door->isSolid) {
            ++doorCount;
        }

        if (auto* actor = dynamic_cast<AnimatedGameObject*>(object)) {
            SDL_Rect bounds{int(actor->position.x), int(actor->position.y), actor->width, actor->height};
            spawnSafe = spawnSafe && !world.CheckCollision(bounds, actor);
        }
    }

    // Локальный счетчик объектов с заданной текстурой для проверки наполнения.
    auto countTexture = [&](const std::string& id) {
        int count = 0;
        for (auto* object : world.GetObjects()) {
            if (object->texture == Tex(c, id)) {
                ++count;
            }
        }

        return count;
    };

    // Проверки объектов, специфичных для каждой главы.
    if (level == 0) {
        TestCheck(countTexture("cottage") >= 3 && enemies.size() == 12 &&
                      countTexture("deer") + countTexture("chicken") == 13,
                  "plains: cottages, 12 monsters and 13 peaceful animals");
        std::cout << "Plains cottages: " << countTexture("cottage") << std::endl;
    }

    if (level == 1) {
        TestCheck(countTexture("house") >= 18 && villagers.size() == 18, "town: dense housing and citizens");
        std::cout << "Town houses: " << countTexture("house") << std::endl;
    }

    if (level == 3) {
        TestCheck(countTexture("crystal") >= 10 && countTexture("bones") >= 6, "lair: crystals and bones");
    }

    // Проверяем соответствие дверей ключам и безопасность спавна.
    TestCheck(keyCount == doorCount && keyCount == 2, "exactly one key per locked door");
    TestCheck(spawnSafe, "all character spawns clear of walls and solid props");
    if (level == 2) {
        bool correctStrength = enemies.size() == 23;
        for (const auto& enemy : enemies) {
            auto* actor = world.FindByID(enemy.id);
            int hp = actor->GetComponent<Health>()->GetMax();
            correctStrength =
                correctStrength && ((hp == 110 && enemy.attack == 28) || (hp == 180 && enemy.attack == 40));
        }

        TestCheck(correctStrength, "castle: 23 enemies, double HP and attack");
    }

    // Проверяем размеры и доступность ключевых мест.
    TestCheck(map->GetWorldWidth() == COLS * T && map->GetWorldHeight() == ROWS * T, "map dimensions");
    auto ks = keySite[level], ks2 = secondKey[level], ss = swordSite[level], as = armorSite[level];
    TestCheck(Reach(start, Cell(ks.x, ks.y)) && Reach(start, Cell(ks2.x, ks2.y)) &&
                  Reach(start, Center(*exit)),
              "keys and exit reachable");
    TestCheck(Reach(start, Cell(ss.x, ss.y)) && Reach(start, Cell(as.x, as.y)), "equipment reachable");

    // Попытка перехода без печати должна завершиться отказом.
    Advance(c);
    TestCheck(!transitioning, "exit locked without seal");

    // Проверяем, что дверь не открывается без ключа.
    auto locked = Center(*gate);
    player->position = {locked.x - player->width / 2.0f, locked.y - 55};
    Interact(c);
    TestCheck(gate->isSolid, "door refuses entry without key");
    TestCheck(!Reach(start, Cell(mainLoot[level].x, mainLoot[level].y)), "main chamber locked");

    // Подбираем экипировку и ключ, проверяем характеристики.
    TestCollect("sword" + std::to_string(level + 1));
    TestCollect("armor" + std::to_string(level + 1));
    TestCollect("key");
    TestCheck(CurrentProgress().sword == level + 1 && CurrentProgress().armor == level + 1 && Keys() == 1,
              "equipment and key pickups");

    // Открываем основную дверь и проверяем проход к печати.
    auto g = Center(*gate);
    player->position = {g.x - player->width / 2.0f, g.y - 55};
    Interact(c);
    TestCheck(!gate->isSolid && Keys() == 0, "key opens door");
    TestCheck(Reach(start, Cell(mainLoot[level].x, mainLoot[level].y)), "chamber reachable after unlock");
    TestCollect("key");

    // Открываем дополнительную комнату и проверяем доступность награды.
    auto b = Center(*bonusGate);
    player->position = {b.x - player->width / 2.0f, b.y - 55};
    Interact(c);
    TestCheck(!bonusGate->isSolid && Reach(start, Cell(sideLoot[level].x, sideLoot[level].y)),
              "optional treasure room");

    // В финальной главе проверяем победу над драконом через боевую систему.
    if (level == 3) {
        std::uint64_t bossID = 0;
        for (auto& enemy : enemies) {
            if (enemy.boss) {
                bossID = enemy.id;
            }
        }

        if (auto* boss = world.FindByID(bossID)) {
            // Exercise real damage and cooldown path with no other monsters in sword range.
            auto at = Center(*boss);
            player->position = {at.x - player->width / 2.0f - 72, at.y - player->height / 2.0f};
            for (int i = 0; i < 8 && boss && !boss->GetComponent<Health>()->IsDead(); ++i) {
                player->GetComponent<Combat>()->Reset();
                Attack(c);
                RemoveDead();
                boss = world.FindByID(bossID);
                if (!boss) {
                    break;
                }
            }
        }

        TestCheck(bossDead, "dragon defeated by sword attacks");
    }

    // Подбираем печать и проверяем условие перехода.
    TestCollect("seal");
    TestCheck(seal, "seal collected");
    if (level == 1) {
        TestCheck(villagers.size() >= 10, "peaceful citizens");
    }

    // На обычных уровнях проверяем нанесение урона мечом.
    if (level != 3 && !enemies.empty()) {
        auto* target = world.FindByID(enemies.front().id);
        if (target) {
            auto t = Center(*target);
            player->position = {t.x - player->width / 2.0f - 35, t.y - player->height / 2.0f};
            int hp = target->GetComponent<Health>()->GetCurrent();
            player->GetComponent<Combat>()->Reset();
            Attack(c);
            TestCheck(target->GetComponent<Health>()->GetCurrent() < hp, "sword attack and damage");
            RemoveDead();
        }
    }

    // Перемещаемся к выходу и проверяем запрос перехода.
    auto at = Center(*exit);
    player->position = {at.x - player->width / 2.0f, at.y - player->height / 2.0f};
    Advance(c);
    TestCheck(transitioning, "level transition requested");
    if (!transitioning) {
        SDL_Event event{};
        event.type = SDL_QUIT;
        SDL_PushEvent(&event);
    }
}

} // namespace ember
