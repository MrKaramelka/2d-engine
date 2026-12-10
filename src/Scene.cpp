#include "Scene.h"
#include "Physics.h"

GameObject* Scene::AddObject(std::unique_ptr<GameObject> obj) {
    // std::move передает владение объектом внутрь массива (вектора) сцены
    objects.push_back(std::move(obj));
    // Возвращаем ссылку на добавленный объект (back() берет последний элемент)
    return objects.back().get();
}

bool Scene::CheckCollision(const GameObject* target) const {
    if (!target) return false;
    SDL_Rect targetRect = target->GetCollider();

    for (const auto& obj : objects) {
        // Не проверяем объект сам с собой и пропускаем нетвердые объекты
        if (!obj || obj.get() == target || !obj->isSolid) {
            continue;
        }

        if (Physics::CheckAABB(targetRect, obj->GetCollider())) {
            return true;
        }
    }
    return false;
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