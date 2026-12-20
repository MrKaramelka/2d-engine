#pragma once

#include "Vec2.h"

class Scene;
class GameObject;

// Система физического перемещения игровых объектов
class MovementSystem {
private:

    // Перемещает объект по одной оси с проверкой коллизий
    void MoveAxis(
        GameObject& object,
        const Scene& scene,
        const Vec2& displacement
    ) const;

public:

    // Обновляет перемещение всех объектов сцены
    void Update(Scene& scene, float dt) const;
};