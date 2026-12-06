#pragma once
#include "GameObject.h"
#include <vector>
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
    bool TryInteract(const GameObject& actor);

    bool CheckCollision(const GameObject* target) const;

    //очистка сцены
    void Clear();
};