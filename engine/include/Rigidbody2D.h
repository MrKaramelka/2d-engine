#pragma once
#include "Component.h"
#include "Vec2.h"

// Простая кинематическая интеграция для платформеров, не полноценный решатель импульсов.
struct Rigidbody2D : Component {
    Vec2 gravity{0,800};
    Vec2 acceleration{};
    float damping = 0;
    bool grounded = false;
    bool enabled = true;
    void AddImpulse(GameObject& object,Vec2 deltaVelocity);
};

