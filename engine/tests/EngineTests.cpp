#include "Application.h"
#include "CollisionSystem.h"
#include "Raycast.h"
#include "SpatialGrid.h"
#include "MovementSystem.h"
#include "Rigidbody2D.h"
#include "ShapeRenderer.h"
#include "SpriteRenderer.h"
#include "Transform.h"
#include "ObjectPool.h"
#include "FiniteStateMachine.h"
#include "AnimationStateMachine.h"
#include "Health.h"
#include "Inventory.h"
#include "Physics.h"
#include "Collider.h"
#include <iostream>
#include <cmath>

namespace {
int failures = 0, checks = 0;

// Проверяет условие и регистрирует результат теста.
void Check(bool ok, const char* name) {
    ++checks;
    if (!ok)
        ++failures;
    std::cout << (ok ? "PASS: " : "FAIL: ") << name << '\n';
}

// Сравнивает вещественные числа с допустимой погрешностью.
bool Near(float a, float b) {
    return std::abs(a - b) < 0.001f;
}

// Создаёт тестовый прямоугольный объект.
GameObject* Box(Scene& scene, int x, int y, int w, int h, bool solid = true) {
    auto o = std::make_unique<GameObject>(float(x), float(y));
    o->width = w;
    o->height = h;
    o->isSolid = solid;
    return scene.AddObject(std::move(o));
}
struct RemoveSelf : Component {
    Scene& scene;

    // Сохраняет сцену для проверки безопасного удаления объекта.
    explicit RemoveSelf(Scene& scene) : scene(scene) {
    }

    // Запрашивает удаление владельца прямо во время обновления.
    void OnUpdate(GameObject& owner, float) override {
        scene.RemoveObject(&owner);
    }
};
struct CountScene : GameScene {
    int& count;

    // Сохраняет общий счётчик входов и выходов из сцены.
    explicit CountScene(int& count) : count(count) {
    }

    // Отмечает вход в тестовую сцену.
    void OnEnter(EngineContext&) override {
        ++count;
    }

    // Отмечает выход из тестовой сцены.
    void OnExit(EngineContext&) override {
        ++count;
    }
};
class TestApp : public Application {
    std::filesystem::path fixture;
    int entered = 0, frames = 0;

  public:
    // Настраивает приложение для проверки ядра без звука.
    explicit TestApp(std::filesystem::path path)
        : Application({"Engine tests", 320, 200, path.parent_path(), false}), fixture(std::move(path)) {
    }

    // Проверяет ресурсы, шаблоны, сцены и элементы интерфейса.
    void OnStart() override {
        auto& c = Context();
        Check(c.renderer.IsReady() && c.audio == nullptr, "context initializes without audio");
        Check(c.resources.Resolve("prefabs.json") == fixture.lexically_normal(),
              "resource root independent of CWD");
        std::string err;
        Check(c.prefabs.LoadJSON(fixture, &err), "prefab JSON loads");
        Scene scene;
        auto* crate = c.prefabs.Spawn(scene, "crate", {10, 30});
        Check(crate && crate->width == 40 && crate->GetComponent<Health>() &&
                  crate->GetComponent<Health>()->GetMax() == 50 && crate->HasComponent<Inventory>(),
              "prefab components and properties");
        auto* second = c.prefabs.Spawn(scene, "crate", {20, 40});
        Check(second && second != crate && second->GetID() != crate->GetID(), "prefab instances independent");
        Check(!c.prefabs.LoadJSON(fixture, &err) && !err.empty(), "duplicate prefab rejected");
        Check(c.prefabs.Spawn(scene, "missing", {}) == nullptr, "unknown prefab safe");
        Scene layout;
        Check(c.prefabs.SpawnJSON(layout, fixture.parent_path() / "layout.json", &err) &&
                  layout.GetObjects().size() == 2,
              "JSON scene placement");
        c.scenes.Register("one", [this] { return std::make_unique<CountScene>(entered); });
        c.scenes.Register("two", [this] { return std::make_unique<CountScene>(entered); });
        c.scenes.Request("one");
        c.timers.Schedule(0.001f, [this] { Context().scenes.Request("two"); });
        c.systems.Register("shape", SystemPhase::Render, 0, [&c](float) {
            GameObject shape(10, 10);
            shape.AddComponent<ShapeRenderer>(ShapeType::Circle, SDL_Color{255, 0, 0, 255});
            shape.AddComponent<Transform>();
            shape.Draw(&c.renderer);
            c.renderer.DrawLine(0, 0, 50, 50, {255, 255, 255, 255});
        });
        auto slider = std::make_shared<UISlider>();
        slider->bounds = {10, 10, 100, 20};
        c.ui.Add(slider);
        SDL_Event ev{};
        ev.type = SDL_MOUSEBUTTONDOWN;
        ev.button.button = SDL_BUTTON_LEFT;
        ev.button.x = 60;
        ev.button.y = 20;
        Check(c.ui.HandleEvent(ev) && Near(slider->value, 0.5f), "UI slider and input");
    }

    // Проверяет отложенный переход и завершает тест после нескольких кадров.
    void OnUpdate(float) override {
        ++frames;
        if (frames >= 4) {
            Check(entered == 3 && Context().scenes.CurrentName() == "two", "deferred scene transitions");
            Quit();
        }
    }

    // Проверяет вызов обработчика выхода при завершении.
    void OnShutdown() override {
        Check(entered == 4, "scene exit on shutdown");
    }
};
}

// Запускает автоматические проверки ядра движка.
int main(int argc, char** argv) {
    if (argc != 2)
        return 2;
    Time time;
    time.SetFixedStep(0.02f);
    time.Advance(0.05f);
    Check(time.ConsumeFixedStep() && time.ConsumeFixedStep() && !time.ConsumeFixedStep(), "fixed steps");
    time.SetScale(0);
    time.Advance(0.1f);
    Check(time.Delta() == 0 && !time.ConsumeFixedStep(), "pause time");
    SystemManager systems;
    std::string order;
    systems.Register("later", SystemPhase::Update, 2, [&](float) { order += 'B'; });
    systems.Register("first", SystemPhase::Update, 1, [&](float) { order += 'A'; });
    systems.Run(SystemPhase::Update, 0);
    Check(order == "AB", "system order");
    systems.SetEnabled("first", false);
    systems.Run(SystemPhase::Update, 0);
    Check(order == "ABB", "disable system");
    InputActionMap actions;
    actions.Bind("jump", {SDL_SCANCODE_SPACE});
    SDL_Event ev{};
    ev.type = SDL_KEYDOWN;
    ev.key.keysym.scancode = SDL_SCANCODE_SPACE;
    actions.HandleEvent(ev);
    Check(actions.Pressed("jump") && actions.Held("jump"), "action key down");
    actions.BeginFrame();
    Check(!actions.Pressed("jump") && actions.Held("jump"), "action single press");
    ev.type = SDL_KEYUP;
    actions.HandleEvent(ev);
    Check(actions.Released("jump") && !actions.Held("jump"), "action key up");
    TimerManager timers;
    int count = 0;
    timers.Schedule(0.1f, [&] { ++count; }, true);
    timers.Update(0.05f);
    timers.Update(0.06f);
    timers.Update(0.1f);
    Check(count == 2, "repeating timers");
    TweenSystem tweens;
    float value = 0;
    tweens.Add(0, 100, 1, [&](float v) { value = v; }, Easing::SmoothStep);
    tweens.Update(0.5f);
    Check(Near(value, 50), "tween midpoint");
    tweens.Update(0.5f);
    Check(Near(value, 100), "tween completes");
    ObjectPool<int> pool([] { return std::make_unique<int>(0); }, [](int& v) { v = 0; });
    auto item = pool.Acquire();
    auto* address = item.get();
    *item = 7;
    pool.Release(std::move(item));
    item = pool.Acquire();
    Check(item.get() == address && *item == 0, "object pool reuse/reset");
    FiniteStateMachine fsm;
    int transitions = 0;
    fsm.Register("a", {[&] { ++transitions; }, [&] { ++transitions; }, {}});
    fsm.Register("b", {[&] { ++transitions; }, {}, {}});
    fsm.Transition("a");
    fsm.Transition("b");
    Check(transitions == 3 && fsm.Current() == "b", "finite state transitions");
    Animator animator;
    AnimationClip clip;
    clip.frames.push_back({0, 0, 8, 8});
    animator.AddAnimation("idle", clip);
    animator.AddAnimation("run", clip);
    animator.Play("idle");
    AnimationStateMachine animation;
    animation.AddTransition("idle", "run", [] { return true; });
    Check(animation.Evaluate(animator) && animator.GetCurrentAnimation() == "run",
          "animation state transition");

    Scene scene;
    auto* a = Box(scene, 0, 0, 10, 10);
    auto* wall = Box(scene, 30, 0, 2, 20);
    const auto id = a->GetID();
    MovementSystem movement;
    movement.SetContinuous(true);
    a->velocity = {1000, 0};
    movement.Update(scene, 0.1f);
    Check(a->movementBlocked && a->position.x < 30, "fast collision does not tunnel");
    auto hit = Raycast(scene, {12, 5}, {100, 5}, id);
    Check(hit && hit->objectId == wall->GetID() && Near(hit->distance, 18), "nearest raycast");
    SpatialGrid grid(16);
    grid.Rebuild(scene);
    Check(!grid.Query({25, -5, 20, 30}).empty(), "spatial grid query");
    auto* trigger = Box(scene, 60, 0, 20, 20, false);
    ColliderConfig tc;
    tc.isTrigger = true;
    trigger->AddComponent<Collider>(tc);
    a->position = {62, 0};
    Check(!scene.CheckCollision(a), "trigger not solid");
    EventManager events;
    CollisionSystem collisions;
    int enters = 0, stays = 0, exits = 0;
    events.Subscribe<CollisionEvent>([&](const CollisionEvent& e) {
        if (!e.trigger)
            return;
        if (e.phase == CollisionPhase::Enter)
            ++enters;
        else if (e.phase == CollisionPhase::Stay)
            ++stays;
        else
            ++exits;
    });
    collisions.Update(scene, events);
    collisions.Update(scene, events);
    a->position = {100, 0};
    collisions.Update(scene, events);
    Check(enters == 1 && stays == 1 && exits == 1, "trigger enter/stay/exit");
    auto* circle = Box(scene, 200, 200, 20, 20);
    ColliderConfig cc;
    cc.shape = ColliderShape::Circle;
    circle->AddComponent<Collider>(cc);
    Check(!Physics::CheckColliders({200, 200, 2, 2}, nullptr, circle->GetCollider(), circle),
          "circle corner does not collide");
    auto* body = Box(scene, 300, 0, 10, 10);
    body->AddComponent<Rigidbody2D>();
    movement.Update(scene, 0.01f);
    Check(body->velocity.y > 0 && body->position.y > 0, "rigidbody gravity");
    auto* remove = Box(scene, 500, 500, 10, 10);
    auto removeId = remove->GetID();
    remove->AddComponent<RemoveSelf>(scene);
    scene.Update(0.01f);
    Check(!scene.FindByID(removeId) && scene.FindByID(id) == a, "deferred self removal and safe ID");

    Camera2D camera(100, 100);
    camera.LockAt({50, 50});
    camera.SetZoom(2);
    camera.Update(0);
    auto screen = camera.WorldToScreen(Vec2{50, 50});
    auto world = camera.ScreenToWorld(screen);
    Check(Near(screen.x, 50) && Near(world.x, 50) && Near(camera.ViewBounds().w, 50),
          "camera zoom and inverse");
    SDL_setenv("SDL_VIDEODRIVER", "dummy", 1);
    TestApp app(std::filesystem::absolute(std::filesystem::u8path(argv[1])).lexically_normal());
    Check(app.Run() == 0, "application lifecycle");
    std::cout << checks - failures << "/" << checks << " checks passed\n";
    return failures ? 1 : 0;
}
