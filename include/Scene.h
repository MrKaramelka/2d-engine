#pragma once
#include "GameObject.h"
#include "Pickup.h"
#include <vector>
#include <functional>
#include <memory>

class Scene {
private:
    // Сцена ВЛАДЕЕТ объектами. При удалении сцены память очистится автоматически.
    std::vector<std::unique_ptr<GameObject>> objects;
public:
    // Добавляем объект в сцену и возвращаем обычный указатель на него, чтобы им управлять
    GameObject* AddObject(std::unique_ptr<GameObject> obj);

    void Update(float dt);
    void Draw(Renderer* renderer, const Camera2D* camera = nullptr);

    //взаимодействие с объектами
    bool TryInteract(const GameObject& actor, SDL_Scancode key);

    bool CheckCollision(const GameObject* target) const;
    // Подбор предметов
    bool TryCollectPickup(const GameObject& collector, const std::function<bool(const Pickup&)>& tryApply);

    //удаление обекта
    void RemoveObject(const GameObject* object);

    bool CheckCollision(const SDL_Rect& area, const GameObject* ignored) const;

    bool HasClearLine(
        const Vec2& from, const Vec2& to,
        const GameObject* ignoredA, const GameObject* ignoredB
    ) const;

    // поиск ближайшего с учетом препятствий
    GameObject* FindNearestVisibleObject(const GameObject& origin, float radius, const std::function<bool(const GameObject&)>& predicate) const;

    //поиск ближайшего даже за стеной
    GameObject* FindNearestObject(const GameObject& origin,float radius,const std::function<bool(const GameObject&)>& predicate,bool requireClearLine = false) const;
    //очистка сцены
    void Clear();

    //чтобы делать любые группы объектов (например группу объектов с инвентарем или с ХП)
    template<typename T>
    std::vector<GameObject*> GetObjectsWithComponent() {
        std::vector<GameObject*> result;

        for (const auto& obj : objects) {

            if (obj && obj->HasComponent<T>()) {
                result.push_back(obj.get());
            }
        }

        return result;
    }
};