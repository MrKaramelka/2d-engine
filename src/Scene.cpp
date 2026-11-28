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
        if (obj->velocity.x != 0.0f || obj->velocity.y != 0.0f) {
            // Движение по оси x
            float oldX = obj->position.x;
            obj->position.x += obj->velocity.x * dt;
            if (CheckCollision(obj.get())) {
                obj->position.x = oldX;
            }

            //Движение по оси y
            float oldY = obj->position.y;
            obj->position.y += obj->velocity.y * dt;
            if (CheckCollision(obj.get())) {
                obj->position.y = oldY;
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

void Scene::Clear() {
    objects.clear();
}