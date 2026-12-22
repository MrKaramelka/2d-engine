#include "Window.h"
#include "Renderer.h"
#include "Scene.h"
#include "PlayerController.h"
#include "MovementSystem.h"
#include "TriggerSystem.h"
#include "TriggerZone.h"
#include "ParticleSystem.h"

#include <algorithm>
#include <array>
#include <iostream>
#include <memory>
#include <string>

namespace {

constexpr int WIDTH = 960;
constexpr int HEIGHT = 640;
constexpr SDL_Color WALL{64, 86, 108, 255};
constexpr SDL_Color CYAN{77, 218, 234, 255};
constexpr SDL_Color AMBER{249, 183, 77, 255};
constexpr SDL_Color GREEN{103, 226, 151, 255};

// Отрисовывает прямоугольник указанных размеров и цвета.
void Fill(Renderer& renderer, SDL_Rect rect, SDL_Color color) {
    renderer.DrawRect(rect.x, rect.y, rect.w, rect.h, color.r, color.g, color.b, color.a);
}

// Игровой объект примера: собственная отрисовка без внешних текстур.
class Panel : public GameObject {
  public:
    SDL_Color color;
    bool visible = true;
    bool robot = false;

    // Создаёт прямоугольный объект демонстрационной сцены.
    Panel(const SDL_Rect& area, SDL_Color tint, bool solid)
        : GameObject(static_cast<float>(area.x), static_cast<float>(area.y)), color(tint) {
        width = area.w;
        height = area.h;
        isSolid = solid;
    }

    // Отрисовывает объект демонстрации.
    void Draw(Renderer* renderer, const Camera2D* camera = nullptr) override {
        if (!visible || !renderer)
            return;

        int x = static_cast<int>(position.x);
        int y = static_cast<int>(position.y);
        if (camera) {
            x -= static_cast<int>(camera->position.x);
            y -= static_cast<int>(camera->position.y);
        }

        Fill(*renderer, {x, y, width, height}, {27, 38, 51, 255});
        Fill(*renderer, {x + 2, y + 2, width - 4, height - 4}, color);
        Fill(*renderer, {x + 3, y + 3, width - 6, 3}, {205, 235, 244, 110});

        if (robot) {
            Fill(*renderer, {x + 7, y + 8, width - 14, 14}, {19, 34, 48, 255});
            Fill(*renderer, {x + 10, y + 11, 5, 6}, {225, 255, 255, 255});
            Fill(*renderer, {x + width - 15, y + 11, 5, 6}, {225, 255, 255, 255});
        }
    }
};

// Вся логика конкретной игры находится здесь, а не в библиотеке движка.
class DemoWorld {
  public:
    Scene scene;
    PlayerController controller;
    MovementSystem movement;
    TriggerSystem triggers;
    ParticleSystem particles{300};
    ParticleEmitter emitter{ParticleEmitterConfig{GREEN}};
    std::array<TriggerZone, 3> pads{TriggerZone({94, 112, 62, 62}), TriggerZone({486, 450, 62, 62}),
                                    TriggerZone({730, 104, 62, 62})};
    TriggerZone exitZone{{846, 278, 64, 64}};

    Panel* player = nullptr;
    Panel* gate = nullptr;
    std::array<bool, 3> active{};
    bool won = false;
    bool debug = false;

    // Создаёт игровой мир лаборатории и регистрирует триггеры.
    DemoWorld() {
        // Внешние границы и внутренние стены лаборатории.
        AddPanel({32, 64, 896, 16}, WALL, true);
        AddPanel({32, 592, 896, 16}, WALL, true);
        AddPanel({32, 80, 16, 512}, WALL, true);
        AddPanel({912, 80, 16, 512}, WALL, true);
        AddPanel({244, 80, 24, 334}, WALL, true);
        AddPanel({410, 242, 24, 350}, WALL, true);
        AddPanel({590, 80, 24, 319}, WALL, true);
        AddPanel({810, 80, 20, 198}, WALL, true);
        AddPanel({810, 342, 20, 250}, WALL, true);
        gate = AddPanel({810, 278, 20, 64}, AMBER, true);

        player = AddPanel({96, 508, 34, 34}, CYAN, true);
        player->robot = true;

        // Используем универсальные триггеры движка для активации площадок.
        for (std::size_t i = 0; i < pads.size(); ++i) {
            triggers.RegisterZone(pads[i], -1, [this, i](GameObject&) {
                if (active[i])
                    return;
                active[i] = true;
                const auto& r = pads[i].GetArea();
                emitter.Emit(particles, {r.x + r.w / 2.0f, r.y + r.h / 2.0f}, 32);

                if (Count() == pads.size()) {
                    gate->isSolid = false;
                    gate->visible = false;
                }
            });
        }

        triggers.RegisterZone(exitZone, -1, [this](GameObject&) {
            if (Count() != pads.size())
                return;
            won = true;
            const auto& r = exitZone.GetArea();
            emitter.Emit(particles, {r.x + r.w / 2.0f, r.y + r.h / 2.0f}, 90);
        });
    }

    // Возвращает число активированных площадок.
    std::size_t Count() const {
        return static_cast<std::size_t>(std::count(active.begin(), active.end(), true));
    }

    // Восстанавливаем начальное состояние, не пересоздавая сцену.
    void Reset() {
        player->position = {96, 508};
        player->velocity = {};
        player->movementBlocked = false;
        active.fill(false);
        gate->isSolid = true;
        gate->visible = true;
        won = false;
        triggers.ResetContacts();
        particles.Clear();
    }

    // Обновление игрового мира через готовые системы движка.
    void Update(float dt) {
        if (!won) {
            controller.Update(*player);
            movement.Update(scene, dt);
            scene.Update(dt);
            triggers.UpdateZones(*player, 0);
        } else {
            player->velocity = {};
        }

        particles.Update(dt);
    }

    // Рисуем площадки, прогресс и игровой мир без файлов ресурсов.
    void Draw(Renderer& renderer) {
        renderer.Clear();
        Fill(renderer, {48, 80, 864, 512}, {20, 31, 44, 255});

        for (int x = 56; x < 912; x += 32)
            Fill(renderer, {x, 80, 1, 512}, {35, 48, 63, 255});
        for (int y = 88; y < 592; y += 32)
            Fill(renderer, {48, y, 864, 1}, {35, 48, 63, 255});

        for (std::size_t i = 0; i < pads.size(); ++i) {
            DrawPad(renderer, pads[i].GetArea(), active[i] ? GREEN : AMBER);
            // Три индикатора прогресса над игровым полем.
            Fill(renderer, {32 + static_cast<int>(i) * 112, 22, 100, 14},
                 active[i] ? GREEN : SDL_Color{62, 75, 91, 255});
        }

        DrawPad(renderer, exitZone.GetArea(), Count() == pads.size() ? GREEN : WALL);

        scene.Draw(&renderer);
        if (debug)
            scene.DrawColliders(&renderer);
        particles.Draw(&renderer);

        // Индикатор завершения появляется после достижения выхода.
        if (won) {
            Fill(renderer, {376, 18, 208, 26}, GREEN);
            Fill(renderer, {462, 24, 8, 14}, {20, 31, 44, 255});
            Fill(renderer, {470, 32, 20, 6}, {20, 31, 44, 255});
        }

        renderer.Present();
    }

  private:
    // Создаёт панель и добавляет её на сцену.
    Panel* AddPanel(SDL_Rect area, SDL_Color color, bool solid) {
        auto object = std::make_unique<Panel>(area, color, solid);
        Panel* result = object.get();
        scene.AddObject(std::move(object));
        return result;
    }

    // Рисует площадку с несколькими вложенными рамками.
    static void DrawPad(Renderer& renderer, SDL_Rect r, SDL_Color color) {
        Fill(renderer, r, color);
        Fill(renderer, {r.x + 3, r.y + 3, r.w - 6, r.h - 6}, {25, 38, 49, 255});
        Fill(renderer, {r.x + 13, r.y + 13, r.w - 26, r.h - 26}, color);
        Fill(renderer, {r.x + 24, r.y + 24, r.w - 48, r.h - 48}, {25, 38, 49, 255});
    }
};

// Проверяем реальные системы движка без создания окна.
int SelfTest() {
    DemoWorld world;
    auto check = [](bool passed, const char* name) {
        std::cout << (passed ? "PASS: " : "FAIL: ") << name << '\n';
        return passed;
    };
    bool ok = true;

    world.player->position = {209, 200};
    world.player->velocity = {200, 0};
    world.movement.Update(world.scene, 0.02f);
    ok &= check(world.player->movementBlocked && world.player->position.x == 209, "wall blocks movement");

    world.player->velocity = {-200, 0};
    world.movement.Update(world.scene, 0.02f);
    ok &= check(!world.player->movementBlocked && world.player->position.x < 209,
                "player can move away from a wall");

    world.Reset();
    world.player->position = {856, 286};
    world.triggers.UpdateZones(*world.player, 0);
    ok &= check(!world.won && world.gate->isSolid, "exit locked before activation");

    for (auto& pad : world.pads) {
        const auto& r = pad.GetArea();
        world.player->position = {static_cast<float>(r.x + 5), static_cast<float>(r.y + 5)};
        world.triggers.UpdateZones(*world.player, 0);
        world.triggers.UpdateZones(*world.player, 0);
    }

    ok &= check(world.Count() == 3 && !world.gate->isSolid && !world.gate->visible,
                "three triggers open the gate");
    ok &= check(world.particles.GetCount() == 96, "each checkpoint emits particles once");

    world.player->position = {856, 286};
    world.triggers.UpdateZones(*world.player, 0);
    ok &= check(world.won, "exit completes the level");

    world.Reset();
    ok &= check(!world.won && world.Count() == 0 && world.gate->isSolid && world.particles.GetCount() == 0,
                "restart restores initial state");
    // Проверяем проходимость карты реальным перемещением, без телепортации.
    auto walkTo = [&](int x, int y) {
        while (world.player->position.x != x || world.player->position.y != y) {
            const float dx = static_cast<float>(x) - world.player->position.x;
            const float dy = static_cast<float>(y) - world.player->position.y;
            world.player->velocity = dx != 0.0f ? Vec2{std::clamp(dx, -4.0f, 4.0f) * 32.0f, 0.0f}
                                                : Vec2{0.0f, std::clamp(dy, -4.0f, 4.0f) * 32.0f};
            world.movement.Update(world.scene, 1.0f / 32.0f);
            if (world.player->movementBlocked)
                return false;
            world.triggers.UpdateZones(*world.player, 0);
        }

        world.player->velocity = {};
        return true;
    };
    const bool route = walkTo(104, 124) && walkTo(104, 460) && walkTo(300, 460) && walkTo(300, 150) &&
                       walkTo(464, 150) && walkTo(464, 464) && walkTo(500, 464) && walkTo(660, 464) &&
                       walkTo(660, 120) && walkTo(742, 120) && walkTo(742, 294) && walkTo(860, 294);
    ok &= check(route && world.won, "complete maze is reachable by movement");

    return ok ? 0 : 1;
}

} // namespace

// Запускает приложение и возвращает код завершения.
int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "--self-test") {
        return SelfTest();
    }

    Window window("Circuit Lab - Engine2D", WIDTH, HEIGHT);
    if (!window.IsRunning())
        return 1;
    Renderer renderer(window.GetNativeWindow());
    DemoWorld world;

    std::string previousTitle;
    while (window.IsRunning()) {
        world.controller.BeginFrame();
        if (!window.ProcessEvents([&](const SDL_Event& event) { world.controller.HandleEvent(event); }))
            break;

        if (world.controller.IsKeyPressed(SDL_SCANCODE_R))
            world.Reset();
        if (world.controller.IsKeyPressed(SDL_SCANCODE_F1))
            world.debug = !world.debug;

        // Ограничиваем dt, чтобы задержки кадра не приводили к прыжкам через стены.
        world.Update(std::min(window.GetDeltaTime(), 0.05f));

        const std::string title =
            world.won ? "Circuit Lab | COMPLETE! | R: restart | Esc: quit"
                      : "Circuit Lab | Activate " + std::to_string(world.Count()) +
                            "/3 pads, then reach exit | WASD/arrows | R: reset | F1: colliders";
        if (title != previousTitle) {
            SDL_SetWindowTitle(window.GetNativeWindow(), title.c_str());
            previousTitle = title;
        }

        world.Draw(renderer);
        window.Tick();
    }

    return 0;
}
