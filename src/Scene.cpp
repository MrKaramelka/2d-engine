#include "Scene.h"
#include "Physics.h"
#include <algorithm>
#include <cmath>

GameObject* Scene::AddObject(std::unique_ptr<GameObject> obj) {
    // std::move передает владение объектом внутрь массива (вектора) сцены
    objects.push_back(std::move(obj));
    // Возвращаем ссылку на добавленный объект (back() берет последний элемент)
    return objects.back().get();
}

bool Scene::CheckCollision(const GameObject* target) const {
    return target && CheckCollision(target->GetCollider(), target);
}

bool Scene::CheckCollision(const SDL_Rect& area, const GameObject* ignored) const {
    for (const auto& obj : objects) {

        if (!obj ||
            obj.get() == ignored ||
            !obj->isSolid) {

            continue;
        }

        // Проверяем совместимость групп коллизий
        if (ignored &&
            !ignored->CanCollideWith(*obj)) {

            continue;
        }

        // Проверяем пересечение коллайдеров
        if (Physics::CheckAABB(
            area,
            obj->GetCollider()
        )) {
            return true;
        }
    }

    return false;
}

bool Scene::HasClearLine(const Vec2& from, const Vec2& to, const GameObject* ignoredA, const GameObject* ignoredB) const {
    for (const auto& obj : objects) {
        if (!obj || !obj->isSolid ||
            obj.get() == ignoredA || obj.get() == ignoredB) {
            continue;
        }

        // Объекты одной группы не перекрывают видимость
        if (ignoredA && !ignoredA->CanCollideWith(*obj)) {
            continue;
        }

        SDL_Rect area = obj->GetCollider();
        int x1 = static_cast<int>(from.x);
        int y1 = static_cast<int>(from.y);
        int x2 = static_cast<int>(to.x);
        int y2 = static_cast<int>(to.y);

        if (SDL_IntersectRectAndLine(&area, &x1, &y1, &x2, &y2)) {
            return false;
        }
    }

    return true;
}

void Scene::Update(float dt) {
    for (auto& obj : objects) {
        // если обект не подвижен, просто вызываем Update
        obj->movementBlocked = false;
        // вектор движения
        float moveX = obj->velocity.x * dt;
        float moveY = obj->velocity.y * dt;
        // если не стоит проверяем на коллизии
        if (moveX != 0.0f) {
            float oldX = obj->position.x;
            obj->position.x += moveX;

            if (CheckCollision(obj.get())) {
                obj->position.x = oldX;
                obj->movementBlocked = true;
            }
        }
        // если не стоит проверяем на коллизии
        if (moveY != 0.0f) {
            float oldY = obj->position.y;
            obj->position.y += moveY;
            
            if (CheckCollision(obj.get())) {
                obj->position.y = oldY;
                obj->movementBlocked = true;
            }
        }
        // остальная логика
        obj->Update(dt); // передаем 0 тк позицию мы сдвинули выше
    }
}

void Scene::Draw(Renderer* renderer, const Camera2D* camera) {
    for (auto& obj : objects) {
        obj->Draw(renderer, camera);
    }
}

bool Scene::TryInteract(const GameObject& actor, SDL_Scancode key) {
    for (const auto& obj: objects) {
        if (obj.get() != &actor && obj->TryInteract(actor, key)) {
            return true;
        }
    }

    return false;
}

void Scene::Clear() {
    objects.clear();
}

bool Scene::TryCollectPickup(
    const GameObject& collector,
    const std::function<bool(const Pickup&)>& tryApply) {
    const SDL_Rect collectorRect = collector.GetCollider();

    for (auto it = objects.begin(); it != objects.end(); ++it) {
        const auto* pickup = dynamic_cast<const Pickup*>(it->get());
        if (!pickup) {
            continue;
        }

        if (Physics::CheckAABB(collectorRect, pickup->GetCollider()) && tryApply(*pickup)) {
            objects.erase(it);
            return true;
        }
    }

    return false;
}

void Scene::RemoveObject(const GameObject* object) {
    auto it = std::find_if(objects.begin(), objects.end(), [object](const auto& obj) {
            return obj.get() == object;
        }
    );
    if (it != objects.end()) {
        objects.erase(it);
    }
}

GameObject* Scene::FindNearestObject(const GameObject& origin, float radius, const std::function<bool(const GameObject&)>& predicate, bool requireClearLine) const {
    GameObject* nearest = nullptr;

    float nearestDistance = radius;

    Vec2 originCenter{
        origin.position.x + origin.width / 2.0f,
        origin.position.y + origin.height / 2.0f
    };

    for (const auto& obj : objects) {
        // Пропускаем неподходящие объекты
        if (!obj ||
            obj.get() == &origin ||
            !predicate(*obj)) {
            continue;
        }

        Vec2 objectCenter{
            obj->position.x + obj->width / 2.0f,
            obj->position.y + obj->height / 2.0f
        };

        float distance = std::hypot(
            objectCenter.x - originCenter.x,
            objectCenter.y - originCenter.y
        );

        // Проверяем расстояние
        if (distance > nearestDistance) {
            continue;
        }

        // Проверяем наличие препятствий
        if (requireClearLine && !HasClearLine(
            originCenter,
            objectCenter,
            &origin,
            obj.get()
        )) {
            continue;
        }

        nearestDistance = distance;
        nearest = obj.get();
    }

    return nearest;
}

GameObject* Scene::FindNearestVisibleObject(
    const GameObject& origin,
    float radius,
    const std::function<bool(const GameObject&)>& predicate
) const {

    return FindNearestObject(
        origin,
        radius,
        predicate,
        true
    );
}