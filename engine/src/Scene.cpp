#include "Scene.h"
#include "Physics.h"
#include "Transform.h"
#include "Collider.h"
#include <algorithm>
#include <cmath>

// Добавляет объект и принимает владение им.
GameObject* Scene::AddObject(std::unique_ptr<GameObject> obj) {
    if (!obj)
        return nullptr;
    // std::move передает владение объектом внутрь массива (вектора) сцены
    objects.push_back(std::move(obj));
    // Возвращаем ссылку на добавленный объект (back() берет последний элемент)
    return objects.back().get();
}

// Проверяет пересечение коллайдера с препятствиями сцены.
bool Scene::CheckCollision(const GameObject* target) const {
    return target && CheckCollision(target->GetCollider(), target);
}

// Проверяет пересечение коллайдера с препятствиями сцены.
bool Scene::CheckCollision(const SDL_Rect& area, const GameObject* ignored) const {
    if (ignored)
        if (auto* c = ignored->GetComponent<Collider>(); c && c->GetConfig().isTrigger)
            return false;
    for (const auto& obj : objects) {

        if (!obj || obj.get() == ignored || !obj->isSolid) {

            continue;
        }

        if (auto* c = obj->GetComponent<Collider>(); c && c->GetConfig().isTrigger)
            continue;
        // Проверяем совместимость групп коллизий
        if (ignored && !ignored->CanCollideWith(*obj)) {

            continue;
        }

        // Проверяем пересечение коллайдеров
        if (Physics::CheckColliders(area, ignored, obj->GetCollider(), obj.get())) {
            return true;
        }
    }

    return false;
}

// Проверяет наличие препятствий на отрезке между точками.
bool Scene::HasClearLine(const Vec2& from, const Vec2& to, const GameObject* ignoredA,
                         const GameObject* ignoredB) const {
    for (const auto& obj : objects) {
        if (!obj || !obj->isSolid || obj.get() == ignoredA || obj.get() == ignoredB) {
            continue;
        }

        if (auto* c = obj->GetComponent<Collider>(); c && c->GetConfig().isTrigger)
            continue;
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

    if (updating)
        return;
    updating = true;
    auto snapshot = GetObjects();
    try {
        for (auto* object : snapshot) {
            if (pendingClear)
                break;
            if (std::find(pendingRemoval.begin(), pendingRemoval.end(), object->GetID()) ==
                pendingRemoval.end())
                object->Update(dt);
        }
    } catch (...) {
        updating = false;
        pendingClear = false;
        pendingRemoval.clear();
        throw;
    }

    updating = false;
    if (pendingClear) {
        pendingClear = false;
        Clear();
    } else
        for (auto id : pendingRemoval)
            if (auto* object = FindByID(id))
                RemoveObject(object);
    pendingRemoval.clear();
}

// Отрисовывает объекты сцены в нужном порядке.
void Scene::Draw(Renderer* renderer, const Camera2D* camera) {
    auto sorted = GetObjects();
    std::stable_sort(sorted.begin(), sorted.end(), [&](const GameObject* a, const GameObject* b) {
        if (a->renderLayer != b->renderLayer)
            return a->renderLayer < b->renderLayer;
        return ySort && a->position.y + a->height < b->position.y + b->height;
    });
    for (auto* obj : sorted) {
        if (!obj->visible)
            continue;
        if (renderCulling && camera && !obj->HasComponent<Transform>()) {
            auto r = camera->WorldToScreen(
                SDL_Rect{int(obj->position.x), int(obj->position.y), obj->width, obj->height});
            if (r.x + r.w <= 0 || r.y + r.h <= 0 || r.x >= camera->viewportWidth ||
                r.y >= camera->viewportHeight)
                continue;
        }

        obj->Draw(renderer, camera);
    }
}

// Очищает сцену с учётом текущего обновления.
void Scene::Clear() {
    if (updating) {
        pendingClear = true;
        return;
    }

    objects.clear();
    pendingRemoval.clear();
}

// Удаляет объект или откладывает удаление до конца обновления.
void Scene::RemoveObject(const GameObject* object) {
    if (!object)
        return;
    if (updating) {
        pendingRemoval.push_back(object->GetID());
        return;
    }

    auto it = std::find_if(objects.begin(), objects.end(),
                           [object](const auto& obj) { return obj.get() == object; });
    if (it != objects.end()) {
        objects.erase(it);
    }
}

// Ищет ближайший объект по радиусу и заданному условию.
GameObject* Scene::FindNearestObject(const GameObject& origin, float radius,
                                     const std::function<bool(const GameObject&)>& predicate,
                                     bool requireClearLine) const {
    GameObject* nearest = nullptr;

    float nearestDistance = radius;

    Vec2 originCenter{origin.position.x + origin.width / 2.0f, origin.position.y + origin.height / 2.0f};

    for (const auto& obj : objects) {
        // Пропускаем неподходящие объекты
        if (!obj || obj.get() == &origin || !predicate(*obj)) {
            continue;
        }

        Vec2 objectCenter{obj->position.x + obj->width / 2.0f, obj->position.y + obj->height / 2.0f};

        float distance = std::hypot(objectCenter.x - originCenter.x, objectCenter.y - originCenter.y);

        // Проверяем расстояние
        if (distance > nearestDistance) {
            continue;
        }

        // Проверяем наличие препятствий
        if (requireClearLine && !HasClearLine(originCenter, objectCenter, &origin, obj.get())) {
            continue;
        }

        nearestDistance = distance;
        nearest = obj.get();
    }

    return nearest;
}

// Ищет ближайший объект с проверкой прямой видимости.
GameObject* Scene::FindNearestVisibleObject(const GameObject& origin, float radius,
                                            const std::function<bool(const GameObject&)>& predicate) const {

    return FindNearestObject(origin, radius, predicate, true);
}

// Отрисовывает границы коллайдеров для отладки.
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
            rect = camera->WorldToScreen(rect);
        }

        // Верхняя граница
        renderer->DrawRect(rect.x, rect.y, rect.w, 1, 50, 255, 100);

        // Нижняя граница
        renderer->DrawRect(rect.x, rect.y + rect.h - 1, rect.w, 1, 50, 255, 100);

        // Левая граница
        renderer->DrawRect(rect.x, rect.y, 1, rect.h, 50, 255, 100);

        // Правая граница
        renderer->DrawRect(rect.x + rect.w - 1, rect.y, 1, rect.h, 50, 255, 100);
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

// Находит объект по уникальному идентификатору.
GameObject* Scene::FindByID(std::uint64_t id) const {
    for (auto& object : objects)
        if (object && object->GetID() == id)
            return object.get();
    return nullptr;
}
