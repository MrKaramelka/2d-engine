#pragma once
#include "Component.h"
#include "Vec2.h"

// Визуальный масштаб и поворот. Позиция остаётся GameObject::position.
// Коллайдер настраивается отдельно и не вращается.
struct Transform : Component {
    Vec2 scale{1,1};
    float rotation = 0;
};

