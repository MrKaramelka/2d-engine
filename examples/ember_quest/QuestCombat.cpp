#include "QuestScene.h"
#include <algorithm>

namespace ember {
// Регистрация обработчиков предметов и событий боя.
void QuestScene::RegisterItems(EngineContext& c) {
    // Ключи храним в Inventory, остальные предметы обрабатываем отдельно.
    interaction.RegisterInventoryItem("key");

    // Подбор монеты увеличивает счетчик валюты.
    interaction.RegisterPickupHandler("coin", [this](GameObject&, const Pickup&) {
        CurrentProgress().coins++;
        Notify("+1 монета", 1.3f);
        return true;
    });

    // Подбор зелья пополняет запас лечения.
    interaction.RegisterPickupHandler("potion", [this](GameObject&, const Pickup&) {
        CurrentProgress().potions++;
        Notify("Получено зелье здоровья", 2);
        return true;
    });

    // Печать разрешает переход на следующий уровень.
    interaction.RegisterPickupHandler("seal", [this](GameObject&, const Pickup&) {
        seal = true;
        Notify("Печать найдена! Врата на востоке открыты.", 4);
        return true;
    });

    // Регистрируем мечи и броню каждого уровня; более сильная экипировка надевается автоматически.
    for (int i = 1; i <= 4; ++i) {
        interaction.RegisterPickupHandler("sword" + std::to_string(i), [this, i](GameObject&, const Pickup&) {
            if (i > CurrentProgress().sword) {
                CurrentProgress().sword = i;
                Notify("Новый меч: " + blades[i]);
            } else {
                CurrentProgress().coins += 3;
            }

            return true;
        });

        // Повторная или более слабая броня превращается в монеты.
        interaction.RegisterPickupHandler("armor" + std::to_string(i), [this, i](GameObject&, const Pickup&) {
            if (i > CurrentProgress().armor) {
                CurrentProgress().armor = i;
                Notify("Экипировка: " + armors[i]);
            } else {
                CurrentProgress().coins += 3;
            }

            return true;
        });
    }

    // Событие подбора: звук, частицы и подсказка.
    events.Subscribe<PickupCollectedEvent>([this, &c](const PickupCollectedEvent& e) {
        sparks.Emit(particles, Center(*player), 14);
        Sound(c, "pickup_sound");
        if (e.id == "key") {
            Notify("Найден ключ. E — открыть дверь.");
        }
    });

    // Событие урона: частицы, звук и встряхивание камеры при ударе по игроку.
    events.Subscribe<DamageEvent>([this, &c](const DamageEvent& e) {
        wounds.Emit(particles, Center(e.target), 12);
        if (&e.target == player) {
            Sound(c, "hurt_sound");
            camera.Shake(4, .18f);
        }
    });

    // Событие смерти: поражение игрока либо награда за убитого врага.
    events.Subscribe<EntityDiedEvent>([this, &c](const EntityDiedEvent& e) {
        if (&e.target == player) {
            gameOver = true;
            return;
        }

        // Находим запись погибшего противника.
        auto it = std::find_if(enemies.begin(), enemies.end(),
                               [&](const Enemy& enemy) { return enemy.id == e.target.GetID(); });
        if (it == enemies.end()) {
            return;
        }

        // Начисляем очки и добавляем врага в очередь удаления.
        CurrentProgress().kills++;
        CurrentProgress().coins += it->boss ? 15 : 2;
        dead.push_back(it->id);

        // Босс оставляет печать; обычные монстры — монеты или зелье.
        if (it->boss) {
            bossDead = true;
            PickupAt(c, "seal", Center(e.target));
            Notify("Дракон повержен! Забери печать.", 5);
            Sound(c, "victory_sound");
        } else if (CurrentProgress().kills % 4 == 0) {
            PickupAt(c, "potion", Center(e.target));
        } else {
            PickupAt(c, "coin", Center(e.target));
        }
    });
}

// Применение лечебного зелья.
void QuestScene::Heal(EngineContext& c) {
    auto* h = player->GetComponent<Health>();
    if (CurrentProgress().potions <= 0) {
        Notify("Нет зелий.");
        return;
    }

    // Расходуем зелье только при фактическом восстановлении здоровья.
    if (h->Heal(48)) {
        --CurrentProgress().potions;
        Sound(c, "pickup_sound");
        sparks.Emit(particles, Center(*player), 22);
        Notify("Здоровье восстановлено.");
    } else {
        Notify("Здоровье уже полное.");
    }
}

// Атака ближайшего видимого враждебного объекта.
void QuestScene::Attack(EngineContext& c) {
    if (!player->GetComponent<Combat>()->TryBeginAttack()) {
        return;
    }

    // Ищем ближайшего живого врага в зоне удара с учетом препятствий.
    auto* target = world.FindNearestVisibleObject(*player, 100, [&](const GameObject& other) {
        auto* hp = other.GetComponent<Health>();
        return hp && !hp->IsDead() && factions.IsHostile(*player, other);
    });

    // Визуальный эффект удара появляется независимо от наличия цели.
    Vec2 at = Center(*player);
    slashTarget = target ? Center(*target) : Vec2{at.x + 55, at.y};
    slash = .20f;
    Sound(c, "attack_sound");

    // Наносим урон только при наличии подходящей цели.
    if (target) {
        DamageSystem::ApplyDamage(*target, damage[CurrentProgress().sword], events);
    }
}

// Проверка атак противников с учетом дальности, брони и препятствий.
void QuestScene::EnemyAttacks() {
    for (auto& e : enemies) {
        auto* o = world.FindByID(e.id);
        if (!o || o->GetComponent<Health>()->IsDead()) {
            continue;
        }

        // Проверяем дистанцию, видимость и перезарядку; броня уменьшает урон.
        auto* combat = o->GetComponent<Combat>();
        if (Dist(Center(*o), Center(*player)) <= combat->GetRange() &&
            world.HasClearLine(Center(*o), Center(*player), o, player) && combat->TryBeginAttack()) {
            DamageSystem::ApplyDamage(*player, std::max(1, e.attack - defense[CurrentProgress().armor]),
                                      events);
            if (gameOver) {
                break;
            }
        }
    }
}

// Безопасное удаление погибших сущностей после обработки событий.
void QuestScene::RemoveDead() {
    for (auto id : dead) {
        if (auto* o = world.FindByID(id)) {
            defeated.QueueDefeated(*o);
        }
    }

    // Удаляем погибших из сцены и очищаем устаревшие идентификаторы.
    defeated.RemoveDefeated(world);
    dead.clear();
    enemies.erase(std::remove_if(enemies.begin(), enemies.end(),
                                 [&](const Enemy& e) { return world.FindByID(e.id) == nullptr; }),
                  enemies.end());
}

} // namespace ember
