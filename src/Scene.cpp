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

// Обновление логики и компонентов игровых объектов
void Scene::Update(float dt) {

    for (auto& object : objects) {

        if (object) {

            object->Update(dt);
        }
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

void Scene::DrawColliders(Renderer* renderer, const Camera2D* camera) const {

    if (!renderer) {
        return;
    }

    for (const auto& object : objects) {

        if (!object) {
            continue;
        }

        SDL_Rect rect = object->GetCollider();

        if (rect.w <= 0 || rect.h <= 0) {
            continue;
        }

        if (camera) {
            rect.x -= static_cast<int>(
                camera->position.x
            );

            rect.y -= static_cast<int>(
                camera->position.y
            );
        }

        // Верхняя граница
        renderer->DrawRect(
            rect.x, rect.y,
            rect.w, 1,
            50, 255, 100
        );

        // Нижняя граница
        renderer->DrawRect(
            rect.x, rect.y + rect.h - 1,
            rect.w, 1,
            50, 255, 100
        );

        // Левая граница
        renderer->DrawRect(
            rect.x, rect.y,
            1, rect.h,
            50, 255, 100
        );

        // Правая граница
        renderer->DrawRect(
            rect.x + rect.w - 1, rect.y,
            1, rect.h,
            50, 255, 100
        );
    }
}

// Получение списка всех игровых объектов сцены
std::vector<GameObject*> Scene::GetObjects() {

    std::vector<GameObject*> result;

    // Резервируем необходимое количество элементов
    result.reserve(objects.size());

    for (const auto& object : objects) {

        if (object) {

            result.push_back(object.get());
        }
    }

    return result;
}