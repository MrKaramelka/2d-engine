#include "QuestScene.h"
#include <algorithm>

namespace ember {
// Отрисовка здоровья, инвентаря, мини-карты и подсказок.
void QuestScene::HUD(EngineContext& c) {
    auto& r = c.renderer;
    auto* hp = player->GetComponent<Health>();

    // Левая панель: глава, здоровье и цель прохождения.
    Panel(r, {12, 12, 460, 96});
    Fill(r, {12, 12, 4, 96}, gold);
    labels.Draw(c, "location", "ГЛАВА " + std::to_string(level + 1) + "/4  " + names[level], 26, 20, 20);
    Fill(r, {27, 54, 248, 14}, {68, 47, 54, 255});
    Fill(r, {27, 54, int(248 * hp->GetRatio()), 14}, {207, 78, 79, 255});
    r.DrawOutline({27, 54, 248, 14}, {170, 114, 102, 255});
    labels.Draw(c, "health", std::to_string(hp->GetCurrent()) + "/" + std::to_string(hp->GetMax()), 288, 49,
                17);
    labels.Draw(c, "objective",
                seal ? "Печать найдена — к восточным вратам" : "Найди ключ и печать в запертой комнате", 27,
                79, 15);

    // Центральная панель: ресурсы, экипировка и счетчики.
    Panel(r, {482, 12, 529, 96});
    Icon(c, "coin", 495, 25, 32);
    labels.Draw(c, "coins", std::to_string(CurrentProgress().coins), 532, 31, 18);
    Icon(c, "key", 591, 25, 32);
    labels.Draw(c, "keys", std::to_string(Keys()), 628, 31, 18);
    Icon(c, "potion", 683, 25, 32);
    labels.Draw(c, "potions", std::to_string(CurrentProgress().potions), 720, 31, 18);
    Icon(c, "seal", 776, 25, 32);
    labels.Draw(c, "seal", seal ? "1/1" : "0/1", 810, 31, 18);
    labels.Draw(c, "kills", "Победы: " + std::to_string(CurrentProgress().kills), 879, 33, 15);
    Icon(c, "sword" + std::to_string(std::max(1, CurrentProgress().sword)), 495, 66, 28);
    labels.Draw(c, "damage", "Урон " + std::to_string(damage[CurrentProgress().sword]), 526, 70, 15);
    Icon(c, "armor" + std::to_string(std::max(1, CurrentProgress().armor)), 660, 66, 28);
    labels.Draw(c, "armor", "Защита " + std::to_string(defense[CurrentProgress().armor]), 691, 70, 15);
    labels.Draw(c, "enemycount", "Враги: " + std::to_string(enemies.size()), 875, 70, 15);

    // Мини-карта: цвет клетки зависит от ее типа.
    Panel(r, {1021, 12, 247, 166});
    int mx = 1034, my = 25, step = 4;
    for (int y = 0; y < ROWS; ++y) {
        for (int x = 0; x < COLS; ++x) {
            int t = map->GetTileAt(x * T + 24, y * T + 24);
            SDL_Color color = t == 10 + level || t == 14 ? SDL_Color{49, 47, 54, 255}
                              : t == 7                   ? SDL_Color{193, 68, 43, 255}
                                                         : SDL_Color{99, 103, 82, 255};
            Fill(r, {mx + x * step, my + y * step, step, step}, color);
        }
    }

    // Локальная функция преобразует мировую позицию в координаты мини-карты и рисует маркер.
    auto dot = [&](Vec2 pos, SDL_Color color) {
        Fill(r, {mx + int(pos.x / T * step) - 2, my + int(pos.y / T * step) - 2, 5, 5}, color);
    };

    // Отмечаем ключи и экипировку на мини-карте.
    for (auto* obj : world.GetObjects()) {
        if (auto* loot = dynamic_cast<Pickup*>(obj)) {
            const auto& id = loot->GetId();
            if (id == "key") {
                dot(Center(*loot), gold);
            } else if (id.rfind("sword", 0) == 0 || id.rfind("armor", 0) == 0) {
                dot(Center(*loot), {138, 184, 250, 255});
            }
        }
    }

    // Отмечаем выход, печать и позицию игрока.
    dot(Center(*exit), seal ? SDL_Color{100, 239, 180, 255} : gold);
    if (!seal) {
        dot(Cell(mainLoot[level].x, mainLoot[level].y), {81, 207, 220, 255});
    }

    dot(Center(*player), {235, 250, 255, 255});

    // Нижняя панель управления.
    Panel(r, {12, H - 54, W - 24, 42});
    labels.Draw(
        c, "controls",
        "WASD / стрелки — ходьба    SPACE — удар    E — действие    Q — зелье    TAB — вещи    P — пауза", 28,
        H - 43, 16);

    // Контекстная подсказка о событии, ближайшей двери или выходе.
    if (messageTime > 0) {
        Panel(r, {240, H - 110, 800, 44});
        labels.Draw(c, "hint", message, 254, H - 100, 18, 772);
    } else if (Dist(Center(*player), Center(*exit)) < 95) {
        Panel(r, {380, H - 108, 520, 42});
        labels.Draw(c, "near", "E — " + std::string(seal ? "следующая глава" : "нужна печать"), 393, H - 97,
                    18, 494);
    } else if ((gate->interactionEnabled && Dist(Center(*player), Center(*gate)) < 100) ||
               (bonusGate->interactionEnabled && Dist(Center(*player), Center(*bonusGate)) < 100)) {
        Panel(r, {400, H - 108, 480, 42});
        labels.Draw(c, "near", "E — открыть дверь (" + std::to_string(Keys()) + " ключей)", 413, H - 97, 18,
                    454);
    }

    // Отдельная полоса здоровья дракона при приближении к боссу.
    if (level == 3) {
        // Рисуем шкалы здоровья противников; у босса увеличенная шкала.
        for (auto& enemy : enemies) {
            if (enemy.boss) {
                if (auto* boss = world.FindByID(enemy.id);
                    boss && Dist(Center(*boss), Center(*player)) < 610) {
                    Panel(r, {390, 119, 500, 49});
                    labels.Draw(c, "bossname", "ДРАКОН ПЕПЕЛЬНОГО ПЛАМЕНИ", 405, 126, 16);
                    Fill(r, {404, 150, 472, 8}, {70, 38, 44, 255});
                    Fill(r, {404, 150, int(472 * boss->GetComponent<Health>()->GetRatio()), 8},
                         {221, 85, 58, 255});
                }
            }
        }
    }
}

// Отрисовка паузы, экипировки и экрана поражения.
void QuestScene::Overlay(EngineContext& c) {
    auto& r = c.renderer;
    Fill(r, {0, 0, W, H}, {12, 12, 21, 185});
    Panel(r, {330, 170, 620, 380});
    Fill(r, {330, 170, 620, 4}, gold);

    // Выбираем содержимое наложения: поражение, инвентарь или пауза.
    if (gameOver) {
        labels.Draw(c, "over", "ПОРАЖЕНИЕ", 365, 213, 36, 550);
        labels.Draw(c, "overtext", "Попробуй ещё раз с начала главы.", 365, 290, 20, 550);
        labels.Draw(c, "overkey", "R — повторить главу", 365, 365, 24, 550);
    } else if (inventoryOpen) {
        labels.Draw(c, "inventory", "ЭКИПИРОВКА", 365, 200, 30, 550);
        Icon(c, "sword" + std::to_string(std::max(1, CurrentProgress().sword)), 390, 268, 65);
        labels.Draw(c, "swordname", blades[CurrentProgress().sword], 475, 270, 23);
        labels.Draw(c, "swordstat", "Урон: " + std::to_string(damage[CurrentProgress().sword]), 475, 310, 18);
        Icon(c, "armor" + std::to_string(std::max(1, CurrentProgress().armor)), 390, 350, 65);
        labels.Draw(c, "armorname", armors[CurrentProgress().armor], 475, 353, 23);
        labels.Draw(c, "armorstat", "Защита: " + std::to_string(defense[CurrentProgress().armor]), 475, 393,
                    18);
        labels.Draw(c, "inventoryend", "TAB — вернуться к игре", 365, 485, 20, 550);
    } else {
        labels.Draw(c, "pause", "ПАУЗА", 365, 220, 36, 550);
        labels.Draw(c, "pausehint", "P — продолжить    R — повторить главу", 365, 350, 20, 550);
    }
}

// Отрисовка мира, эффектов и интерфейса.
void QuestScene::OnRender(EngineContext& c) {
    auto& r = c.renderer;

    // Сначала рисуем карту и объекты мира в координатах камеры.
    map->Draw(&r, &camera);
    world.Draw(&r, &camera);

    // В режиме отладки показываем коллайдеры.
    if (debug) {
        world.DrawColliders(&r, &camera);
    }

    for (auto& enemy : enemies) {
        if (auto* o = world.FindByID(enemy.id)) {
            HealthBarConfig conf;
            conf.width = enemy.boss ? 80 : 38;
            conf.height = 5;
            conf.showFullHealth = false;
            bars.DrawWorldBar(*o, r, camera, conf);
        }
    }

    // Рисуем временный эффект удара.
    if (slash > 0) {
        auto a = camera.WorldToScreen(Center(*player));
        auto b = camera.WorldToScreen(slashTarget);
        r.DrawLine(int(a.x), int(a.y), int(b.x), int(b.y), {255, 220, 151, 255});
        r.DrawCircle(int(b.x), int(b.y), 14, {255, 236, 191, 255});
    }

    // Поверх мира рисуем частицы и интерфейс, затем наложение паузы при необходимости.
    particles.Draw(&r, &camera);
    HUD(c);
    if (paused || inventoryOpen || gameOver) {
        Overlay(c);
    }
}

} // namespace ember
