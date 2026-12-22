#include "QuestScene.h"
#include <algorithm>
#include <stdexcept>

namespace ember {
// Создание объекта окружения с необязательным коллайдером.
GameObject* QuestScene::Prop(EngineContext& c, const std::string& tex, int x, int y, int w, int h, bool solid,
                             int layer, SDL_Rect collider) {
    auto pos = Cell(x, y);
    auto o = std::make_unique<GameObject>(pos.x - w / 2.0f, pos.y - h / 2.0f, Tex(c, tex));
    o->width = w;
    o->height = h;
    o->isSolid = solid;
    o->renderLayer = layer;

    // Используем локальную область коллизии, если она указана.
    if (collider.w > 0) {
        ColliderConfig cc;
        cc.offsetX = collider.x;
        cc.offsetY = collider.y;
        cc.width = collider.w;
        cc.height = collider.h;
        o->AddComponent<Collider>(cc);
    }

    return world.AddObject(std::move(o));
}

// Создание подбираемого предмета в мировых координатах.
void QuestScene::PickupAt(EngineContext& c, const std::string& id, Vec2 center) {
    auto o = std::make_unique<Pickup>(center.x - 17, center.y - 17, id, Tex(c, id));
    o->width = 34;
    o->height = 34;
    o->renderLayer = 1;
    world.AddObject(std::move(o));
}

// Размещение предмета по координатам тайла.
void QuestScene::Loot(EngineContext& c, const std::string& id, int x, int y) {
    PickupAt(c, id, Cell(x, y));
}

// Создание анимированного персонажа и его коллайдера.
AnimatedGameObject* QuestScene::Actor(EngineContext& c, const std::string& sprite, int x, int y, int size) {
    const Site site = FindSpawnCell({x, y}, size);
    auto center = Cell(site.x, site.y);
    auto obj = std::make_unique<AnimatedGameObject>(center.x - size / 2.0f, center.y - size / 2.0f,
                                                    Tex(c, sprite), 32, 32, 4, .13f);
    obj->width = size;
    obj->height = size;
    obj->renderLayer = 1;
    obj->isSolid = false;

    // Коллайдер персонажа расположен в нижней части спрайта, около ног.
    ColliderConfig col;
    col.offsetX = size / 4;
    col.offsetY = size / 2;
    col.width = size / 2;
    col.height = size / 2 - 2;
    obj->AddComponent<Collider>(col);
    auto* ptr = obj.get();
    world.AddObject(std::move(obj));
    return ptr;
}

// Создание противника с компонентами здоровья, боя и ИИ.
void QuestScene::EnemyAt(EngineContext& c, const std::string& type, int x, int y, int hp, int atk,
                         bool boss) {
    // В замке удваиваем и здоровье, и базовый урон, не меняя скорость ИИ.
    if (level == 2) {
        hp *= 2;
        atk *= 2;
    }

    auto* o = Actor(c, type, x, y, boss ? 104 : 48);
    o->AddComponent<Health>(hp);
    o->AddComponent<Faction>("monster");
    o->AddComponent<Combat>(AttackConfig{atk, boss ? 92.0f : 62.0f, boss ? 1.5f : 1.15f});

    // Настраиваем патруль, скорость, дистанцию обнаружения и преследования.
    AIConfig config;
    config.patrolPoints = PatrolPoints(*o, 28);
    config.patrolSpeed = boss ? 35 : 42;
    config.chaseSpeed = boss ? 86 : 100 + level * 14;
    config.detectionRange = boss ? 330 : 235;
    config.loseRange = boss ? 430 : 325;
    config.stopDistance = boss ? 77 : 49;
    config.replanInterval = .8f;
    o->AddComponent<AIController>(config);
    enemies.push_back({o->GetID(), atk, boss});
}

// Создание мирного жителя, который патрулирует улицу.
void QuestScene::Villager(EngineContext& c, int x, int y, bool merchant) {
    auto* o = Actor(c, merchant ? "merchant" : "villager", x, y, 44);
    o->AddComponent<Faction>("civilian");
    AIConfig config;
    config.patrolPoints = PatrolPoints(*o, 48);
    config.patrolSpeed = 38;
    config.detectionRange = 0;
    config.loseRange = 0;
    o->AddComponent<AIController>(config);
    villagers.push_back(o->GetID());
    if (merchant) {
        merchants.push_back(o->GetID());
    }
}

// Создание запертой двери: открытие расходует один ключ.
Interactable* QuestScene::Door(EngineContext& c, Site cell, bool main) {
    InteractionConfig cfg;
    cfg.key = SDL_SCANCODE_E;
    cfg.range = 48;
    cfg.width = T;
    cfg.height = T;

    // Обработчик E расходует ключ, меняет изображение двери и отключает коллизию.
    cfg.onInteract = [this, &c, main](Interactable& door, const GameObject&) {
        auto* inv = player->GetComponent<Inventory>();
        if (!inv->TryConsume("key")) {
            Notify("Заперто. Нужен золотой ключ.");
            return true;
        }

        door.isSolid = false;
        door.interactionEnabled = false;
        door.texture = Tex(c, "door_open");
        Sound(c, "door_sound");
        Notify(main ? "Путь к печати открыт." : "Тайник открыт.");
        return true;
    };

    // Добавляем дверь в сцену по координатам клетки.
    auto obj = std::make_unique<Interactable>(float(cell.x * T), float(cell.y * T), Tex(c, "door"), cfg);
    obj->isSolid = true;
    obj->renderLayer = 1;
    auto* ptr = obj.get();
    world.AddObject(std::move(obj));
    return ptr;
}

// Размещение периодической ловушки.
void QuestScene::TrapAt(EngineContext& c, int x, int y, float phase) {
    auto* o = Prop(c, "trap", x, y, 42, 42, false, 0);
    traps.push_back({o, phase});
}

// Проверка активной фазы ловушки.
bool QuestScene::Active(const Trap& t) const {
    return std::fmod(clock + t.phase, 2.4f) < 1.1f;
}

// Объединение соседних тайлов стен в коллайдеры для ускорения поиска пути.
void QuestScene::Walls() {
    for (int y = 0; y < ROWS; ++y) {
        for (int x = 0; x < COLS;) {
            // Локальная проверка ID тайла стены или непроходимого озера.
            auto blocked = [&](int a) {
                int id = map->GetTileAt(a * T + T / 2.0f, y * T + T / 2.0f);
                return id == 10 + level || id == 14;
            };
            if (!blocked(x)) {
                ++x;
                continue;
            }

            // Объединяем непрерывный горизонтальный участок стены в один коллайдер.
            int start = x;
            while (x < COLS && blocked(x)) {
                ++x;
            }

            auto wall = std::make_unique<GameObject>(float(start * T), float(y * T));
            wall->width = (x - start) * T;
            wall->height = T;
            wall->isSolid = true;
            wall->visible = false;
            world.AddObject(std::move(wall));
        }
    }
}

// Проверяем тайл, стены, двери, декорации и уже созданных персонажей.
bool QuestScene::SpawnCellClear(Site cell, int size) {
    if (cell.x <= 0 || cell.x >= COLS - 1 || cell.y <= 0 || cell.y >= ROWS - 1) {
        return false;
    }

    // Исключаем опасные и непроходимые тайлы.
    const Vec2 center = Cell(cell.x, cell.y);
    const int tile = map->GetTileAt(center.x, center.y);
    if (tile == 7 || tile == 14 || tile == 10 + level) {
        return false;
    }

    // Проверяем всю область спрайта на пересечение с препятствиями.
    SDL_Rect bounds{int(center.x - size / 2.f), int(center.y - size / 2.f), size, size};
    if (world.CheckCollision(bounds, nullptr)) {
        return false;
    }

    // Не размещаем персонажей поверх друг друга.
    for (auto* object : world.GetObjects()) {
        if (!dynamic_cast<AnimatedGameObject*>(object)) {
            continue;
        }

        SDL_Rect other{int(object->position.x), int(object->position.y), object->width, object->height};
        if (SDL_HasIntersection(&bounds, &other)) {
            return false;
        }
    }

    return true;
}

// Если координаты из конфигурации попали на стену, ищем ближайшую свободную клетку.
Site QuestScene::FindSpawnCell(Site requested, int size) {
    // Перебираем клетки вокруг исходной позиции, начиная с ближайших.
    for (int radius = 0; radius <= 4; ++radius) {
        for (int dy = -radius; dy <= radius; ++dy) {
            for (int dx = -radius; dx <= radius; ++dx) {
                if (std::max(std::abs(dx), std::abs(dy)) != radius) {
                    continue;
                }

                Site candidate{requested.x + dx, requested.y + dy};
                if (SpawnCellClear(candidate, size)) {
                    return candidate;
                }
            }
        }
    }

    throw std::runtime_error("No safe actor spawn near " + std::to_string(requested.x) + "," +
                             std::to_string(requested.y));
}

// Каждый отрезок патруля проверяется по коллайдеру. Возврат через центр
// не позволяет персонажу срезать путь через углы стен.
std::vector<Vec2> QuestScene::PatrolPoints(const GameObject& actor, int distance) {
    const Vec2 center = Center(actor);
    std::vector<Vec2> points{center};

    // Проверяем четыре направления, останавливаясь перед препятствиями.
    for (Vec2 dir : {Vec2{1, 0}, Vec2{0, 1}, Vec2{-1, 0}, Vec2{0, -1}}) {
        int safe = 0;
        for (int step = 8; step <= distance; step += 8) {
            Vec2 offset = dir * float(step);
            Vec2 pos = actor.position + offset;
            Vec2 next = center + offset;
            if (map->GetTileAt(next.x, next.y) == 7 ||
                world.CheckCollision(actor.GetColliderAt(pos), &actor)) {
                break;
            }

            safe = step;
        }

        // Добавляем отрезок патруля и возвращение к исходной точке.
        if (safe >= 16) {
            points.push_back(center + dir * float(safe));
            points.push_back(center);
        }
    }

    return points;
}

// Декорации не закрывают предметы и не накладываются на стены или двери.
void QuestScene::Decor(EngineContext& c, const std::string& texture, Site site, int width, int height,
                       bool solid, SDL_Rect collider) {
    const Vec2 center = Cell(site.x, site.y);
    int tile = map->GetTileAt(center.x, center.y);
    if (tile == 7 || tile == 14 || tile == 10 + level) {
        return;
    }

    SDL_Rect bounds{int(center.x - width / 2.f), int(center.y - height / 2.f), width, height};
    if (world.CheckCollision(bounds, nullptr)) {
        return;
    }

    // Не размещаем декорации поверх предметов и персонажей.
    for (auto* object : world.GetObjects()) {
        if (!dynamic_cast<Pickup*>(object) && !dynamic_cast<AnimatedGameObject*>(object)) {
            continue;
        }

        auto area = object->GetCollider();
        if (SDL_HasIntersection(&bounds, &area)) {
            return;
        }
    }

    Prop(c, texture, site.x, site.y, width, height, solid, solid ? 1 : 0, collider);
}

// Животные не имеют здоровья/боевой фракции: они мирно гуляют.
void QuestScene::Animal(EngineContext& c, Site site, const std::string& sprite) {
    auto* actor = Actor(c, sprite, site.x, site.y, 36);
    actor->AddComponent<Faction>("wildlife");
    AIConfig config;
    config.patrolPoints = PatrolPoints(*actor, 40);
    config.patrolSpeed = 28;
    config.detectionRange = 0;
    config.loseRange = 0;
    actor->AddComponent<AIController>(config);
}

// Создание пары «запертая дверь — ключ». Ключей без дверей не возникает.
Interactable* QuestScene::DoorWithKey(EngineContext& c, Site door, Site key, bool main) {
    Loot(c, "key", key.x, key.y);
    return Door(c, door, main);
}

} // namespace ember
