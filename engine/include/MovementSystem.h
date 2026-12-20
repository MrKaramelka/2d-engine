#pragma once

#include "Vec2.h"

class Scene;
class GameObject;

// Система физического перемещения игровых объектов
class MovementSystem {
private:

    bool continuous = false;
    // Перемещает объект по одной оси с проверкой коллизий
    void MoveAxis(
        GameObject& object,
        const Scene& scene,
        const Vec2& displacement
    ) const;

public:
    // При включении проверяем промежуточные позиции с шагом не более 1 пикселя.
    void SetContinuous(bool enabled) { continuous=enabled; }

    // Обновляет перемещение всех объектов сцены
    void Update(Scene& scene, float dt) const;
};