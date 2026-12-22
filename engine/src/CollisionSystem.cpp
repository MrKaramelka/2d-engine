#include "CollisionSystem.h"
#include "SpatialGrid.h"
#include "Physics.h"
#include "Collider.h"
#include <algorithm>
namespace {
// Проверяет, является ли коллайдер триггером.
bool Trigger(const GameObject& o) {
    auto* c = o.GetComponent<Collider>();
    return c && c->GetConfig().isTrigger;
}

// Проверяет доступность коллайдера для обработки.
bool Enabled(const GameObject& o) {
    return o.isSolid || o.HasComponent<Collider>();
}
}

// Находит пересечения коллайдеров и отправляет события контакта.
void CollisionSystem::Update(Scene& scene, EventManager& events) {
    SpatialGrid grid;
    grid.Rebuild(scene);
    std::map<std::uint64_t, GameObject*> objects;
    for (auto* o : scene.GetObjects())
        objects.emplace(o->GetID(), o);
    decltype(previous) now;
    for (auto& [id, a] : objects) {
        if (!Enabled(*a))
            continue;
        auto rect = a->GetCollider();
        SDL_Rect expanded{rect.x - 1, rect.y - 1, rect.w + 2, rect.h + 2};
        for (auto other : grid.Query(expanded)) {
            if (other <= id)
                continue;
            auto* b = objects.at(other);
            if (!Enabled(*b) || !a->CanCollideWith(*b))
                continue;
            auto br = b->GetCollider();
            bool trigger = Trigger(*a) || Trigger(*b);
            bool intersects = Physics::CheckColliders(rect, a, br, b);
            // У твёрдых AABB тел касание границ тоже считается контактом.
            if (!trigger && !intersects && !Physics::IsCircle(*a) && !Physics::IsCircle(*b)) {
                bool xOverlap = rect.x < br.x + br.w && rect.x + rect.w > br.x;
                bool yOverlap = rect.y < br.y + br.h && rect.y + rect.h > br.y;
                intersects = (xOverlap && (rect.y + rect.h == br.y || br.y + br.h == rect.y)) ||
                             (yOverlap && (rect.x + rect.w == br.x || br.x + br.w == rect.x));
            }

            if (intersects)
                now.insert({{id, other}, trigger});
        }
    }
    // События содержат ID, поэтому обработчик может удалить объект без висячих указателей.
    auto old = std::move(previous);
    previous = now;
    for (auto& p : now)
        events.Emit(CollisionEvent{p.first.first, p.first.second,
                                   old.count(p) ? CollisionPhase::Stay : CollisionPhase::Enter, p.second});
    for (auto& p : old)
        if (!now.count(p))
            events.Emit(CollisionEvent{p.first.first, p.first.second, CollisionPhase::Exit, p.second});
}
